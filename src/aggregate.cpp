#include "sqlcsv/aggregate.hpp"
#include "sqlcsv/utils.hpp"
#include <algorithm>
#include <stdexcept>

namespace sqlcsv {

AggExpr parse_aggregate(const std::string& expr) {
    AggExpr agg;
    std::string e = to_lower(trim(expr));
    size_t open_paren = e.find('(');
    if (open_paren == std::string::npos) return agg;

    size_t close_paren = e.find(')', open_paren);
    if (close_paren != e.size() - 1) throw std::runtime_error("Неверный синтаксис агрегата: " + expr);

    agg.func = trim(e.substr(0, open_paren));
    agg.col = trim(e.substr(open_paren + 1, close_paren - open_paren - 1));
    if (agg.func != "count" && agg.func != "sum" && agg.func != "avg" &&
        agg.func != "min" && agg.func != "max")
        throw std::runtime_error("Неизвестная функция: " + agg.func);
    if (agg.col.empty() || (agg.col == "*" && agg.func != "count"))
        throw std::runtime_error("Неверный аргумент функции: " + expr);
    agg.is_agg = true;
    return agg;
}

std::string compute_aggregate(const AggExpr& agg,
                              const std::vector<std::vector<std::string>>& group_rows,
                              const std::vector<std::string>& headers) {
    if (agg.func == "count") {
        if (agg.col == "*") return std::to_string(group_rows.size());
        auto it = std::find(headers.begin(), headers.end(), agg.col);
        if (it == headers.end()) throw std::runtime_error("Колонка не найдена: " + agg.col);
        int idx = std::distance(headers.begin(), it);
        int cnt = 0;
        for (const auto& r : group_rows) {
            if (!r[idx].empty()) cnt++;
        }
        return std::to_string(cnt);
    }

    if (agg.func == "sum" || agg.func == "avg") {
        auto it = std::find(headers.begin(), headers.end(), agg.col);
        if (it == headers.end()) throw std::runtime_error("Колонка не найдена: " + agg.col);
        int idx = std::distance(headers.begin(), it);
        double sum = 0;
        int cnt = 0;
        for (const auto& r : group_rows) {
            double val;
            if (to_double(r[idx], val)) {
                sum += val;
                cnt++;
            }
        }
        if (agg.func == "sum") return std::to_string(sum);
        if (cnt == 0) return "0";
        return std::to_string(sum / cnt);
    }

    if (agg.func == "min" || agg.func == "max") {
        auto it = std::find(headers.begin(), headers.end(), agg.col);
        if (it == headers.end()) throw std::runtime_error("Колонка не найдена: " + agg.col);
        int idx = std::distance(headers.begin(), it);
        std::string best;
        bool first = true;
        for (const auto& r : group_rows) {
            if (r[idx].empty()) continue;
            if (first) {
                best = r[idx];
                first = false;
            } else {
                double num_best = 0;
                bool has_num_best = to_double(best, num_best);
                double num_cur = 0;
                bool has_num_cur = to_double(r[idx], num_cur);
                bool less;
                if (has_num_best && has_num_cur) less = num_cur < num_best;
                else less = r[idx] < best;

                if (agg.func == "min" && less) best = r[idx];
                if (agg.func == "max" && !less && r[idx] != best) {
                    bool greater;
                    if (has_num_best && has_num_cur) greater = num_cur > num_best;
                    else greater = r[idx] > best;
                    if (greater) best = r[idx];
                }
            }
        }
        return best;
    }

    throw std::runtime_error("Неизвестная агрегатная функция: " + agg.func);
}

}