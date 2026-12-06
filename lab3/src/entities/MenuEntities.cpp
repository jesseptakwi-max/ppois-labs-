#include "entities/MenuEntities.h"

#include <algorithm>
#include <cmath>

#include "exceptions/RestaurantExceptions.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

namespace {
void requireText(const std::string& value, const std::string& field) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException(field + " is required.");
    }
}

void requirePositive(double value, const std::string& field) {
    if (!std::isfinite(value) || value <= 0.0) {
        throw InvalidRestaurantDataException(field + " must be positive.");
    }
}

void requireNonNegative(double value, const std::string& field) {
    if (!std::isfinite(value) || value < 0.0) {
        throw InvalidRestaurantDataException(field + " cannot be negative.");
    }
}
}

Allergen::Allergen(const std::string& nameValue,
                   const std::string& descriptionValue)
    : id(IDGenerator::generate("ALG")), name(nameValue),
      description(descriptionValue) {
    requireText(name, "Allergen name");
}

void Allergen::rename(const std::string& value) {
    requireText(value, "Allergen name");
    name = value;
}

void Allergen::updateDescription(const std::string& value) {
    description = value;
}

const std::string& Allergen::getId() const { return id; }
const std::string& Allergen::getName() const { return name; }
const std::string& Allergen::getDescription() const { return description; }

Ingredient::Ingredient(const std::string& nameValue,
                       const std::string& unitValue,
                       double stockValue, double unitCostValue)
    : id(IDGenerator::generate("ING")), name(nameValue), unit(unitValue),
      stock(stockValue), unitCost(unitCostValue) {
    requireText(name, "Ingredient name");
    requireText(unit, "Ingredient unit");
    requireNonNegative(stock, "Ingredient stock");
    requireNonNegative(unitCost, "Ingredient unit cost");
}

void Ingredient::rename(const std::string& value) {
    requireText(value, "Ingredient name");
    name = value;
}

void Ingredient::updateUnit(const std::string& value) {
    requireText(value, "Ingredient unit");
    unit = value;
}

void Ingredient::restock(double quantity) {
    requirePositive(quantity, "Restock quantity");
    stock += quantity;
}

void Ingredient::consume(double quantity) {
    requirePositive(quantity, "Consumption quantity");
    if (!hasStock(quantity)) {
        throw InsufficientStockException("Insufficient ingredient stock.");
    }
    stock -= quantity;
}

void Ingredient::updateUnitCost(double cost) {
    requireNonNegative(cost, "Ingredient unit cost");
    unitCost = cost;
}

void Ingredient::addAllergen(const std::string& allergenId) {
    requireText(allergenId, "Allergen ID");
    if (!hasAllergen(allergenId)) {
        allergenIds.push_back(allergenId);
    }
}

void Ingredient::removeAllergen(const std::string& allergenId) {
    auto it = std::find(allergenIds.begin(), allergenIds.end(), allergenId);
    if (it == allergenIds.end()) {
        throw InvalidRestaurantDataException("Ingredient allergen not found.");
    }
    allergenIds.erase(it);
}

bool Ingredient::hasAllergen(const std::string& allergenId) const {
    return std::find(allergenIds.begin(), allergenIds.end(), allergenId)
        != allergenIds.end();
}

bool Ingredient::hasStock(double quantity) const {
    return std::isfinite(quantity) && quantity > 0.0 && stock >= quantity;
}

const std::string& Ingredient::getId() const { return id; }
const std::string& Ingredient::getName() const { return name; }
const std::string& Ingredient::getUnit() const { return unit; }
double Ingredient::getStock() const { return stock; }
double Ingredient::getUnitCost() const { return unitCost; }
const std::vector<std::string>& Ingredient::getAllergenIds() const {
    return allergenIds;
}

RecipeItem::RecipeItem(const std::string& ingredientIdValue,
                       double quantityValue, const std::string& unitValue)
    : ingredientId(ingredientIdValue), quantity(quantityValue), unit(unitValue) {
    requireText(ingredientId, "Recipe ingredient ID");
    requirePositive(quantity, "Recipe quantity");
    requireText(unit, "Recipe item unit");
}

void RecipeItem::changeQuantity(double value) {
    requirePositive(value, "Recipe quantity");
    quantity = value;
}

void RecipeItem::changeUnit(const std::string& value) {
    requireText(value, "Recipe item unit");
    unit = value;
}

const std::string& RecipeItem::getIngredientId() const { return ingredientId; }
double RecipeItem::getQuantity() const { return quantity; }
const std::string& RecipeItem::getUnit() const { return unit; }

Recipe::Recipe(const std::string& nameValue)
    : id(IDGenerator::generate("RCP")), name(nameValue) {
    requireText(name, "Recipe name");
}

void Recipe::rename(const std::string& value) {
    requireText(value, "Recipe name");
    name = value;
}

void Recipe::addItem(const RecipeItem& item) {
    if (containsIngredient(item.getIngredientId())) {
        throw InvalidRestaurantDataException("Ingredient already exists in recipe.");
    }
    items.push_back(item);
}

void Recipe::removeItem(const std::string& ingredientId) {
    auto it = std::find_if(items.begin(), items.end(),
        [&](const RecipeItem& item) {
            return item.getIngredientId() == ingredientId;
        });
    if (it == items.end()) {
        throw InvalidRestaurantDataException("Recipe ingredient not found.");
    }
    items.erase(it);
}

void Recipe::updateItem(const std::string& ingredientId, double quantity) {
    auto it = std::find_if(items.begin(), items.end(),
        [&](const RecipeItem& item) {
            return item.getIngredientId() == ingredientId;
        });
    if (it == items.end()) {
        throw InvalidRestaurantDataException("Recipe ingredient not found.");
    }
    it->changeQuantity(quantity);
}

bool Recipe::containsIngredient(const std::string& ingredientId) const {
    return std::any_of(items.begin(), items.end(),
        [&](const RecipeItem& item) {
            return item.getIngredientId() == ingredientId;
        });
}

double Recipe::calculateCost(
    const std::vector<Ingredient>& ingredients) const {
    double total = 0.0;
    for (const auto& item : items) {
        auto it = std::find_if(ingredients.begin(), ingredients.end(),
            [&](const Ingredient& ingredient) {
                return ingredient.getId() == item.getIngredientId();
            });
        if (it == ingredients.end()) {
            throw InvalidRestaurantDataException(
                "Recipe references an unknown ingredient.");
        }
        total += item.getQuantity() * it->getUnitCost();
    }
    return total;
}

bool Recipe::hasAllergen(
    const std::string& allergenId,
    const std::vector<Ingredient>& ingredients) const {
    for (const auto& item : items) {
        auto it = std::find_if(ingredients.begin(), ingredients.end(),
            [&](const Ingredient& ingredient) {
                return ingredient.getId() == item.getIngredientId();
            });
        if (it == ingredients.end()) {
            throw InvalidRestaurantDataException(
                "Recipe references an unknown ingredient.");
        }
        if (it->hasAllergen(allergenId)) {
            return true;
        }
    }
    return false;
}

const std::string& Recipe::getId() const { return id; }
const std::string& Recipe::getName() const { return name; }
const std::vector<RecipeItem>& Recipe::getItems() const { return items; }

DishVariant::DishVariant(const std::string& nameValue, double priceValue)
    : id(IDGenerator::generate("VAR")), name(nameValue),
      additionalPrice(priceValue) {
    requireText(name, "Variant name");
    requireNonNegative(additionalPrice, "Variant additional price");
}

void DishVariant::rename(const std::string& value) {
    requireText(value, "Variant name");
    name = value;
}

void DishVariant::updateAdditionalPrice(double value) {
    requireNonNegative(value, "Variant additional price");
    additionalPrice = value;
}

const std::string& DishVariant::getId() const { return id; }
const std::string& DishVariant::getName() const { return name; }
double DishVariant::getAdditionalPrice() const { return additionalPrice; }

MenuDish::MenuDish(const std::string& nameValue,
                   const std::string& descriptionValue,
                   const std::string& categoryIdValue, double priceValue,
                   const Recipe& recipeValue)
    : id(IDGenerator::generate("DSH")), name(nameValue),
      description(descriptionValue), categoryId(categoryIdValue),
      price(priceValue), available(true), recipe(recipeValue) {
    requireText(name, "Dish name");
    requireText(categoryId, "Dish category ID");
    requirePositive(price, "Dish price");
}

void MenuDish::rename(const std::string& value) {
    requireText(value, "Dish name");
    name = value;
}

void MenuDish::updateDescription(const std::string& value) {
    description = value;
}

void MenuDish::updatePrice(double value) {
    requirePositive(value, "Dish price");
    price = value;
}

void MenuDish::setAvailable(bool value) { available = value; }

void MenuDish::addVariant(const DishVariant& variant) {
    auto it = std::find_if(variants.begin(), variants.end(),
        [&](const DishVariant& current) {
            return current.getId() == variant.getId();
        });
    if (it != variants.end()) {
        throw InvalidMenuDishException("Dish variant already exists.");
    }
    variants.push_back(variant);
}

void MenuDish::removeVariant(const std::string& variantId) {
    auto it = std::find_if(variants.begin(), variants.end(),
        [&](const DishVariant& variant) {
            return variant.getId() == variantId;
        });
    if (it == variants.end()) {
        throw InvalidMenuDishException("Dish variant not found.");
    }
    variants.erase(it);
}

void MenuDish::addAllergen(const std::string& allergenId) {
    requireText(allergenId, "Allergen ID");
    if (!containsAllergen(allergenId)) {
        allergenIds.push_back(allergenId);
    }
}

void MenuDish::removeAllergen(const std::string& allergenId) {
    auto it = std::find(allergenIds.begin(), allergenIds.end(), allergenId);
    if (it == allergenIds.end()) {
        throw InvalidMenuDishException("Dish allergen not found.");
    }
    allergenIds.erase(it);
}

bool MenuDish::containsAllergen(const std::string& allergenId) const {
    return std::find(allergenIds.begin(), allergenIds.end(), allergenId)
        != allergenIds.end();
}

double MenuDish::getPriceWithVariant(const std::string& variantId) const {
    auto it = std::find_if(variants.begin(), variants.end(),
        [&](const DishVariant& variant) {
            return variant.getId() == variantId;
        });
    if (it == variants.end()) {
        throw InvalidMenuDishException("Dish variant not found.");
    }
    return price + it->getAdditionalPrice();
}

const std::string& MenuDish::getId() const { return id; }
const std::string& MenuDish::getName() const { return name; }
const std::string& MenuDish::getDescription() const { return description; }
const std::string& MenuDish::getCategoryId() const { return categoryId; }
double MenuDish::getPrice() const { return price; }
bool MenuDish::isAvailable() const { return available; }
const Recipe& MenuDish::getRecipe() const { return recipe; }
const std::vector<DishVariant>& MenuDish::getVariants() const {
    return variants;
}
const std::vector<std::string>& MenuDish::getAllergenIds() const {
    return allergenIds;
}

MenuCategory::MenuCategory(const std::string& nameValue,
                           const std::string& descriptionValue)
    : id(IDGenerator::generate("CAT")), name(nameValue),
      description(descriptionValue), active(true) {
    requireText(name, "Menu category name");
}

void MenuCategory::rename(const std::string& value) {
    requireText(value, "Menu category name");
    name = value;
}

void MenuCategory::updateDescription(const std::string& value) {
    description = value;
}

void MenuCategory::setActive(bool value) { active = value; }
const std::string& MenuCategory::getId() const { return id; }
const std::string& MenuCategory::getName() const { return name; }
const std::string& MenuCategory::getDescription() const {
    return description;
}
bool MenuCategory::isActive() const { return active; }

Menu::Menu(const std::string& nameValue)
    : id(IDGenerator::generate("MNU")), name(nameValue), active(true) {
    requireText(name, "Menu name");
}

void Menu::rename(const std::string& value) {
    requireText(value, "Menu name");
    name = value;
}

void Menu::setActive(bool value) { active = value; }

void Menu::addCategory(const MenuCategory& category) {
    if (std::any_of(categories.begin(), categories.end(),
        [&](const MenuCategory& current) {
            return current.getId() == category.getId();
        })) {
        throw InvalidRestaurantDataException("Menu category already exists.");
    }
    categories.push_back(category);
}

void Menu::removeCategory(const std::string& categoryId) {
    if (std::any_of(dishes.begin(), dishes.end(),
        [&](const MenuDish& dish) {
            return dish.getCategoryId() == categoryId;
        })) {
        throw InvalidRestaurantDataException(
            "Cannot remove a category that still contains dishes.");
    }
    auto it = std::find_if(categories.begin(), categories.end(),
        [&](const MenuCategory& category) {
            return category.getId() == categoryId;
        });
    if (it == categories.end()) {
        throw InvalidRestaurantDataException("Menu category not found.");
    }
    categories.erase(it);
}

void Menu::addDish(const MenuDish& dish) {
    if (!active) {
        throw InvalidMenuDishException("Cannot add a dish to an inactive menu.");
    }
    findCategory(dish.getCategoryId());
    if (!findCategory(dish.getCategoryId()).isActive()) {
        throw InvalidMenuDishException("Cannot use an inactive menu category.");
    }
    if (containsDish(dish.getId())) {
        throw InvalidMenuDishException("Dish already exists in menu.");
    }
    dishes.push_back(dish);
}

void Menu::removeDish(const std::string& dishId) {
    auto it = std::find_if(dishes.begin(), dishes.end(),
        [&](const MenuDish& dish) {
            return dish.getId() == dishId;
        });
    if (it == dishes.end()) {
        throw MenuDishNotFoundException("Dish not found in menu.");
    }
    dishes.erase(it);
}

void Menu::updateDishAvailability(const std::string& dishId, bool available) {
    auto it = std::find_if(dishes.begin(), dishes.end(),
        [&](const MenuDish& dish) {
            return dish.getId() == dishId;
        });
    if (it == dishes.end()) {
        throw MenuDishNotFoundException("Dish not found in menu.");
    }
    it->setAvailable(available);
}

const MenuCategory& Menu::findCategory(const std::string& categoryId) const {
    auto it = std::find_if(categories.begin(), categories.end(),
        [&](const MenuCategory& category) {
            return category.getId() == categoryId;
        });
    if (it == categories.end()) {
        throw InvalidRestaurantDataException("Menu category not found.");
    }
    return *it;
}

const MenuDish& Menu::findDish(const std::string& dishId) const {
    auto it = std::find_if(dishes.begin(), dishes.end(),
        [&](const MenuDish& dish) {
            return dish.getId() == dishId;
        });
    if (it == dishes.end()) {
        throw MenuDishNotFoundException("Dish not found in menu.");
    }
    return *it;
}

std::vector<MenuDish> Menu::getAvailableDishes() const {
    std::vector<MenuDish> result;
    if (!active) {
        return result;
    }
    for (const auto& dish : dishes) {
        if (dish.isAvailable() && findCategory(dish.getCategoryId()).isActive()) {
            result.push_back(dish);
        }
    }
    return result;
}

std::vector<MenuDish> Menu::getDishesByCategory(
    const std::string& categoryId) const {
    findCategory(categoryId);
    std::vector<MenuDish> result;
    for (const auto& dish : dishes) {
        if (dish.getCategoryId() == categoryId) {
            result.push_back(dish);
        }
    }
    return result;
}

bool Menu::containsDish(const std::string& dishId) const {
    return std::any_of(dishes.begin(), dishes.end(),
        [&](const MenuDish& dish) {
            return dish.getId() == dishId;
        });
}

std::size_t Menu::getDishCount() const { return dishes.size(); }
std::size_t Menu::getCategoryCount() const { return categories.size(); }
const std::string& Menu::getId() const { return id; }
const std::string& Menu::getName() const { return name; }
bool Menu::isActive() const { return active; }
const std::vector<MenuCategory>& Menu::getCategories() const {
    return categories;
}
const std::vector<MenuDish>& Menu::getDishes() const { return dishes; }
