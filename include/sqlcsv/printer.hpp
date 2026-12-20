#pragma once
#include "sqlcsv/engine.hpp"
#include <string>
#include <vector>

namespace sqlcsv {

void print_result(const std::vector<std::string>& headers,
                  const std::vector<ResultRow>& rows);

}