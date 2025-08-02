#pragma once
#include <string>

/// @brief Namespace for validation functions.
namespace Validator {

    // Validates that a name is a single word containing only alphabetic characters.
    bool isValidSingleWordName(const std::string& name);

    // Validates that a potion name:
    // - is non-empty,
    // - contains only letters and single spaces between words,
    // - does not start or end with space,
    // - does not have consecutive spaces.
    bool isValidPotionName(const std::string& name);

    // Validates a comma-separated list of ingredients.
    // Each ingredient must follow the format: <positive_integer> <name>
    // e.g., "3 Sugar, 1 Salt"
    bool isValidIngredientList(const std::string& list);

    // Validates a comma-separated list of trophies.
    // Same format as ingredients: <positive_integer> <name>
    // e.g., "1 Goblet, 2 Crowns"
    bool isValidTrophyList(const std::string& list);

}
