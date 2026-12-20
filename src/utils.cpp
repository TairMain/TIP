#include "sqlcsv/utils.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>

namespace sqlcsv {

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::string to_upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::toupper(c)); });
    return s;
}

std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return s;
}

bool to_double(const std::string& s, double& value) {
    try {
        size_t idx;
        value = std::stod(s, &idx);
        return idx == s.length() && std::isfinite(value);
    } catch (...) {}
    return false;
}

size_t text_width(const std::string& text) {
    size_t width = 0;
    for (unsigned char c : text)
        if ((c & 0xC0) != 0x80) ++width;
    return width;
}

} 