#pragma once
#include <string>

namespace sqlcsv {

std::string trim(const std::string& str);
std::string to_upper(std::string s);
std::string to_lower(std::string s);
bool to_double(const std::string& s, double& value);
size_t text_width(const std::string& text);

}