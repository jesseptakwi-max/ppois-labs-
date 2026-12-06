#pragma once

#include <string>
#include <vector>

#include "entities/MenuEntities.h"

enum class LoyaltyTransactionType {
    Earned,
    Redeemed,
    Adjusted
};

enum class DiscountType {
    Percentage,
    FixedAmount
};

enum class OrderStatus {
    Pending,
    Confirmed,
    Preparing,
    Ready,
    Completed,
    Cancelled
};

class Customer {
public:
    Customer(const std::string& name, const std::string& phone,
             const std::string& email);
    void updateName(const std::string& name);
    void updateContact(const std::string& phone, const std::string& email);
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    const std::string& getEmail() const;

private:
    std::string id;
    std::string name;
    std::string phone;
    std::string email;
};

class LoyaltyTransaction {
public:
    LoyaltyTransaction(LoyaltyTransactionType type, int points,
                       const std::string& description);
    const std::string& getId() const;
    LoyaltyTransactionType getType() const;
    int getPoints() const;
    const std::string& getDescription() const;

private:
    std::string id;
    LoyaltyTransactionType type;
    int points;
    std::string description;
};

class LoyaltyAccount {
public:
    explicit LoyaltyAccount(const std::string& customerId);
    void earnPoints(int points, const std::string& description);
    void redeemPoints(int points, const std::string& description);
    void adjustPoints(int points, const std::string& description);
    bool canRedeem(int points) const;
    int getBalance() const;
    const std::string& getId() const;
    const std::string& getCustomerId() const;
    const std::vector<LoyaltyTransaction>& getTransactions() const;

private:
    std::string id;
    std::string customerId;
    int balance;
    std::vector<LoyaltyTransaction> transactions;
};

class Discount {
public:
    Discount(const std::string& code, DiscountType type, double value);
    void updateValue(double value);
    void setActive(bool active);
    double calculate(double subtotal) const;
    const std::string& getId() const;
    const std::string& getCode() const;
    DiscountType getType() const;
    double getValue() const;
    bool isActive() const;

private:
    std::string id;
    std::string code;
    DiscountType type;
    double value;
    bool active;
};

class OrderItem {
public:
    OrderItem(const MenuDish& dish, int quantity);
    void updateQuantity(int quantity);
    double calculateSubtotal() const;
    const std::string& getDishId() const;
    const std::string& getDishName() const;
    int getQuantity() const;
    double getUnitPrice() const;

private:
    std::string dishId;
    std::string dishName;
    int quantity;
    double unitPrice;
};

class Order {
public:
    Order(const std::string& customerId, const std::string& branchId);
    void addItem(const MenuDish& dish, int quantity);
    void removeItem(const std::string& dishId);
    void updateItemQuantity(const std::string& dishId, int quantity);
    void applyDiscount(const Discount& discount);
    void removeDiscount();
    void confirm();
    void startPreparation();
    void markReady();
    void complete();
    void cancel();
    double calculateSubtotal() const;
    double calculateDiscount() const;
    double calculateTotal() const;
    bool containsDish(const std::string& dishId) const;
    const std::string& getId() const;
    const std::string& getCustomerId() const;
    const std::string& getBranchId() const;
    OrderStatus getStatus() const;
    const std::string& getDiscountCode() const;
    const std::vector<OrderItem>& getItems() const;

private:
    void requireEditable() const;
    std::string id;
    std::string customerId;
    std::string branchId;
    OrderStatus status;
    std::vector<OrderItem> items;
    bool hasDiscount;
    std::string discountCode;
    Discount discount;
};
