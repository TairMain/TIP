#pragma once
#include <string>
#include <vector>

namespace sqlcsv {

struct WhereCondition {
    std::string column;
    std::string op;
    std::string value;
};

struct OrderBy {
    std::string column;
    bool desc = false;
};

struct Query {
    std::vector<std::string> select_cols;
    bool select_all = false;
    std::string from_file;
    std::vector<WhereCondition> where_conditions;
    std::vector<std::string> group_by_cols;
    bool has_group_by = false;
    std::vector<OrderBy> order_by;
    int limit = -1;
    int offset = -1;
};

Query parse_query(const std::string& raw_query);

}