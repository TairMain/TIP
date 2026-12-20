#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include "sqlcsv/csv.hpp"
#include "sqlcsv/query.hpp"
#include "sqlcsv/engine.hpp"
#include "sqlcsv/printer.hpp"

#include <iostream>
#include <string>
#include <exception>

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    using namespace sqlcsv;
    std::string query;
    if (argc == 1) {
        std::cout << "Введите SQL-запрос: ";
        std::getline(std::cin, query);
        std::cout << "\n";
    } else if (argc == 2) {
        query = argv[1];
    } else {
        std::cerr << "Ошибка: передайте запрос в двойных кавычках.\n";
        return 1;
    }

    try {
        Query q = parse_query(query);
        Table table = read_csv(q.from_file);
        auto result = execute_query(q, table);
        print_result(q.select_all ? table.headers : q.select_cols, result);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
