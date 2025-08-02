#pragma once
#include <vector>
#include <string>
#include "Item.h"

/// @brief Utility functions for sorting and querying items in the inventory.
namespace Util {

    // Returns the total quantity of items in the list whose names exactly match the given name
    int getTotalItem(const std::vector<Item>& items, const std::string& name);

    // Prints all items sorted by name in ascending order (A–Z)
    void getAllItems(const std::vector<Item>& items);

    // Comparator: Alphabetical (ascending) comparison based on item name
    bool compareItemsByName(const Item& a, const Item& b);

    // Comparator: Sort by quantity (descending), then name (ascending) for tie-breaking
    bool compareIngredients(const Item& a, const Item& b);

}
