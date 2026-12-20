#include "sqlcsv/csv.hpp"
#include "check.hpp"
#include <iostream>

void run_csv_tests() {
    using namespace sqlcsv;
    auto row = split_csv_line("a,\"b,c\",d");
    CHECK(row.size() == 3);
    CHECK(row[0] == "a");
    CHECK(row[1] == "b,c");
    CHECK(row[2] == "d");

    auto row2 = split_csv_line("\"a\"\"b\",c");
    CHECK(row2.size() == 2);
    CHECK(row2[0] == "a\"b");
    CHECK(row2[1] == "c");

    std::cout << "test_csv OK\n";
}