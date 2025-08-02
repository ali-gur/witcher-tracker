#include "WitcherTracker.h"
#include "StringUtil.h"
#include <iostream>
#include <sstream>

/**
 * @brief Dispatches a user command to the appropriate subsystem (inventory, potion, or bestiary).
 * 
 * This function parses a raw input command string, identifies the type of command based
 * on keywords like "Geralt", "What", or "Total", and routes the command to the correct handler.
 * 
 * Supported formats:
 * - Geralt loots ...
 * - Geralt trades ...
 * - Geralt brews ...
 * - Geralt learns ... (effectiveness or potion formula)
 * - Geralt encounters ...
 * - What is effective against ... ?
 * - What is in ... ?
 * - Total [ingredient|potion|trophy] [name]?
 * 
 * @param rawInput Raw user input command string.
 */
void WitcherTracker::processCommand(const std::string& rawInput) {
    std::string input = rawInput;
    StringUtil::trim(input);  // Trim leading/trailing whitespace

    std::istringstream iss(input);
    std::string token;

    // Extract the first word (main token)
    if (!(iss >> token)) {
        std::cout << "INVALID\n";
        return;
    }

    if (token == "Geralt") {
        std::string action;
        if (!(iss >> action)) {
            std::cout << "INVALID\n";
        }
        else if (action == "loots") {
            inv_.loot(input);  // Loot ingredients
        }
        else if (action == "trades") {
            inv_.trade(input);  // Trade trophies for ingredients
        }
        else if (action == "brews") {
            pf_.brew(input, inv_);  // Attempt to brew potion
        }
        else if (action == "learns") {
            // Distinguish between potion formula and effectiveness learning
            if (input.find("effective") != std::string::npos) {
                bt_.learnEffectiveness(input);  // Learn bestiary entry
            } else if (input.find("consists") != std::string::npos) {
                pf_.learnPotion(input);         // Learn potion recipe
            } else {
                std::cout << "INVALID\n";
            }
        }
        else if (action == "encounters") {
            bt_.encounter(input, inv_);  // Encounter a monster
        }
        else {
            std::cout << "INVALID\n";  // Unrecognized Geralt action
        }
    }
    else if (token == "What") {
        // Questions like "What is effective against ... ?" or "What is in ... ?"
        std::string isToken, next;
        if (!(iss >> isToken) || isToken != "is") {
            std::cout << "INVALID\n";
        }
        else if (!(iss >> next)) {
            std::cout << "INVALID\n";
        }
        else if (next == "effective") {
            bt_.effectivenessQuery(input);  // Query bestiary
        }
        else if (next == "in") {
            pf_.potionQuery(input);  // Query potion ingredients
        }
        else {
            std::cout << "INVALID\n";
        }
    }
    else if (token == "Total") {
        // Inventory quantity or listing query
        inv_.inventoryQuery(input);
    }
    else {
        std::cout << "INVALID\n";  // Invalid command format
    }
}
