#pragma once
#include <string>
#include "Inventory.h"
#include "PotionFormula.h"
#include "Bestiary.h"

/// @class WitcherTracker
/// @brief The main command processor that coordinates actions and queries
///        between Inventory, PotionFormula, and Bestiary based on user input.
///        Acts as the controller of the whole interpreter.
class WitcherTracker {
public:
    void processCommand(const std::string& rawInput);

private:
    Inventory inv_;
    PotionFormula pf_;
    Bestiary bt_;
};
