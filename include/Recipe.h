#pragma once
#include <string>
#include <vector>
#include "Item.h"

/// @class Recipe
/// @brief Represents a potion recipe consisting of a potion name and a list of required ingredients.
///        Used in the alchemy system to check if Geralt can brew a potion and to look up its formula.
class Recipe {
public:
    Recipe(const std::string& name, const std::vector<Item>& ingreds);
    const std::string& potion_name() const;
    const std::vector<Item>& ingredients() const;

private:
    std::string           potion_name_;
    std::vector<Item>     ingredients_;
};
