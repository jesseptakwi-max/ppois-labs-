#include <catch2/catch_test_macros.hpp>

#include "entities/MenuEntities.h"
#include "exceptions/RestaurantExceptions.h"

TEST_CASE("Allergen validates and updates its information") {
    Allergen allergen("Peanuts", "Peanut products");
    REQUIRE_FALSE(allergen.getId().empty());
    REQUIRE(allergen.getName() == "Peanuts");
    allergen.rename("Tree nuts");
    allergen.updateDescription("Nut allergens");
    REQUIRE(allergen.getName() == "Tree nuts");
    REQUIRE(allergen.getDescription() == "Nut allergens");
    REQUIRE_THROWS_AS(Allergen(""), InvalidRestaurantDataException);
}

TEST_CASE("Ingredient manages stock, cost, and allergens") {
    Ingredient ingredient("Flour", "kg", 10.0, 2.5);
    REQUIRE(ingredient.getStock() == 10.0);
    REQUIRE(ingredient.hasStock(5.0));
    ingredient.consume(3.0);
    REQUIRE(ingredient.getStock() == 7.0);
    ingredient.restock(2.0);
    REQUIRE(ingredient.getStock() == 9.0);
    ingredient.updateUnitCost(3.0);
    REQUIRE(ingredient.getUnitCost() == 3.0);

    ingredient.addAllergen("ALG-000001");
    ingredient.addAllergen("ALG-000001");
    REQUIRE(ingredient.getAllergenIds().size() == 1);
    REQUIRE(ingredient.hasAllergen("ALG-000001"));
    ingredient.removeAllergen("ALG-000001");
    REQUIRE_FALSE(ingredient.hasAllergen("ALG-000001"));

    REQUIRE_THROWS_AS(ingredient.consume(100.0), InsufficientStockException);
    REQUIRE_THROWS_AS(ingredient.consume(0.0), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(ingredient.restock(-1.0), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(Ingredient("Rice", "", 1.0, 1.0),
                      InvalidRestaurantDataException);
}

TEST_CASE("RecipeItem validates and updates quantity") {
    RecipeItem item("ING-000001", 2.0, "kg");
    REQUIRE(item.getQuantity() == 2.0);
    item.changeQuantity(3.5);
    item.changeUnit("grams");
    REQUIRE(item.getQuantity() == 3.5);
    REQUIRE(item.getUnit() == "grams");
    REQUIRE_THROWS_AS(item.changeQuantity(0.0),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(RecipeItem("", 1.0, "kg"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Recipe manages ingredients and calculates cost") {
    Ingredient flour("Flour", "kg", 10.0, 2.0);
    Ingredient sugar("Sugar", "kg", 5.0, 3.0);
    Recipe recipe("Cake");
    recipe.addItem(RecipeItem(flour.getId(), 2.0, "kg"));
    recipe.addItem(RecipeItem(sugar.getId(), 1.0, "kg"));

    REQUIRE(recipe.getItems().size() == 2);
    REQUIRE(recipe.containsIngredient(flour.getId()));
    REQUIRE(recipe.calculateCost({flour, sugar}) == 7.0);

    recipe.updateItem(flour.getId(), 3.0);
    REQUIRE(recipe.calculateCost({flour, sugar}) == 9.0);

    REQUIRE_THROWS_AS(
        recipe.addItem(RecipeItem(flour.getId(), 1.0, "kg")),
        InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(recipe.calculateCost({flour}),
                      InvalidRestaurantDataException);

    sugar.addAllergen("ALG-000001");
    REQUIRE(recipe.hasAllergen("ALG-000001", {flour, sugar}));
    REQUIRE_FALSE(recipe.hasAllergen("ALG-000002", {flour, sugar}));

    recipe.removeItem(sugar.getId());
    REQUIRE_FALSE(recipe.containsIngredient(sugar.getId()));
    REQUIRE_THROWS_AS(recipe.removeItem("missing"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Dish variants calculate additional prices") {
    DishVariant large("Large", 2.5);
    REQUIRE_FALSE(large.getId().empty());
    REQUIRE(large.getAdditionalPrice() == 2.5);
    large.rename("Extra large");
    large.updateAdditionalPrice(3.0);
    REQUIRE(large.getName() == "Extra large");
    REQUIRE(large.getAdditionalPrice() == 3.0);
    REQUIRE_THROWS_AS(DishVariant("Small", -1.0),
                      InvalidRestaurantDataException);
}

TEST_CASE("Menu dishes manage prices, variants, and allergens") {
    Recipe recipe("Plain recipe");
    MenuDish dish("Soup", "Vegetable soup", "CAT-000001", 8.0, recipe);
    REQUIRE(dish.isAvailable());
    dish.rename("Tomato soup");
    dish.updateDescription("Fresh tomato soup");
    dish.updatePrice(9.0);
    REQUIRE(dish.getName() == "Tomato soup");
    REQUIRE(dish.getPrice() == 9.0);

    DishVariant large("Large", 2.0);
    dish.addVariant(large);
    REQUIRE(dish.getPriceWithVariant(large.getId()) == 11.0);
    REQUIRE_THROWS_AS(dish.getPriceWithVariant("missing"),
                      InvalidMenuDishException);
    REQUIRE_THROWS_AS(dish.addVariant(large), InvalidMenuDishException);

    dish.addAllergen("ALG-000001");
    dish.addAllergen("ALG-000001");
    REQUIRE(dish.getAllergenIds().size() == 1);
    REQUIRE(dish.containsAllergen("ALG-000001"));
    dish.removeAllergen("ALG-000001");
    REQUIRE_FALSE(dish.containsAllergen("ALG-000001"));

    dish.removeVariant(large.getId());
    REQUIRE(dish.getVariants().empty());
    REQUIRE_THROWS_AS(dish.removeVariant("missing"),
                      InvalidMenuDishException);
    dish.setAvailable(false);
    REQUIRE_FALSE(dish.isAvailable());
    REQUIRE_THROWS_AS(
        MenuDish("", "Description", "CAT-1", 5.0, recipe),
        InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(
        MenuDish("Dish", "Description", "CAT-1", 0.0, recipe),
        InvalidRestaurantDataException);
}

TEST_CASE("Menu categories support activation and updates") {
    MenuCategory category("Desserts", "Sweet dishes");
    REQUIRE(category.isActive());
    category.rename("Breakfast");
    category.updateDescription("Morning dishes");
    category.setActive(false);
    REQUIRE(category.getName() == "Breakfast");
    REQUIRE(category.getDescription() == "Morning dishes");
    REQUIRE_FALSE(category.isActive());
    REQUIRE_THROWS_AS(MenuCategory(""), InvalidRestaurantDataException);
}

TEST_CASE("Menu manages categories and dishes") {
    Menu menu("Dinner");
    MenuCategory mainCourses("Main courses");
    MenuCategory desserts("Desserts");
    menu.addCategory(mainCourses);
    menu.addCategory(desserts);

    Recipe recipe("Basic recipe");
    MenuDish steak("Steak", "Grilled steak", mainCourses.getId(), 20.0, recipe);
    MenuDish cake("Cake", "Chocolate cake", desserts.getId(), 7.0, recipe);
    menu.addDish(steak);
    menu.addDish(cake);

    REQUIRE(menu.getDishCount() == 2);
    REQUIRE(menu.getCategoryCount() == 2);
    REQUIRE(menu.containsDish(steak.getId()));
    REQUIRE(menu.findDish(steak.getId()).getName() == "Steak");
    REQUIRE(menu.getAvailableDishes().size() == 2);
    REQUIRE(menu.getDishesByCategory(mainCourses.getId()).size() == 1);

    menu.updateDishAvailability(steak.getId(), false);
    REQUIRE(menu.getAvailableDishes().size() == 1);
    REQUIRE_THROWS_AS(menu.findDish("missing"), MenuDishNotFoundException);

    REQUIRE_THROWS_AS(menu.removeCategory(mainCourses.getId()),
                      InvalidRestaurantDataException);
    menu.removeDish(steak.getId());
    menu.removeCategory(mainCourses.getId());
    REQUIRE(menu.getDishCount() == 1);
    REQUIRE(menu.getCategoryCount() == 1);

    REQUIRE_THROWS_AS(menu.removeDish("missing"), MenuDishNotFoundException);
    REQUIRE_THROWS_AS(menu.removeCategory("missing"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Menu rejects dishes with unknown or inactive categories") {
    Menu menu("Lunch");
    Recipe recipe("Simple recipe");
    MenuDish orphan("Orphan dish", "", "missing-category", 5.0, recipe);
    REQUIRE_THROWS_AS(menu.addDish(orphan), InvalidRestaurantDataException);

    MenuCategory category("Specials");
    category.setActive(false);
    menu.addCategory(category);
    MenuDish inactiveDish("Special", "", category.getId(), 10.0, recipe);
    REQUIRE_THROWS_AS(menu.addDish(inactiveDish), InvalidMenuDishException);

    category.setActive(true);
    Menu activeMenu("Active");
    activeMenu.addCategory(category);
    activeMenu.addDish(inactiveDish);
    activeMenu.setActive(false);
    REQUIRE(activeMenu.getAvailableDishes().empty());
    REQUIRE_THROWS_AS(activeMenu.addDish(inactiveDish), InvalidMenuDishException);
}
