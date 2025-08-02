#pragma once
#include <string>
#include <cctype>  // For std::isspace

/// @brief Namespace for string utility functions.
namespace StringUtil {

    // Removes leading and trailing whitespace characters from a string in-place.
    void trim(std::string& s);

    // Checks if the string `s` starts with the given `prefix`.
    // If so, removes the prefix from `s` and returns true. Otherwise, returns false.
    bool checkAndPass(std::string& s, const std::string& prefix);

}
