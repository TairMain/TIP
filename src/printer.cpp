#include "sqlcsv/printer.hpp"
#include "sqlcsv/utils.hpp"
#include <algorithm>
#include <iostream>

namespace sqlcsv {

void print_result(const std::vector<std::string>& headers,
                  const std::vector<ResultRow>& rows) {
    std::vector<size_t> widths;
    for (const auto& h : headers) widths.push_back(text_width(h));
    for (const auto& row : rows)
        for (size_t i = 0; i < widths.size(); ++i)
            widths[i] = std::max(widths[i], text_width(row.values[i]));

    auto border = [&]() {
        std::cout << '+';
        for (size_t w : widths) std::cout << std::string(w + 2, '-') << '+';
        std::cout << '\n';
    };
    auto print_row = [&](const std::vector<std::string>& cells) {
        std::cout << '|';
        for (size_t i = 0; i < cells.size(); ++i)
            std::cout << ' ' << cells[i] << std::string(widths[i] - text_width(cells[i]), ' ') << " |";
        std::cout << '\n';
    };

    border();
    print_row(headers);
    border();
    for (const auto& row : rows) print_row(row.values);
    if (!rows.empty()) border();
    else std::cout << "Нет данных по запросу.\n";
    std::cout << "Получено строк: " << rows.size() << '\n';
}

}