#include "Recipe.h"

/**
 * @brief Constructs a Recipe with a given potion name and list of ingredients.
 * 
 * @param name The name of the potion this recipe describes.
 * @param ingreds A vector of Items representing ingredients and their quantities.
 */
Recipe::Recipe(const std::string& name, const std::vector<Item>& ingreds)
    : potion_name_(name), ingredients_(ingreds) {}  // Initialize member variables

/**
 * @brief Retrieves the name of the potion for this recipe.
 * 
 * @return const reference to the potion name string.
 */
const std::string& Recipe::potion_name() const {
    return potion_name_;
}

/**
 * @brief Retrieves the list of ingredients required for the potion.
 * 
 * @return const reference to a vector of Item objects (ingredient name and quantity).
 */
const std::vector<Item>& Recipe::ingredients() const {
    return ingredients_;
}
