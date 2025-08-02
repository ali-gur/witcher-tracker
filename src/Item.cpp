#include "Item.h"

/**
 * @brief Constructs an Item with a name and quantity.
 * 
 * @param name The name of the item (e.g., "ghoul", "white honey").
 * @param quantity The amount associated with this item.
 */
Item::Item(const std::string& name, int quantity)
    : name_(name), quantity_(quantity) {}  // Initialize member variables using initializer list

/**
 * @brief Retrieves the name of the item.
 * 
 * @return const reference to the item's name.
 */
const std::string& Item::getName() const {
    return name_;
}

/**
 * @brief Retrieves the quantity of the item.
 * 
 * @return Integer quantity of the item.
 */
int Item::getQuantity() const {
    return quantity_;
}

/**
 * @brief Sets the name of the item.
 * 
 * @param name The new name to assign.
 */
void Item::setName(const std::string& name) {
    name_ = name;
}

/**
 * @brief Sets the quantity of the item.
 * 
 * @param quantity The new quantity to assign.
 */
void Item::setQuantity(int quantity) {
    quantity_ = quantity;
}
