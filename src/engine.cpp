#include "sqlcsv/engine.hpp"
#include "sqlcsv/aggregate.hpp"
#include "sqlcsv/utils.hpp"
#include <algorithm>
#include <map>
#include <stdexcept>

namespace sqlcsv {

bool compare_values(const std::string& a, const std::string& b, const std::string& op) {
    double num_a = 0;
    bool has_num_a = to_double(a, num_a);
    double num_b = 0;
    bool has_num_b = to_double(b, num_b);

    if (has_num_a && has_num_b) {
        if (op == "=") return num_a == num_b;
        if (op == "!=") return num_a != num_b;
        if (op == ">") return num_a > num_b;
        if (op == "<") return num_a < num_b;
        if (op == ">=") return num_a >= num_b;
        if (op == "<=") return num_a <= num_b;
    } else {
        if (op == "=") return a == b;
        if (op == "!=") return a != b;
        if (op == ">") return a > b;
        if (op == "<") return a < b;
        if (op == ">=") return a >= b;
        if (op == "<=") return a <= b;
    }
    return false;
}

bool apply_where(const std::vector<std::string>& row,
                 const std::vector<std::string>& headers,
                 const std::vector<WhereCondition>& conditions) {
    for (const auto& cond : conditions) {
        auto it = std::find(headers.begin(), headers.end(), cond.column);
        if (it == headers.end()) {
            throw std::runtime_error("Колонка в WHERE не найдена: " + cond.column);
        }
        int idx = std::distance(headers.begin(), it);
        if (!compare_values(row[idx], cond.value, cond.op)) {
            return false;
        }
    }
    return true;
}

std::vector<ResultRow> execute_query(const Query& q, const Table& table) {
    const auto& final_select_cols = q.select_all ? table.headers : q.select_cols;
    auto check_column = [&](const std::string& col) {
        if (std::find(table.headers.begin(), table.headers.end(), col) == table.headers.end())
            throw std::runtime_error("Колонка не найдена: " + col);
    };
    for (const auto& cond : q.where_conditions) check_column(cond.column);
    bool has_agg = false;
    for (const auto& col : final_select_cols) {
        AggExpr agg = q.select_all ? AggExpr{} : parse_aggregate(col);
        if (agg.is_agg) {
            has_agg = true;
            if (agg.col != "*") check_column(agg.col);
        } else check_column(col);
    }
    if (has_agg || q.has_group_by) {
        for (const auto& col : final_select_cols)
            if ((q.select_all || !parse_aggregate(col).is_agg) &&
                std::find(q.group_by_cols.begin(), q.group_by_cols.end(), col) == q.group_by_cols.end())
                throw std::runtime_error("Добавьте столбец в GROUP BY: " + col);
    }
    std::vector<ResultRow> result;

    std::vector<std::vector<std::string>> filtered_rows;
    for (const auto& row : table.rows) {
        if (q.where_conditions.empty() || apply_where(row, table.headers, q.where_conditions)) {
            filtered_rows.push_back(row);
        }
    }

    std::map<std::vector<std::string>, std::vector<std::vector<std::string>>> groups;

    if (q.has_group_by) {
        std::vector<int> group_indices;
        for (const auto& col : q.group_by_cols) {
            auto it = std::find(table.headers.begin(), table.headers.end(), col);
            if (it == table.headers.end()) {
                throw std::runtime_error("Колонка для GROUP BY не найдена: " + col);
            }
            group_indices.push_back(std::distance(table.headers.begin(), it));
        }

        for (const auto& row : filtered_rows) {
            std::vector<std::string> key;
            for (int idx : group_indices) key.push_back(row[idx]);
            groups[key].push_back(row);
        }
    } else {
        if (has_agg) {
            groups[{}] = filtered_rows;
        } else {
            for (const auto& row : filtered_rows) {
                ResultRow res;
                for (const auto& col : final_select_cols) {
                    auto it = std::find(table.headers.begin(), table.headers.end(), col);
                    if (it == table.headers.end()) throw std::runtime_error("Колонка не найдена: " + col);
                    res.values.push_back(row[std::distance(table.headers.begin(), it)]);
                }
                result.push_back(res);
            }
            goto sort_and_limit;
        }
    }

    for (const auto& group : groups) {
        const auto& group_rows = group.second;
        ResultRow res;
        for (const auto& expr : final_select_cols) {
            std::string e = to_lower(trim(expr));
            AggExpr agg = q.select_all ? AggExpr{} : parse_aggregate(expr);

            if (agg.is_agg) {
                res.values.push_back(compute_aggregate(agg, group_rows, table.headers));
            } else {
                auto it = std::find(table.headers.begin(), table.headers.end(), e);
                if (it == table.headers.end()) throw std::runtime_error("Колонка не найдена: " + e);
                int idx = std::distance(table.headers.begin(), it);
                if (group_rows.empty()) {
                    res.values.push_back("");
                } else {
                    res.values.push_back(group_rows[0][idx]);
                }
            }
        }
        result.push_back(res);
    }

sort_and_limit:
    if (!q.order_by.empty()) {
        std::vector<int> sort_indices;
        for (const auto& ob : q.order_by) {
            auto it = std::find(final_select_cols.begin(), final_select_cols.end(), ob.column);
            if (it == final_select_cols.end()) {
                throw std::runtime_error("Колонка для ORDER BY не найдена в SELECT: " + ob.column);
            }
            sort_indices.push_back(std::distance(final_select_cols.begin(), it));
        }

        std::stable_sort(result.begin(), result.end(), [&](const ResultRow& a, const ResultRow& b) {
            for (size_t i = 0; i < q.order_by.size(); ++i) {
                const auto& ob = q.order_by[i];
                int idx = sort_indices[i];
                double num_a = 0;
                bool has_num_a = to_double(a.values[idx], num_a);
                double num_b = 0;
                bool has_num_b = to_double(b.values[idx], num_b);

                int cmp = 0;
                if (has_num_a && has_num_b) {
                    if (num_a < num_b) cmp = -1;
                    else if (num_a > num_b) cmp = 1;
                } else {
                    if (has_num_a || has_num_b) return ob.desc ? has_num_b : has_num_a;
                    cmp = a.values[idx].compare(b.values[idx]);
                }

                if (cmp != 0) {
                    return ob.desc ? (cmp > 0) : (cmp < 0);
                }
            }
            return false;
        });
    }

    if (q.offset > 0 && static_cast<size_t>(q.offset) < result.size()) {
        result.erase(result.begin(), result.begin() + q.offset);
    } else if (q.offset > 0) {
        result.clear();
    }

    if (q.limit >= 0 && static_cast<size_t>(q.limit) < result.size()) {
        result.resize(q.limit);
    }

    return result;
}

}