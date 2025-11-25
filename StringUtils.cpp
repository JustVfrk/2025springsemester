
#include "StringUtils.h"
#include <algorithm>

std::string StringUtils::toUpperCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string StringUtils::reverseString(const std::string& str) {
    return std::string(str.rbegin(), str.rend());