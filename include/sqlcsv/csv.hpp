#pragma once
#include <string>
#include <vector>

namespace sqlcsv {

struct Table {
    std::vector<std::string> headers;
    std::vector<std::vector<std::string>> rows;
};

std::vector<std::string> split_csv_line(const std::string& line, char delimiter = ',');
Table read_csv(const std::string& filename, char delimiter = ',');

} 