#pragma once

#include <string>
#include <vector>

class Allergen {
public:
    Allergen(const std::string& name, const std::string& description = "");
    void rename(const std::string& name);
    void updateDescription(const std::string& description);
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;

private:
    std::string id;
    std::string name;
    std::string description;
};

class Ingredient {
public:
    Ingredient(const std::string& name, const std::string& unit,
               double stock, double unitCost);
    void rename(const std::string& name);
    void updateUnit(const std::string& unit);
    void restock(double quantity);
    void consume(double quantity);
    void updateUnitCost(double cost);
    void addAllergen(const std::string& allergenId);
    void removeAllergen(const std::string& allergenId);
    bool hasAllergen(const std::string& allergenId) const;
    bool hasStock(double quantity) const;
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getUnit() const;
    double getStock() const;
    double getUnitCost() const;
    const std::vector<std::string>& getAllergenIds() const;

private:
    std::string id;
    std::string name;
    std::string unit;
    double stock;
    double unitCost;
    std::vector<std::string> allergenIds;
};

class RecipeItem {
public:
    RecipeItem(const std::string& ingredientId, double quantity,
               const std::string& unit);
    void changeQuantity(double quantity);
    void changeUnit(const std::string& unit);
    const std::string& getIngredientId() const;
    double getQuantity() const;
    const std::string& getUnit() const;

private:
    std::string ingredientId;
    double quantity;
    std::string unit;
};

class Recipe {
public:
    explicit Recipe(const std::string& name);
    void rename(const std::string& name);
    void addItem(const RecipeItem& item);
    void removeItem(const std::string& ingredientId);
    void updateItem(const std::string& ingredientId, double quantity);
    bool containsIngredient(const std::string& ingredientId) const;
    double calculateCost(const std::vector<Ingredient>& ingredients) const;
    bool hasAllergen(const std::string& allergenId,
                     const std::vector<Ingredient>& ingredients) const;
    const std::string& getId() const;
    const std::string& getName() const;
    const std::vector<RecipeItem>& getItems() const;

private:
    std::string id;
    std::string name;
    std::vector<RecipeItem> items;
};

class DishVariant {
public:
    DishVariant(const std::string& name, double additionalPrice);
    void rename(const std::string& name);
    void updateAdditionalPrice(double price);
    const std::string& getId() const;
    const std::string& getName() const;
    double getAdditionalPrice() const;

private:
    std::string id;
    std::string name;
    double additionalPrice;
};

class MenuDish {
public:
    MenuDish(const std::string& name, const std::string& description,
             const std::string& categoryId, double price, const Recipe& recipe);
    void rename(const std::string& name);
    void updateDescription(const std::string& description);
    void updatePrice(double price);
    void setAvailable(bool available);
    void addVariant(const DishVariant& variant);
    void removeVariant(const std::string& variantId);
    void addAllergen(const std::string& allergenId);
    void removeAllergen(const std::string& allergenId);
    bool containsAllergen(const std::string& allergenId) const;
    double getPriceWithVariant(const std::string& variantId) const;
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::string& getCategoryId() const;
    double getPrice() const;
    bool isAvailable() const;
    const Recipe& getRecipe() const;
    const std::vector<DishVariant>& getVariants() const;
    const std::vector<std::string>& getAllergenIds() const;

private:
    std::string id;
    std::string name;
    std::string description;
    std::string categoryId;
    double price;
    bool available;
    Recipe recipe;
    std::vector<DishVariant> variants;
    std::vector<std::string> allergenIds;
};

class MenuCategory {
public:
    MenuCategory(const std::string& name, const std::string& description = "");
    void rename(const std::string& name);
    void updateDescription(const std::string& description);
    void setActive(bool active);
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    bool isActive() const;

private:
    std::string id;
    std::string name;
    std::string description;
    bool active;
};

class Menu {
public:
    explicit Menu(const std::string& name);
    void rename(const std::string& name);
    void setActive(bool active);
    void addCategory(const MenuCategory& category);
    void removeCategory(const std::string& categoryId);
    void addDish(const MenuDish& dish);
    void removeDish(const std::string& dishId);
    void updateDishAvailability(const std::string& dishId, bool available);
    const MenuCategory& findCategory(const std::string& categoryId) const;
    const MenuDish& findDish(const std::string& dishId) const;
    std::vector<MenuDish> getAvailableDishes() const;
    std::vector<MenuDish> getDishesByCategory(const std::string& categoryId) const;
    bool containsDish(const std::string& dishId) const;
    std::size_t getDishCount() const;
    std::size_t getCategoryCount() const;
    const std::string& getId() const;
    const std::string& getName() const;
    bool isActive() const;
    const std::vector<MenuCategory>& getCategories() const;
    const std::vector<MenuDish>& getDishes() const;

private:
    std::string id;
    std::string name;
    bool active;
    std::vector<MenuCategory> categories;
    std::vector<MenuDish> dishes;
};
