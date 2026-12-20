#include "sqlcsv/csv.hpp"
#include "sqlcsv/utils.hpp"
#include <fstream>
#include <stdexcept>
#include <algorithm>

namespace sqlcsv {

std::vector<std::string> split_csv_line(const std::string& line, char delimiter) {
    std::vector<std::string> result;
    std::string current;
    bool in_quotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
                current += '"';
                ++i;
            } else {
                in_quotes = !in_quotes;
            }
        } else if (c == delimiter && !in_quotes) {
            result.push_back(trim(current));
            current.clear();
        } else {
            current += c;
        }
    }
    if (in_quotes) throw std::runtime_error("Не закрыты кавычки");
    result.push_back(trim(current));
    return result;
}

Table read_csv(const std::string& filename, char delimiter) {
    Table table;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::string line;
    if (std::getline(file, line)) {
        if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
        table.headers = split_csv_line(line, delimiter);
        for (auto it = table.headers.begin(); it != table.headers.end(); ++it) {
            *it = to_lower(*it);
            if (it->empty()) throw std::runtime_error("Пустое имя столбца");
            if (std::find(table.headers.begin(), it, *it) != it)
                throw std::runtime_error("Повторяется столбец: " + *it);
        }
    } else {
        throw std::runtime_error("В файле нет заголовков");
    }

    while (std::getline(file, line)) {
        if (trim(line).empty()) continue;
        auto row = split_csv_line(line, delimiter);
        while (row.size() < table.headers.size()) row.push_back("");
        if (row.size() > table.headers.size()) row.resize(table.headers.size());
        table.rows.push_back(row);
    }
    file.close();
    return table;
}

}