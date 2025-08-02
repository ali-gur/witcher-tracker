#include "StringUtil.h"

/**
 * @brief Removes leading and trailing whitespace from the given string.
 * 
 * Modifies the input string `s` in-place by trimming any whitespace
 * characters (spaces, tabs, newlines, etc.) from both ends.
 * 
 * @param s Reference to the string to be trimmed.
 */
void StringUtil::trim(std::string& s) {
    // Remove trailing whitespace from the end of the string
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();  // Remove last character
    }

    // Find the first non-whitespace character from the beginning
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }

    // Erase leading whitespace, if any
    if (start > 0) {
        s.erase(0, start);
    }
}

/**
 * @brief Checks if a string starts with a given prefix and removes the prefix if matched.
 * 
 * Leading and trailing whitespace is trimmed first. If the string begins with the given
 * prefix, it removes the prefix from the string and returns true. Otherwise, returns false.
 * 
 * @param s String to be checked and modified.
 * @param prefix Prefix string to match at the beginning.
 * @return true if prefix matched and removed; false otherwise.
 */
bool StringUtil::checkAndPass(std::string& s, const std::string& prefix) {
    trim(s);  // Ensure consistent parsing by removing surrounding whitespace

    // Check if string starts with prefix
    if (s.rfind(prefix, 0) != 0) {
        return false;  // Prefix does not match
    }

    // Remove the prefix from the string
    s.erase(0, prefix.size());
    return true;
}
