#include "sqlcsv/query.hpp"
#include "sqlcsv/csv.hpp"
#include "sqlcsv/utils.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace sqlcsv {

WhereCondition parse_where_condition(const std::string& cond_str) {
    WhereCondition wc;
    size_t pos = cond_str.find_first_of("!<>=");
    if (pos == std::string::npos) throw std::runtime_error("Нет оператора в WHERE");
    wc.column = to_lower(trim(cond_str.substr(0, pos)));
    wc.op = cond_str.substr(pos, 1);
    if (wc.op != "=" && cond_str.substr(pos + 1, 1) == "=") wc.op += "=";
    wc.value = trim(cond_str.substr(pos + wc.op.size()));
    if (wc.column.empty() || wc.op == "!" || wc.value.empty())
        throw std::runtime_error("Неверное условие WHERE");
    char quote = wc.value.front();
    if (quote == 39 || quote == '"') {
        if (wc.value.size() < 2 || wc.value.find(quote, 1) != wc.value.size() - 1)
            throw std::runtime_error("Проверьте кавычки в WHERE");
        wc.value = wc.value.substr(1, wc.value.size() - 2);
    } else if (wc.value.find_first_of(" \t!<>=\"'") != std::string::npos) {
        throw std::runtime_error("В WHERE допустимо одно условие. Текст с пробелами заключите в кавычки");
    }
    return wc;
}

int parse_number(const std::string& value, const std::string& clause) {
    if (value.find_first_not_of("0123456789") == std::string::npos && !value.empty()) {
        try { return std::stoi(value); }
        catch (const std::out_of_range&) {}
    }
    throw std::runtime_error(clause + " требует целого числа от 0 до 2147483647");
}

Query parse_query(const std::string& raw_query) {
    Query q;
    std::string query, mask;
    char quote = 0;
    for (char c : trim(raw_query)) {
        if (!quote && std::isspace((unsigned char)c)) {
            if (!query.empty() && query.back() != ' ') {
                query += ' ';
                mask += ' ';
            }
            continue;
        }
        query += c;
        mask += quote ? '#' : c;
        if (quote && c == quote) quote = 0;
        else if (!quote && (c == 39 || c == '"')) quote = c;
    }
    if (quote) throw std::runtime_error("Не закрыты кавычки в запросе");
    if (!query.empty() && query.back() == ';') {
        query.pop_back();
        mask.pop_back();
    }
    mask = to_upper(mask) + " ";
    if (mask.find("SELECT ") != 0 || mask.find(';') != std::string::npos)
        throw std::runtime_error("Ожидается один запрос SELECT");
    size_t from = mask.find(" FROM ");
    if (from == std::string::npos) throw std::runtime_error("Пропущен FROM");
    std::string fields = trim(query.substr(6, from - 6));
    if (fields == "*") q.select_all = true;
    else {
        for (const auto& col : split_csv_line(fields)) {
            if (col.empty()) throw std::runtime_error("Пропущен столбец в SELECT");
            q.select_cols.push_back(to_lower(col));
        }
    }

    size_t end = query.size();
    std::string v;
    auto section = [&](const std::string& name) -> bool {
        size_t pos = mask.find(" " + name + " ");
        if (pos == std::string::npos) return false;
        size_t start = pos + name.size() + 1;
        if (pos <= from || start >= end || mask.find(" " + name + " ", start) != std::string::npos)
            throw std::runtime_error("Проверьте секцию " + name);
        std::string value = trim(query.substr(start, end - start));
        if (value.empty()) throw std::runtime_error("Нет значения после " + name);
        end = pos;
        v = value;
        return true;
    };
    if (section("OFFSET")) q.offset = parse_number(v, "OFFSET");
    if (section("LIMIT")) q.limit = parse_number(v, "LIMIT");
    if (section("ORDER BY")) {
        for (auto col : split_csv_line(to_lower(v))) {
            size_t space = col.rfind(' ');
            std::string suffix = space == std::string::npos ? "" : col.substr(space + 1);
            if (suffix == "asc" || suffix == "desc") col.resize(space);
            OrderBy order;
            order.column = col;
            order.desc = suffix == "desc";
            q.order_by.push_back(order);
        }
    }
    if (section("GROUP BY")) {
        q.has_group_by = true;
        q.group_by_cols = split_csv_line(to_lower(v));
    }
    if (section("WHERE")) q.where_conditions.push_back(parse_where_condition(v));
    q.from_file = trim(query.substr(from + 5, end - from - 5));
    if (q.from_file.size() >= 2 && (q.from_file.front() == 39 || q.from_file.front() == '"')
        && q.from_file.front() == q.from_file.back())
        q.from_file = q.from_file.substr(1, q.from_file.size() - 2);
    if (q.from_file.empty()) throw std::runtime_error("Укажите имя CSV-файла");
    return q;
}

}