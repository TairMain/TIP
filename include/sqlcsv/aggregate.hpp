#pragma once
#include <string>
#include <vector>

namespace sqlcsv {

struct AggExpr {
    std::string func;
    std::string col;
    bool is_agg = false;
};

AggExpr parse_aggregate(const std::string& expr);
std::string compute_aggregate(const AggExpr& agg,
                              const std::vector<std::vector<std::string>>& group_rows,
                              const std::vector<std::string>& headers);

}