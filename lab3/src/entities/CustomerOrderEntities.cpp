#include "entities/CustomerOrderEntities.h"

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

void requirePositivePoints(int points) {
    if (points <= 0) {
        throw InvalidRestaurantDataException("Points must be positive.");
    }
}

void requireValidDiscountValue(double value) {
    if (!std::isfinite(value) || value <= 0.0) {
        throw InvalidRestaurantDataException("Discount value must be positive.");
    }
}

Discount emptyDiscount() {
    return Discount("NONE", DiscountType::FixedAmount, 0.01);
}
}

Customer::Customer(const std::string& nameValue,
                   const std::string& phoneValue,
                   const std::string& emailValue)
    : id(IDGenerator::generate("CUS")), name(nameValue),
      phone(phoneValue), email(emailValue) {
    requireText(name, "Customer name");
    if (!ValidationService::isValidPhone(phone) ||
        !ValidationService::isValidEmail(email)) {
        throw InvalidRestaurantDataException(
            "Customer phone number or email is invalid.");
    }
}

void Customer::updateName(const std::string& value) {
    requireText(value, "Customer name");
    name = value;
}

void Customer::updateContact(const std::string& phoneValue,
                             const std::string& emailValue) {
    if (!ValidationService::isValidPhone(phoneValue) ||
        !ValidationService::isValidEmail(emailValue)) {
        throw InvalidRestaurantDataException(
            "Customer phone number or email is invalid.");
    }
    phone = phoneValue;
    email = emailValue;
}

const std::string& Customer::getId() const { return id; }
const std::string& Customer::getName() const { return name; }
const std::string& Customer::getPhone() const { return phone; }
const std::string& Customer::getEmail() const { return email; }

LoyaltyTransaction::LoyaltyTransaction(
    LoyaltyTransactionType typeValue, int pointsValue,
    const std::string& descriptionValue)
    : id(IDGenerator::generate("LTX")), type(typeValue),
      points(pointsValue), description(descriptionValue) {
    requirePositivePoints(points);
    requireText(description, "Loyalty transaction description");
}

const std::string& LoyaltyTransaction::getId() const { return id; }
LoyaltyTransactionType LoyaltyTransaction::getType() const { return type; }
int LoyaltyTransaction::getPoints() const { return points; }
const std::string& LoyaltyTransaction::getDescription() const {
    return description;
}

LoyaltyAccount::LoyaltyAccount(const std::string& customerIdValue)
    : id(IDGenerator::generate("LOY")), customerId(customerIdValue),
      balance(0) {
    requireText(customerId, "Customer ID");
}

void LoyaltyAccount::earnPoints(int points, const std::string& description) {
    requirePositivePoints(points);
    transactions.emplace_back(
        LoyaltyTransactionType::Earned, points, description);
    balance += points;
}

void LoyaltyAccount::redeemPoints(int points, const std::string& description) {
    requirePositivePoints(points);
    if (!canRedeem(points)) {
        throw InvalidRestaurantDataException(
            "Insufficient loyalty points for redemption.");
    }
    transactions.emplace_back(
        LoyaltyTransactionType::Redeemed, points, description);
    balance -= points;
}

void LoyaltyAccount::adjustPoints(int points, const std::string& description) {
    if (points == 0) {
        throw InvalidRestaurantDataException(
            "Loyalty adjustment cannot be zero.");
    }
    if (points < 0 && balance < -points) {
        throw InvalidRestaurantDataException(
            "Loyalty adjustment would create a negative balance.");
    }
    transactions.emplace_back(
        LoyaltyTransactionType::Adjusted, std::abs(points), description);
    balance += points;
}

bool LoyaltyAccount::canRedeem(int points) const {
    return points > 0 && balance >= points;
}

int LoyaltyAccount::getBalance() const { return balance; }
const std::string& LoyaltyAccount::getId() const { return id; }
const std::string& LoyaltyAccount::getCustomerId() const {
    return customerId;
}
const std::vector<LoyaltyTransaction>& LoyaltyAccount::getTransactions() const {
    return transactions;
}

Discount::Discount(const std::string& codeValue, DiscountType typeValue,
                   double valueValue)
    : id(IDGenerator::generate("DSC")), code(codeValue), type(typeValue),
      value(valueValue), active(true) {
    requireText(code, "Discount code");
    requireValidDiscountValue(value);
    if (type == DiscountType::Percentage && value > 100.0) {
        throw InvalidRestaurantDataException(
            "Percentage discount cannot exceed 100.");
    }
}

void Discount::updateValue(double valueValue) {
    requireValidDiscountValue(valueValue);
    if (type == DiscountType::Percentage && valueValue > 100.0) {
        throw InvalidRestaurantDataException(
            "Percentage discount cannot exceed 100.");
    }
    value = valueValue;
}

void Discount::setActive(bool valueActive) { active = valueActive; }

double Discount::calculate(double subtotal) const {
    if (!std::isfinite(subtotal) || subtotal < 0.0) {
        throw InvalidRestaurantDataException("Subtotal cannot be negative.");
    }
    if (!active || subtotal == 0.0) {
        return 0.0;
    }
    const double amount = type == DiscountType::Percentage
        ? subtotal * value / 100.0 : value;
    return std::min(amount, subtotal);
}

const std::string& Discount::getId() const { return id; }
const std::string& Discount::getCode() const { return code; }
DiscountType Discount::getType() const { return type; }
double Discount::getValue() const { return value; }
bool Discount::isActive() const { return active; }

OrderItem::OrderItem(const MenuDish& dish, int quantityValue)
    : dishId(dish.getId()), dishName(dish.getName()),
      quantity(quantityValue), unitPrice(dish.getPrice()) {
    if (!dish.isAvailable()) {
        throw InvalidOrderStateException("Unavailable dishes cannot be ordered.");
    }
    if (quantity <= 0) {
        throw InvalidRestaurantDataException(
            "Order item quantity must be positive.");
    }
}

void OrderItem::updateQuantity(int value) {
    if (value <= 0) {
        throw InvalidRestaurantDataException(
            "Order item quantity must be positive.");
    }
    quantity = value;
}

double OrderItem::calculateSubtotal() const {
    return unitPrice * quantity;
}

const std::string& OrderItem::getDishId() const { return dishId; }
const std::string& OrderItem::getDishName() const { return dishName; }
int OrderItem::getQuantity() const { return quantity; }
double OrderItem::getUnitPrice() const { return unitPrice; }

Order::Order(const std::string& customerIdValue,
             const std::string& branchIdValue)
    : id(IDGenerator::generate("ORD")), customerId(customerIdValue),
      branchId(branchIdValue), status(OrderStatus::Pending),
      hasDiscount(false), discountCode(), discount(emptyDiscount()) {
    requireText(customerId, "Order customer ID");
    requireText(branchId, "Order branch ID");
}

void Order::requireEditable() const {
    if (status != OrderStatus::Pending) {
        throw InvalidOrderStateException(
            "Only pending orders can be modified.");
    }
}

void Order::addItem(const MenuDish& dish, int quantity) {
    requireEditable();
    if (containsDish(dish.getId())) {
        throw InvalidOrderStateException(
            "Dish already exists in this order; update its quantity instead.");
    }
    items.emplace_back(dish, quantity);
}

void Order::removeItem(const std::string& dishId) {
    requireEditable();
    auto it = std::find_if(items.begin(), items.end(),
        [&](const OrderItem& item) {
            return item.getDishId() == dishId;
        });
    if (it == items.end()) {
        throw MenuDishNotFoundException("Order item was not found.");
    }
    items.erase(it);
}

void Order::updateItemQuantity(const std::string& dishId, int quantity) {
    requireEditable();
    auto it = std::find_if(items.begin(), items.end(),
        [&](const OrderItem& item) {
            return item.getDishId() == dishId;
        });
    if (it == items.end()) {
        throw MenuDishNotFoundException("Order item was not found.");
    }
    it->updateQuantity(quantity);
}

void Order::applyDiscount(const Discount& discountValue) {
    requireEditable();
    if (items.empty()) {
        throw EmptyOrderException("A discount cannot be applied to an empty order.");
    }
    if (!discountValue.isActive()) {
        throw InvalidRestaurantDataException("Discount is inactive.");
    }
    discount = discountValue;
    discountCode = discountValue.getCode();
    hasDiscount = true;
}

void Order::removeDiscount() {
    requireEditable();
    hasDiscount = false;
    discountCode.clear();
    discount = emptyDiscount();
}

void Order::confirm() {
    if (status != OrderStatus::Pending) {
        throw InvalidOrderStateException("Only pending orders can be confirmed.");
    }
    if (items.empty()) {
        throw EmptyOrderException("An empty order cannot be confirmed.");
    }
    status = OrderStatus::Confirmed;
}

void Order::startPreparation() {
    if (status != OrderStatus::Confirmed) {
        throw InvalidOrderStateException(
            "Only confirmed orders can enter preparation.");
    }
    status = OrderStatus::Preparing;
}

void Order::markReady() {
    if (status != OrderStatus::Preparing) {
        throw InvalidOrderStateException(
            "Only orders being prepared can be marked ready.");
    }
    status = OrderStatus::Ready;
}

void Order::complete() {
    if (status != OrderStatus::Ready) {
        throw InvalidOrderStateException("Only ready orders can be completed.");
    }
    status = OrderStatus::Completed;
}

void Order::cancel() {
    if (status != OrderStatus::Pending && status != OrderStatus::Confirmed) {
        throw InvalidOrderStateException(
            "Only pending or confirmed orders can be cancelled.");
    }
    status = OrderStatus::Cancelled;
}

double Order::calculateSubtotal() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.calculateSubtotal();
    }
    return total;
}

double Order::calculateDiscount() const {
    return hasDiscount ? discount.calculate(calculateSubtotal()) : 0.0;
}

double Order::calculateTotal() const {
    return calculateSubtotal() - calculateDiscount();
}

bool Order::containsDish(const std::string& dishId) const {
    return std::any_of(items.begin(), items.end(),
        [&](const OrderItem& item) {
            return item.getDishId() == dishId;
        });
}

const std::string& Order::getId() const { return id; }
const std::string& Order::getCustomerId() const { return customerId; }
const std::string& Order::getBranchId() const { return branchId; }
OrderStatus Order::getStatus() const { return status; }
const std::string& Order::getDiscountCode() const { return discountCode; }
const std::vector<OrderItem>& Order::getItems() const { return items; }
