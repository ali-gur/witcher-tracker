#include "PotionFormula.h"
#include "StringUtil.h"
#include "Validator.h"
#include "Util.h"
#include <iostream>
#include <sstream>
#include <algorithm>

/**
 * @brief Parses and learns a new potion formula.
 * 
 * Expected input format:
 * "Geralt learns <potion name> potion consists of <ingredient list>"
 * 
 * Validates potion and ingredients, checks for duplication, and stores the new recipe.
 * 
 * @param input Modifiable input command string.
 */
void PotionFormula::learnPotion(std::string& input) {
    // Validate sentence prefix
    if (!StringUtil::checkAndPass(input, "Geralt ")) {
        std::cout << "INVALID\n";
        return;
    }
    if (!StringUtil::checkAndPass(input, "learns ")) {
        std::cout << "INVALID\n";
        return;
    }

    // Find " potion " keyword
    auto pos = input.find(" potion ");
    if (pos == std::string::npos) {
        std::cout << "INVALID\n";
        return;
    }

    // Extract and validate potion name
    std::string potion_name = input.substr(0, pos);
    StringUtil::trim(potion_name);
    if (!Validator::isValidPotionName(potion_name)) {
        std::cout << "INVALID\n";
        return;
    }

    // Continue parsing: skip "potion consists of"
    input.erase(0, pos);
    if (!StringUtil::checkAndPass(input, "potion "))     { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "consists "))   { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "of "))         { std::cout << "INVALID\n"; return; }

    StringUtil::trim(input);
    std::string ingredient_list = input;

    // Validate ingredient list format
    if (!Validator::isValidIngredientList(ingredient_list)) {
        std::cout << "INVALID\n";
        return;
    }

    // Check if potion already learned
    for (const auto& r : recipes_) {
        if (r.potion_name() == potion_name) {
            std::cout << "Already known formula\n";
            return;
        }
    }

    // Parse and store ingredients
    std::vector<Item> ingreds;
    std::istringstream ss(ingredient_list);
    std::string part;
    while (std::getline(ss, part, ',')) {
        StringUtil::trim(part);
        std::istringstream iss(part);
        int qty; iss >> qty;
        std::string name; std::getline(iss, name);
        StringUtil::trim(name);
        ingreds.emplace_back(name, qty);
    }

    recipes_.push_back({potion_name, std::move(ingreds)});
    std::cout << "New alchemy formula obtained: " << potion_name << "\n";
}

/**
 * @brief Attempts to brew a potion if the formula is known and ingredients are available.
 * 
 * Expected input format:
 * "Geralt brews <potion name>"
 * 
 * If successful, deducts ingredients and adds the potion to inventory.
 * 
 * @param input Modifiable command string containing the brew instruction.
 * @param inv Reference to the current inventory.
 */
void PotionFormula::brew(std::string& input, Inventory& inv) {
    // Validate sentence prefix
    if (!StringUtil::checkAndPass(input, "Geralt ")) {
        std::cout << "INVALID\n";
        return;
    }
    if (!StringUtil::checkAndPass(input, "brews ")) {
        std::cout << "INVALID\n";
        return;
    }

    // Extract and validate potion name
    StringUtil::trim(input);
    std::string potion_name = input;
    if (!Validator::isValidPotionName(potion_name)) {
        std::cout << "INVALID\n";
        return;
    }

    // Search for known formula
    size_t idx = 0;
    bool found = false;
    for (size_t i = 0; i < recipes_.size(); ++i) {
        if (recipes_[i].potion_name() == potion_name) {
            idx = i;
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "No formula for " << potion_name << "\n";
        return;
    }

    // Check inventory for required ingredients
    if (!inv.hasIngredients(recipes_[idx].ingredients())) {
        std::cout << "Not enough ingredients\n";
        return;
    }

    // Deduct ingredients and add potion
    inv.deductIngredients(recipes_[idx].ingredients());
    inv.addPotion(potion_name, 1);
    std::cout << "Alchemy item created: " << potion_name << "\n";
}

/**
 * @brief Displays the ingredients in a potion formula, if known.
 * 
 * Expected input format:
 * "What is in <potion name>?"
 * 
 * If valid and known, outputs the sorted list of ingredients.
 * 
 * @param raw Raw query string from the user.
 */
void PotionFormula::potionQuery(const std::string& raw) const {
    std::string input = raw;
    StringUtil::trim(input);

    // Validate sentence structure
    if (!StringUtil::checkAndPass(input, "What ")) { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "is "))   { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "in "))   { std::cout << "INVALID\n"; return; }

    StringUtil::trim(input);
    if (input.empty() || input.back() != '?') {
        std::cout << "INVALID\n";
        return;
    }

    // Remove question mark
    input.pop_back();
    StringUtil::trim(input);

    // Validate potion name
    if (!Validator::isValidPotionName(input)) {
        std::cout << "INVALID\n";
        return;
    }

    // Find matching recipe
    auto it = std::find_if(
        recipes_.begin(), recipes_.end(),
        [&](const Recipe& r){ return r.potion_name() == input; }
    );
    if (it == recipes_.end()) {
        std::cout << "No formula for " << input << "\n";
        return;
    }

    // Sort ingredients by name for consistent output
    auto ingreds = it->ingredients();
    std::sort(ingreds.begin(), ingreds.end(), Util::compareIngredients);

    // Output ingredients as "<qty> <name>, ..."
    for (size_t i = 0; i < ingreds.size(); ++i) {
        std::cout << ingreds[i].getQuantity()
                  << " " << ingreds[i].getName()
                  << (i + 1 < ingreds.size() ? ", " : "\n");
    }
}
