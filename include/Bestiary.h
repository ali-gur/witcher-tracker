#pragma once
#include <string>
#include <vector>
#include "Inventory.h"

/// @class Bestiary
/// @brief Stores monster entries and manages knowledge of signs and potions effective against each monster.
///        Supports learning, querying, and combat interaction (encounters).
class Bestiary {
public:
    void learnEffectiveness(const std::string& raw);
    void encounter(std::string& raw, Inventory& inv);
    void effectivenessQuery(const std::string& raw) const;

private:
    struct Entry {
        std::string               monsterName;
        std::vector<std::string> effectivePotions;
        std::vector<std::string> effectiveSigns;
    };

    std::vector<Entry> entries_;
};
