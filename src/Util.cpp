#include "Util.h"
#include <iostream>
#include <algorithm>

/**
 * @brief Computes the total quantity of an item by name from a list.
 * 
 * @param items A vector of Item objects (e.g., potions, ingredients, trophies).
 * @param name The name of the item to search for.
 * @return int Total quantity of items with the given name.
 */
int Util::getTotalItem(const std::vector<Item>& items, const std::string& name) {
    int total = 0;
    for (const auto& itm : items) {
        if (itm.getName() == name) {
            total += itm.getQuantity();  // Sum up matching quantities
        }
    }
    return total;
}

/**
 * @brief Prints all items in a vector sorted by name.
 * 
 * If the list is empty, prints "None". Otherwise, prints each item as "<qty> <name>",
 * separated by commas.
 * 
 * @param items Vector of Item objects to print.
 */
void Util::getAllItems(const std::vector<Item>& items) {
    if (items.empty()) {
        std::cout << "None\n";  // Graceful handling of empty inventory
        return;
    }

    auto sorted = items;  // Copy items to avoid mutating the original vector
    std::sort(sorted.begin(), sorted.end(), Util::compareItemsByName);

    // Output items in "<qty> <name>, ..." format
    for (size_t i = 0; i < sorted.size(); ++i) {
        std::cout << sorted[i].getQuantity()
                  << " " << sorted[i].getName()
                  << (i + 1 < sorted.size() ? ", " : "\n");
    }
}

/**
 * @brief Comparison function to sort items alphabetically by name.
 * 
 * @param a First item.
 * @param b Second item.
 * @return true if name of a is lexicographically less than name of b.
 */
bool Util::compareItemsByName(const Item& a, const Item& b) {
    return a.getName() < b.getName();
}

/**
 * @brief Comparison function to sort ingredients by descending quantity,
 *        then alphabetically by name if quantities are equal.
 * 
 * Used for displaying potion formula ingredients in a meaningful order.
 * 
 * @param a First item.
 * @param b Second item.
 * @return true if a should come before b based on quantity and name.
 */
bool Util::compareIngredients(const Item& a, const Item& b) {
    if (a.getQuantity() != b.getQuantity())
        return a.getQuantity() > b.getQuantity();  // Sort descending by quantity
    return a.getName() < b.getName();             // Tie-breaker: ascending name
}
