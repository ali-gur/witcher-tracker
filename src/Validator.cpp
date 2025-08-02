#include "Validator.h"
#include <cctype>   // std::isspace, std::isalpha, std::isdigit
#include <cstring>  // std::strncpy, std::strlen

/**
 * @brief Checks if a name is a valid single word containing only alphabetic characters.
 * 
 * Used for validating monster names, sign names, and other single-word identifiers.
 * 
 * @param name The string to validate.
 * @return true if name is alphabetic only; false otherwise.
 */
bool Validator::isValidSingleWordName(const std::string& name) {
    for (char c : name) {
        if (!std::isalpha(static_cast<unsigned char>(c))) {
            return false;  // Invalid if non-letter character found
        }
    }
    return true;
}

/**
 * @brief Validates a potion name which may contain single spaces between alphabetic words.
 * 
 * Rules:
 * - Only alphabetic characters and single spaces allowed.
 * - No leading, trailing, or consecutive spaces.
 * 
 * @param name The potion name string.
 * @return true if valid; false otherwise.
 */
bool Validator::isValidPotionName(const std::string& name) {
    int len = static_cast<int>(name.size());
    if (len == 0) return false;

    bool lastWasSpace = false;

    for (int i = 0; i < len; ++i) {
        char c = name[i];
        if (std::isalpha(static_cast<unsigned char>(c))) {
            lastWasSpace = false;  // Valid letter character
        } 
        else if (c == ' ') {
            // Reject if:
            // - multiple spaces
            // - space at beginning or end
            if (lastWasSpace || i == 0 || i == len - 1) return false;
            lastWasSpace = true;
        } 
        else {
            return false;  // Invalid character
        }
    }

    return true;
}

/**
 * @brief Validates a comma-separated list of ingredients in the form "N name".
 * 
 * Rules:
 * - Each item must begin with a positive integer quantity.
 * - Followed by space(s) and then a single-word alphabetic ingredient name.
 * - Entries must be separated by commas and properly trimmed.
 * 
 * @param list Raw ingredient list string.
 * @return true if the format is valid; false otherwise.
 */
bool Validator::isValidIngredientList(const std::string& list) {
    char copy[1024];
    strncpy(copy, list.c_str(), sizeof(copy));
    copy[sizeof(copy) - 1] = '\0';  // Ensure null-termination
    char* p = copy;

    while (true) {
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // First character must be a digit, not starting with 0
        if (!std::isdigit(static_cast<unsigned char>(*p))) return false;
        if (*p == '0') return false;

        int quantity = 0;
        while (std::isdigit(static_cast<unsigned char>(*p))) {
            quantity = quantity * 10 + (*p - '0');
            p++;
        }

        if (quantity <= 0) return false;

        // Expect space after number
        if (!std::isspace(static_cast<unsigned char>(*p))) return false;
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // Ingredient name must have at least one alphabetic character
        bool hasLetter = false;
        while (std::isalpha(static_cast<unsigned char>(*p))) {
            hasLetter = true;
            p++;
        }
        if (!hasLetter) return false;

        // Skip trailing whitespace
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // If end of string, list is valid
        if (*p == '\0') return true;

        // Otherwise expect a comma
        if (*p != ',') return false;
        p++;

        // Skip whitespace before next item
        while (std::isspace(static_cast<unsigned char>(*p))) p++;
        if (*p == '\0') return false;  // Comma must not be the last character
    }
}

/**
 * @brief Validates a comma-separated list of trophies in the form "N name".
 * 
 * Differs from ingredient validation by allowing single-word names only.
 * 
 * Rules:
 * - Positive integer followed by a single-word alphabetic name.
 * - Items separated by commas and properly spaced.
 * 
 * @param list Raw trophy list string.
 * @return true if format is valid; false otherwise.
 */
bool Validator::isValidTrophyList(const std::string& list) {
    char copy[1024];
    strncpy(copy, list.c_str(), sizeof(copy));
    copy[sizeof(copy) - 1] = '\0';  // Ensure null-terminated
    char* p = copy;

    while (true) {
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // Must start with a digit
        if (!std::isdigit(static_cast<unsigned char>(*p))) return false;

        int quantity = 0;
        while (std::isdigit(static_cast<unsigned char>(*p))) {
            quantity = quantity * 10 + (*p - '0');
            p++;
        }

        if (quantity <= 0) return false;

        // Expect space after number
        if (!std::isspace(static_cast<unsigned char>(*p))) return false;
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // Must be one valid word (alphabetic)
        bool hasLetter = false;
        while (std::isalpha(static_cast<unsigned char>(*p))) {
            hasLetter = true;
            p++;
        }
        if (!hasLetter) return false;

        // Skip trailing whitespace
        while (std::isspace(static_cast<unsigned char>(*p))) p++;

        // Valid end of list
        if (*p == '\0') return true;

        // Otherwise expect a comma
        if (*p != ',') return false;
        p++;

        while (std::isspace(static_cast<unsigned char>(*p))) p++;
        if (*p == '\0') return false;  // Comma must not be last
    }
}
