#include <catch2/catch_test_macros.hpp>

#include "entities/CustomerOrderEntities.h"
#include "exceptions/RestaurantExceptions.h"

namespace {
MenuDish makeOrderDish(const std::string& name, double price) {
    Recipe recipe("Basic recipe");
    return MenuDish(name, "Test dish", "CAT-ORDER", price, recipe);
}
}

TEST_CASE("Customer stores and updates contact information") {
    Customer customer("Alex Smith", "+441234567890", "alex@example.com");
    REQUIRE_FALSE(customer.getId().empty());
    REQUIRE(customer.getName() == "Alex Smith");
    customer.updateName("Alex Taylor");
    customer.updateContact("+441234567891", "alex.taylor@example.com");
    REQUIRE(customer.getName() == "Alex Taylor");
    REQUIRE(customer.getPhone() == "+441234567891");
    REQUIRE(customer.getEmail() == "alex.taylor@example.com");
    REQUIRE_THROWS_AS(Customer("", "+441234567890", "a@example.com"),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(customer.updateContact("bad", "bad"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Loyalty account earns and redeems points") {
    LoyaltyAccount account("CUS-000001");
    REQUIRE(account.getBalance() == 0);
    account.earnPoints(100, "Welcome reward");
    REQUIRE(account.getBalance() == 100);
    REQUIRE(account.canRedeem(50));
    account.redeemPoints(40, "Reward redemption");
    REQUIRE(account.getBalance() == 60);
    REQUIRE(account.getTransactions().size() == 2);
    REQUIRE(account.getTransactions()[0].getType()
            == LoyaltyTransactionType::Earned);
    REQUIRE(account.getTransactions()[1].getType()
            == LoyaltyTransactionType::Redeemed);
    REQUIRE_THROWS_AS(account.redeemPoints(100, "Too many"),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(account.earnPoints(0, "Invalid"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Loyalty account supports controlled point adjustments") {
    LoyaltyAccount account("CUS-000002");
    account.earnPoints(50, "Purchase");
    account.adjustPoints(10, "Manual correction");
    REQUIRE(account.getBalance() == 60);
    account.adjustPoints(-20, "Correction");
    REQUIRE(account.getBalance() == 40);
    REQUIRE_THROWS_AS(account.adjustPoints(-100, "Invalid"),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(account.adjustPoints(0, "Invalid"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Discount calculates percentage and fixed reductions") {
    Discount percentage("SAVE10", DiscountType::Percentage, 10.0);
    REQUIRE(percentage.calculate(100.0) == 10.0);
    percentage.updateValue(25.0);
    REQUIRE(percentage.calculate(100.0) == 25.0);

    Discount fixed("TAKE15", DiscountType::FixedAmount, 15.0);
    REQUIRE(fixed.calculate(100.0) == 15.0);
    REQUIRE(fixed.calculate(10.0) == 10.0);
    fixed.setActive(false);
    REQUIRE(fixed.calculate(100.0) == 0.0);

    REQUIRE_THROWS_AS(
        Discount("BAD", DiscountType::Percentage, 101.0),
        InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(percentage.updateValue(-1.0),
                      InvalidRestaurantDataException);
}

TEST_CASE("Order items calculate quantity subtotals") {
    MenuDish dish = makeOrderDish("Pasta", 12.5);
    OrderItem item(dish, 2);
    REQUIRE(item.calculateSubtotal() == 25.0);
    item.updateQuantity(3);
    REQUIRE(item.calculateSubtotal() == 37.5);
    REQUIRE(item.getDishName() == "Pasta");
    REQUIRE_THROWS_AS(item.updateQuantity(0),
                      InvalidRestaurantDataException);

    dish.setAvailable(false);
    REQUIRE_THROWS_AS(OrderItem(dish, 1), InvalidOrderStateException);
}

TEST_CASE("Order calculates totals and manages items") {
    MenuDish pasta = makeOrderDish("Pasta", 12.0);
    MenuDish salad = makeOrderDish("Salad", 8.0);
    Order order("CUS-000001", "BR-000001");

    REQUIRE(order.getStatus() == OrderStatus::Pending);
    order.addItem(pasta, 2);
    order.addItem(salad, 1);
    REQUIRE(order.getItems().size() == 2);
    REQUIRE(order.containsDish(pasta.getId()));
    REQUIRE(order.calculateSubtotal() == 32.0);

    order.updateItemQuantity(pasta.getId(), 3);
    REQUIRE(order.calculateSubtotal() == 44.0);

    Discount discount("SAVE10", DiscountType::Percentage, 10.0);
    order.applyDiscount(discount);
    REQUIRE(order.getDiscountCode() == "SAVE10");
    REQUIRE(order.calculateDiscount() == 4.4);
    REQUIRE(order.calculateTotal() == 39.6);

    order.removeDiscount();
    REQUIRE(order.getDiscountCode().empty());
    REQUIRE(order.calculateTotal() == 44.0);

    order.removeItem(salad.getId());
    REQUIRE(order.getItems().size() == 1);
    REQUIRE_THROWS_AS(order.removeItem("missing"), MenuDishNotFoundException);
    REQUIRE_THROWS_AS(order.updateItemQuantity("missing", 1),
                      MenuDishNotFoundException);
    REQUIRE_THROWS_AS(order.addItem(pasta, 1), InvalidOrderStateException);
}

TEST_CASE("Order follows its complete preparation lifecycle") {
    MenuDish dish = makeOrderDish("Burger", 15.0);
    Order order("CUS-000010", "BR-000010");
    REQUIRE_THROWS_AS(order.confirm(), EmptyOrderException);
    order.addItem(dish, 1);
    order.confirm();
    REQUIRE(order.getStatus() == OrderStatus::Confirmed);
    order.startPreparation();
    REQUIRE(order.getStatus() == OrderStatus::Preparing);
    order.markReady();
    REQUIRE(order.getStatus() == OrderStatus::Ready);
    order.complete();
    REQUIRE(order.getStatus() == OrderStatus::Completed);

    REQUIRE_THROWS_AS(order.cancel(), InvalidOrderStateException);
    REQUIRE_THROWS_AS(order.complete(), InvalidOrderStateException);
    REQUIRE_THROWS_AS(order.addItem(dish, 1), InvalidOrderStateException);
}

TEST_CASE("Order cancellation is restricted to pending or confirmed states") {
    MenuDish dish = makeOrderDish("Pizza", 18.0);
    Order pending("CUS-1", "BR-1");
    pending.cancel();
    REQUIRE(pending.getStatus() == OrderStatus::Cancelled);

    Order confirmed("CUS-2", "BR-1");
    confirmed.addItem(dish, 1);
    confirmed.confirm();
    confirmed.cancel();
    REQUIRE(confirmed.getStatus() == OrderStatus::Cancelled);

    REQUIRE_THROWS_AS(confirmed.cancel(), InvalidOrderStateException);
}

TEST_CASE("Order validates identifiers and discount rules") {
    REQUIRE_THROWS_AS(Order("", "BR-1"), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(Order("CUS-1", ""), InvalidRestaurantDataException);

    MenuDish dish = makeOrderDish("Soup", 7.0);
    Order order("CUS-1", "BR-1");
    Discount inactive("INACTIVE", DiscountType::FixedAmount, 2.0);
    inactive.setActive(false);

    REQUIRE_THROWS_AS(order.applyDiscount(inactive), EmptyOrderException);
    order.addItem(dish, 1);
    REQUIRE_THROWS_AS(order.applyDiscount(inactive),
                      InvalidRestaurantDataException);

    Discount tooLarge("BIG", DiscountType::FixedAmount, 100.0);
    order.applyDiscount(tooLarge);
    REQUIRE(order.calculateTotal() == 0.0);
}
