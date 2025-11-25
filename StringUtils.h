#ifndef STRINGUTILS_H
#define STRINGUTILS_H
#include <string>

class StringUtils {
public:
    static std::string toUpperCase(const std::string& str);
    static std::string reverseString(const std::string& str);
};
#endif