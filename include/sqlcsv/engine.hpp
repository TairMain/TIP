#pragma once
#include "sqlcsv/csv.hpp"
#include "sqlcsv/query.hpp"
#include <string>
#include <vector>

namespace sqlcsv {

struct ResultRow {
    std::vector<std::string> values;
};

std::vector<ResultRow> execute_query(const Query& q, const Table& table);

}