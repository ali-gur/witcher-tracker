#pragma once
#include <string>

/// @class Item
/// @brief Represents an item in Geralt's inventory, such as an ingredient, potion, or trophy.
class Item {
public:
    // Constructor: Initializes an Item with an optional name and quantity.
    // If no arguments are passed, defaults to empty name and zero quantity.
    Item(const std::string& name = "", int quantity = 0);

    // Returns the name of the item (read-only access).
    const std::string& getName() const;

    // Returns the current quantity of the item.
    int getQuantity() const;

    // Sets the name of the item to the provided string.
    void setName(const std::string& name);

    // Sets the quantity of the item to the provided value.
    void setQuantity(int quantity);

private:
    std::string name_;  // Holds the name of the item.
    int quantity_;      // Holds the current quantity of the item.
};
