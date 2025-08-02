#pragma once
#include <vector>
#include <string>
#include "Recipe.h"
#include "Inventory.h"

/// @class PotionFormula
/// @brief Manages potion recipes, allows Geralt to learn new formulas, brew potions, and query existing recipes.
class PotionFormula {
public:
    void learnPotion(std::string& input);
    void brew(std::string& input, Inventory& inv);
    void potionQuery(const std::string& raw) const;

private:
    std::vector<Recipe> recipes_;
};
