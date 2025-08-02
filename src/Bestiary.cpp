#include "Bestiary.h"
#include "StringUtil.h"
#include "Validator.h"
#include <iostream>
#include <algorithm>

/**
 * @brief Records the effectiveness of a sign or potion against a monster.
 * 
 * Parses a sentence like "Geralt learns <counter> sign/potion is effective against <monster>"
 * and updates the bestiary entry accordingly.
 * 
 * @param raw A sentence in a strict format declaring new effectiveness knowledge.
 * 
 * Side Effects:
 * - Modifies the `entries_` list.
 * - Prints status messages to std::cout.
 */
void Bestiary::learnEffectiveness(const std::string& raw) {
    std::string input = raw;

    // Ensure the sentence starts with "Geralt learns"
    if (!StringUtil::checkAndPass(input, "Geralt ")) { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "learns ")) { std::cout << "INVALID\n"; return; }

    StringUtil::trim(input);  // Trim any leading/trailing whitespace

    bool isSign = false;
    size_t posSign = input.find(" sign ");
    size_t pos;

    // Determine if it's a sign or a potion
    if (posSign != std::string::npos) {
        pos = posSign;
        isSign = true;
    } else {
        pos = input.find(" potion ");
        if (pos == std::string::npos) {
            std::cout << "INVALID\n";
            return;
        }
    }

    // Extract countermeasure (sign or potion name)
    std::string counter = input.substr(0, pos);
    StringUtil::trim(counter);

    // Validate countermeasure name depending on type
    if (isSign) {
        if (!Validator::isValidSingleWordName(counter)) {
            std::cout << "INVALID\n";
            return;
        }
    } else {
        if (!Validator::isValidPotionName(counter)) {
            std::cout << "INVALID\n";
            return;
        }
    }

    // Remove the already processed counter name and keyword from input
    input.erase(0, pos + (isSign ? 6 : 8));  // " sign " is 6 chars, " potion " is 8

    // Validate remaining sentence structure
    if (!StringUtil::checkAndPass(input, "is "))        { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "effective ")) { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "against "))   { std::cout << "INVALID\n"; return; }

    StringUtil::trim(input);
    std::string monster = input;

    // Validate monster name
    if (!Validator::isValidSingleWordName(monster)) {
        std::cout << "INVALID\n";
        return;
    }

    // Search for existing bestiary entry
    for (auto& e : entries_) {
        if (e.monsterName == monster) {
            auto& vec = isSign ? e.effectiveSigns : e.effectivePotions;

            // If already known, print message and return
            if (std::find(vec.begin(), vec.end(), counter) != vec.end()) {
                std::cout << "Already known effectiveness\n";
                return;
            }

            // Add new countermeasure to entry
            vec.push_back(counter);
            std::cout << "Bestiary entry updated: " << monster << "\n";
            return;
        }
    }

    // No existing entry found: create new one
    Entry e;
    e.monsterName = monster;
    if (isSign) e.effectiveSigns.push_back(counter);
    else        e.effectivePotions.push_back(counter);

    entries_.push_back(std::move(e));
    std::cout << "New bestiary entry added: " << monster << "\n";
}


/**
 * @brief Simulates Geralt encountering a monster and checks whether he is prepared.
 * 
 * If Geralt has an effective sign or potion (and consumes it), he defeats the monster.
 * Otherwise, he narrowly escapes.
 * 
 * @param raw A string in the format "Geralt encounters a <monster>".
 * @param inv Reference to Geralt's inventory to check potion availability.
 * 
 * Side Effects:
 * - Modifies `inv` (potion consumed or trophy added).
 * - Outputs encounter result.
 */
void Bestiary::encounter(std::string& raw, Inventory& inv) {
    std::string input = raw;

    // Validate input format: "Geralt encounters a "
    if (!StringUtil::checkAndPass(input, "Geralt "))     { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "encounters ")) { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "a "))          { std::cout << "INVALID\n"; return; }

    StringUtil::trim(input);
    std::string monster = input;

    // Validate monster name
    if (!Validator::isValidSingleWordName(monster)) {
        std::cout << "INVALID\n";
        return;
    }

    // Search for matching entry in bestiary
    auto it = std::find_if(entries_.begin(), entries_.end(),
        [&](const Entry& e){ return e.monsterName == monster; });

    if (it == entries_.end()) {
        // Geralt doesn't know how to fight this monster
        std::cout << "Geralt is unprepared and barely escapes with his life\n";
        return;
    }

    bool prepared = !it->effectiveSigns.empty();  // Assume prepared if any signs are known

    // Try consuming any known effective potion
    for (const auto& pot : it->effectivePotions) {
        if (inv.consumePotion(pot)) {
            prepared = true;
            std::cout << "Geralt is prepared with " << pot << "\n";
            break;
        }
    }

    if (!prepared) {
        std::cout << "Geralt is unprepared and barely escapes with his life\n";
        return;
    }

    // Success: Geralt defeats the monster
    std::cout << "Geralt defeats " << monster << "\n";
    inv.addTrophy(monster, 1);  // Add monster trophy to inventory
}


/**
 * @brief Queries the effectiveness knowledge about a monster.
 * 
 * Given a sentence like "What is effective against <monster>?",
 * it outputs known signs and potions from the bestiary.
 * 
 * @param raw The input query in a specific format ending with '?'
 * 
 * Side Effects:
 * - Prints effectiveness information or unknown status to std::cout.
 */
void Bestiary::effectivenessQuery(const std::string& raw) const {
    std::string input = raw;

    // Validate the initial structure of the query
    if (!StringUtil::checkAndPass(input, "What "))          { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "is "))            { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "effective "))     { std::cout << "INVALID\n"; return; }
    if (!StringUtil::checkAndPass(input, "against "))       { std::cout << "INVALID\n"; return; }

    // Ensure the query ends with a question mark
    if (input.back() != '?') { std::cout << "INVALID\n"; return; }
    input.pop_back();  // Remove '?'
    StringUtil::trim(input);

    // Validate monster name
    if (!Validator::isValidSingleWordName(input)) {
        std::cout << "INVALID\n";
        return;
    }

    // Search for entry in bestiary
    auto it = std::find_if(entries_.begin(), entries_.end(),
        [&](const Entry& e){ return e.monsterName == input; });

    if (it == entries_.end()) {
        std::cout << "No knowledge of " << input << "\n";
        return;
    }

    // Merge signs and potions into one sorted list
    std::vector<std::string> all = it->effectivePotions;
    all.insert(all.end(), it->effectiveSigns.begin(), it->effectiveSigns.end());

    if (all.empty()) {
        std::cout << "No knowledge of " << input << "\n";
        return;
    }

    std::sort(all.begin(), all.end());  // Sort alphabetically for output consistency

    // Print effectiveness list with commas
    for (size_t i = 0; i < all.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << all[i];
    }
    std::cout << "\n";
}
