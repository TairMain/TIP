#include "sqlcsv/query.hpp"
#include "check.hpp"
#include <iostream>
#include <stdexcept>

void run_query_tests() {
    using namespace sqlcsv;

    Query q = parse_query("SELECT name, avg(grade) FROM students.csv GROUP BY name ORDER BY avg(grade) DESC LIMIT 5;");
    CHECK(!q.select_all);
    CHECK(q.select_cols.size() == 2);
    CHECK(q.from_file == "students.csv");
    CHECK(q.has_group_by);
    CHECK(q.group_by_cols.size() == 1 && q.group_by_cols[0] == "name");
    CHECK(q.order_by.size() == 1 && q.order_by[0].desc);
    CHECK(q.limit == 5);

    Query q2 = parse_query("SELECT * FROM data.csv WHERE age >= 18");
    CHECK(q2.select_all);
    CHECK(q2.where_conditions.size() == 1);
    CHECK(q2.where_conditions[0].column == "age");
    CHECK(q2.where_conditions[0].op == ">=");
    CHECK(q2.where_conditions[0].value == "18");

    bool threw = false;
    try { parse_query("SELECT FROM x.csv"); }
    catch (const std::exception&) { threw = true; }
    CHECK(threw);

    std::cout << "test_query OK\n";
}