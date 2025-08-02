#pragma once
#include <vector>
#include <string>
#include "Item.h"

/// Forward declarations to avoid circular includes
namespace Util {
    int getTotalItem(const std::vector<Item>&, const std::string&);
    void getAllItems(const std::vector<Item>&);
}
namespace Validator {
    bool isValidIngredientList(const std::string&);
    bool isValidTrophyList(const std::string&);
    bool isValidPotionName(const std::string&);
    bool isValidSingleWordName(const std::string&);
}
namespace StringUtil {
    void trim(std::string&);
    bool checkAndPass(std::string&, const std::string&);
}

/// @class Inventory
/// @brief Manages Geralt’s alchemy ingredients, potions, and monster trophies.
///        Supports parsing input sentences, performing inventory actions, querying data, and enforcing grammar rules.
class Inventory {
public:
    void addIngredient(const std::string& name, int qty);
    void addIngredients(const std::string& list);
    void addTrophy(const std::string& name, int qty);
    void addTrophies(const std::string& list);
    bool hasEnoughTrophies(const std::string& list) const;
    void deductTrophies(const std::string& list);
    void addPotion(const std::string& name, int qty);
    void inventoryQuery(const std::string& raw) const;
    void loot(const std::string& raw);
    void trade(const std::string& raw);
    bool hasIngredients(const std::vector<Item>& required) const;
    void deductIngredients(const std::vector<Item>& required);

    // Accessors
    const std::vector<Item>& getPotions() const;
    std::vector<Item>& getPotions();

    // Potion consumption
    bool consumePotion(const std::string& name);

private:
    std::vector<Item> ingredients_;
    std::vector<Item> trophies_;
    std::vector<Item> potions_;
};
