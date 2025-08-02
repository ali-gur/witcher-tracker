#include "Inventory.h"
#include "Util.h"
#include "StringUtil.h"
#include "Validator.h"
#include <sstream>
#include <iostream>

/**
 * @brief Adds a quantity of a specific ingredient to the inventory.
 * 
 * If the ingredient already exists, increments its quantity.
 * 
 * @param name Name of the ingredient.
 * @param qty  Quantity to add.
 */
void Inventory::addIngredient(const std::string& name, int qty) {
    for (auto& it : ingredients_) {
        if (it.getName() == name) {
            // If ingredient already exists, increase its quantity.
            it.setQuantity(it.getQuantity() + qty);
            return;
        }
    }
    // Otherwise, add a new ingredient entry.
    ingredients_.emplace_back(name, qty);
}

/**
 * @brief Parses and adds a comma-separated list of ingredients.
 * 
 * Input format: "<qty> <name>, <qty> <name>, ..."
 * 
 * @param list Ingredient list string.
 */
void Inventory::addIngredients(const std::string& list) {
    std::string s = list;
    size_t pos = 0;
    while (pos < s.size()) {
        // Find next comma-separated part
        auto comma = s.find(',', pos);
        std::string part = s.substr(pos, (comma == std::string::npos ? std::string::npos : comma - pos));
        StringUtil::trim(part);

        // Parse quantity and name
        std::istringstream iss(part);
        int qty; iss >> qty;
        std::string name; std::getline(iss, name);
        StringUtil::trim(name);

        addIngredient(name, qty);

        // Move to next item
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
}

/**
 * @brief Adds a trophy to the inventory.
 * 
 * Updates quantity if the trophy already exists.
 * 
 * @param name Trophy name.
 * @param qty  Quantity to add.
 */
void Inventory::addTrophy(const std::string& name, int qty) {
    for (auto& t : trophies_) {
        if (t.getName() == name) {
            t.setQuantity(t.getQuantity() + qty);
            return;
        }
    }
    trophies_.emplace_back(name, qty);
}

/**
 * @brief Parses and adds a comma-separated list of trophies.
 * 
 * Input format: "<qty> <name>, <qty> <name>, ..."
 * 
 * @param list Trophy list string.
 */
void Inventory::addTrophies(const std::string& list) {
    std::string s = list;
    size_t pos = 0;
    while (pos < s.size()) {
        auto comma = s.find(',', pos);
        std::string part = s.substr(pos, (comma == std::string::npos ? std::string::npos : comma - pos));
        StringUtil::trim(part);

        std::istringstream iss(part);
        int qty; iss >> qty;
        std::string name; iss >> name;
        StringUtil::trim(name);

        addTrophy(name, qty);
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
}

/**
 * @brief Checks if the inventory has enough of each trophy listed.
 * 
 * @param list Trophy list string, e.g. "2 werewolf, 1 ghoul"
 * @return true if enough trophies exist, false otherwise.
 */
bool Inventory::hasEnoughTrophies(const std::string& list) const {
    if (!Validator::isValidTrophyList(list)) return false;

    std::string s = list;
    size_t pos = 0;
    while (pos < s.size()) {
        auto comma = s.find(',', pos);
        std::string part = s.substr(pos, (comma == std::string::npos ? std::string::npos : comma - pos));
        StringUtil::trim(part);

        std::istringstream iss(part);
        int need; iss >> need;
        std::string name; iss >> name;

        int have = Util::getTotalItem(trophies_, name);
        if (have < need) return false;

        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return true;
}

/**
 * @brief Deducts trophies from the inventory based on a trophy list.
 * 
 * Deletes the trophy item from the list if quantity falls to zero or below.
 * 
 * @param list Trophy list string.
 */
void Inventory::deductTrophies(const std::string& list) {
    std::string s = list;
    size_t pos = 0;
    while (pos < s.size()) {
        auto comma = s.find(',', pos);
        std::string part = s.substr(pos, (comma == std::string::npos ? std::string::npos : comma - pos));
        StringUtil::trim(part);

        std::istringstream iss(part);
        int qty; iss >> qty;
        std::string name; iss >> name;

        for (size_t i = 0; i < trophies_.size(); ++i) {
            if (trophies_[i].getName() == name) {
                int rem = trophies_[i].getQuantity() - qty;
                if (rem > 0)
                    trophies_[i].setQuantity(rem);
                else
                    trophies_.erase(trophies_.begin() + i);
                break;
            }
        }

        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
}

/**
 * @brief Adds a potion to the inventory or increments quantity.
 * 
 * @param name Potion name.
 * @param qty  Quantity to add.
 */
void Inventory::addPotion(const std::string& name, int qty) {
    for (auto& p : potions_) {
        if (p.getName() == name) {
            p.setQuantity(p.getQuantity() + qty);
            return;
        }
    }
    potions_.emplace_back(name, qty);
}

/**
 * @brief Processes inventory-related queries.
 * 
 * Example input:
 *   - "Total ingredient berbercane fruit?"
 *   - "Total potion?"
 * 
 * Outputs total quantity or all items in a category.
 * 
 * @param raw User input query.
 */
void Inventory::inventoryQuery(const std::string& raw) const {
    std::string input = raw;
    StringUtil::trim(input);

    // Ensure single trailing question mark
    auto qPos = input.find('?');
    if (qPos == std::string::npos) { std::cout << "INVALID\n"; return; }

    // Must only be whitespace after '?'
    for (size_t i = qPos + 1; i < input.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(input[i]))) {
            std::cout << "INVALID\n"; return;
        }
    }

    if (input.find('?', qPos + 1) != std::string::npos) {
        std::cout << "INVALID\n"; return;
    }

    input.resize(qPos);
    StringUtil::trim(input);

    // Check prefix
    if (input.compare(0, 6, "Total ") != 0) {
        std::cout << "INVALID\n"; return;
    }

    std::string rest = input.substr(6);
    StringUtil::trim(rest);

    // Parse category and optional item name
    std::istringstream iss(rest);
    std::string category, item;
    iss >> category;
    std::getline(iss, item);
    if (!item.empty()) StringUtil::trim(item);

    // Validate category
    if (category != "ingredient" && category != "trophy" && category != "potion") {
        std::cout << "INVALID\n"; return;
    }

    // If item is empty, print all
    if (item.empty()) {
        if (category == "ingredient") Util::getAllItems(ingredients_);
        else if (category == "trophy") Util::getAllItems(trophies_);
        else                          Util::getAllItems(potions_);
        return;
    }

    // Validate and print specific item count
    if (category == "potion") {
        if (!Validator::isValidPotionName(item)) {
            std::cout << "INVALID\n"; return;
        }
        std::cout << Util::getTotalItem(potions_, item) << "\n";
    } else {
        if (item.find(' ') != std::string::npos || !Validator::isValidSingleWordName(item)) {
            std::cout << "INVALID\n"; return;
        }
        if (category == "ingredient") {
            std::cout << Util::getTotalItem(ingredients_, item) << "\n";
        } else {
            std::cout << Util::getTotalItem(trophies_, item) << "\n";
        }
    }
}

/**
 * @brief Parses and adds looted ingredients to inventory.
 * 
 * Expected input: "Geralt loots <ingredient list>"
 * 
 * @param raw Input command string.
 */
void Inventory::loot(const std::string& raw) {
    std::string input = raw;
    if (!StringUtil::checkAndPass(input, "Geralt ")) { std::cout<<"INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "loots "))  { std::cout<<"INVALID\n"; return; }
    StringUtil::trim(input);
    if (!Validator::isValidIngredientList(input))    { std::cout<<"INVALID\n"; return; }
    addIngredients(input);
    std::cout << "Alchemy ingredients obtained\n";
}

/**
 * @brief Handles trade of trophies for ingredients.
 * 
 * Expected input: "Geralt trades <trophy list> trophy for <ingredient list>"
 * 
 * @param raw Input command string.
 */
void Inventory::trade(const std::string& raw) {
    std::string input = raw;
    if (!StringUtil::checkAndPass(input, "Geralt ")) { std::cout<<"INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "trades ")) { std::cout<<"INVALID\n"; return; }

    auto pos = input.find(" trophy ");
    if (pos == std::string::npos) { std::cout<<"INVALID\n"; return; }

    std::string trophyList = input.substr(0, pos);
    StringUtil::trim(trophyList);

    std::string rest = input.substr(pos + 8);
    if (!StringUtil::checkAndPass(rest, "for ")) { std::cout<<"INVALID\n"; return; }
    StringUtil::trim(rest);

    if (!Validator::isValidTrophyList(trophyList) ||
        !Validator::isValidIngredientList(rest)) {
        std::cout<<"INVALID\n"; return;
    }

    if (!hasEnoughTrophies(trophyList)) {
        std::cout<<"Not enough trophies\n"; return;
    }

    deductTrophies(trophyList);
    addIngredients(rest);
    std::cout << "Trade successful\n";
}

/**
 * @brief Checks if the inventory has enough ingredients for a recipe.
 * 
 * @param required List of required items with quantities.
 * @return true if all required ingredients are present in sufficient quantity.
 */
bool Inventory::hasIngredients(const std::vector<Item>& required) const {
    for (const auto& req : required) {
        int have = Util::getTotalItem(ingredients_, req.getName());
        if (have < req.getQuantity()) return false;
    }
    return true;
}

/**
 * @brief Deducts required ingredients from inventory after crafting.
 * 
 * Deletes items when quantity drops to zero.
 * 
 * @param required List of required items with quantities.
 */
void Inventory::deductIngredients(const std::vector<Item>& required) {
    for (const auto& req : required) {
        const std::string& name = req.getName();
        int need = req.getQuantity();

        for (size_t i = 0; i < ingredients_.size(); ++i) {
            if (ingredients_[i].getName() == name) {
                int rem = ingredients_[i].getQuantity() - need;
                if (rem > 0)
                    ingredients_[i].setQuantity(rem);
                else
                    ingredients_.erase(ingredients_.begin() + i);
                break;
            }
        }
    }
}

/**
 * @brief Returns read-only access to all potions.
 */
const std::vector<Item>& Inventory::getPotions() const {
    return potions_;
}

/**
 * @brief Returns mutable access to all potions.
 */
std::vector<Item>& Inventory::getPotions() {
    return potions_;
}

/**
 * @brief Consumes one potion of the given name if available.
 * 
 * @param name Name of the potion to consume.
 * @return true if potion was found and consumed; false otherwise.
 */
bool Inventory::consumePotion(const std::string& name) {
    for (auto& p : potions_) {
        if (p.getName() == name && p.getQuantity() > 0) {
            p.setQuantity(p.getQuantity() - 1);
            return true;
        }
    }
    return false;
}
