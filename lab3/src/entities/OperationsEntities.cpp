#include "entities/OperationsEntities.h"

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
        throw InvalidRestaurantDataException(
            field + " cannot be negative.");
    }
}
}

KitchenStation::KitchenStation(const std::string& nameValue,
                               const std::string& branchIdValue,
                               int capacityValue)
    : id(IDGenerator::generate("KST")), name(nameValue),
      branchId(branchIdValue), capacity(capacityValue), active(true) {
    requireText(name, "Kitchen station name");
    requireText(branchId, "Branch ID");
    if (capacity <= 0) {
        throw InvalidRestaurantDataException(
            "Kitchen station capacity must be positive.");
    }
}

void KitchenStation::rename(const std::string& value) {
    requireText(value, "Kitchen station name");
    name = value;
}

void KitchenStation::updateCapacity(int value) {
    if (value <= 0) {
        throw InvalidRestaurantDataException(
            "Kitchen station capacity must be positive.");
    }
    capacity = value;
}

void KitchenStation::setActive(bool value) { active = value; }

bool KitchenStation::canAcceptTasks(int currentTasks) const {
    return active && currentTasks >= 0 && currentTasks < capacity;
}

const std::string& KitchenStation::getId() const { return id; }
const std::string& KitchenStation::getName() const { return name; }
const std::string& KitchenStation::getBranchId() const { return branchId; }
int KitchenStation::getCapacity() const { return capacity; }
bool KitchenStation::isActive() const { return active; }

PreparationTask::PreparationTask(const std::string& dishIdValue,
                                 const std::string& dishNameValue,
                                 int quantityValue)
    : id(IDGenerator::generate("PTK")), dishId(dishIdValue),
      dishName(dishNameValue), quantity(quantityValue),
      status(PreparationTaskStatus::Pending) {
    requireText(dishId, "Dish ID");
    requireText(dishName, "Dish name");
    if (quantity <= 0) {
        throw InvalidRestaurantDataException(
            "Preparation quantity must be positive.");
    }
}

void PreparationTask::assignStation(const KitchenStation& station) {
    if (status != PreparationTaskStatus::Pending || !station.isActive()) {
        throw InvalidOrderStateException(
            "Task can only be assigned to an active station while pending.");
    }
    stationId = station.getId();
}

void PreparationTask::start() {
    if (status != PreparationTaskStatus::Pending || stationId.empty()) {
        throw InvalidOrderStateException(
            "Task must be assigned before preparation starts.");
    }
    status = PreparationTaskStatus::InProgress;
}

void PreparationTask::complete() {
    if (status != PreparationTaskStatus::InProgress) {
        throw InvalidOrderStateException(
            "Only an in-progress task can be completed.");
    }
    status = PreparationTaskStatus::Completed;
}

void PreparationTask::cancel() {
    if (status == PreparationTaskStatus::Completed ||
        status == PreparationTaskStatus::Cancelled) {
        throw InvalidOrderStateException("Task cannot be cancelled.");
    }
    status = PreparationTaskStatus::Cancelled;
}

const std::string& PreparationTask::getId() const { return id; }
const std::string& PreparationTask::getDishId() const { return dishId; }
const std::string& PreparationTask::getDishName() const { return dishName; }
const std::string& PreparationTask::getStationId() const { return stationId; }
int PreparationTask::getQuantity() const { return quantity; }
PreparationTaskStatus PreparationTask::getStatus() const { return status; }

PreparationTicket::PreparationTicket(const std::string& orderIdValue)
    : id(IDGenerator::generate("PCT")), orderId(orderIdValue) {
    requireText(orderId, "Order ID");
}

void PreparationTicket::addOrderItem(const OrderItem& item) {
    if (std::any_of(tasks.begin(), tasks.end(), [&](const PreparationTask& task) {
            return task.getDishId() == item.getDishId();
        })) {
        throw InvalidRestaurantDataException(
            "Dish already exists on this preparation ticket.");
    }
    tasks.emplace_back(item.getDishId(), item.getDishName(),
                       item.getQuantity());
}

PreparationTask& PreparationTicket::findMutableTask(
    const std::string& taskId) {
    const auto found = std::find_if(
        tasks.begin(), tasks.end(), [&](const PreparationTask& task) {
            return task.getId() == taskId;
        });
    if (found == tasks.end()) {
        throw MenuDishNotFoundException("Preparation task was not found.");
    }
    return *found;
}

const PreparationTask& PreparationTicket::findTask(
    const std::string& taskId) const {
    const auto found = std::find_if(
        tasks.begin(), tasks.end(), [&](const PreparationTask& task) {
            return task.getId() == taskId;
        });
    if (found == tasks.end()) {
        throw MenuDishNotFoundException("Preparation task was not found.");
    }
    return *found;
}

void PreparationTicket::assignTask(const std::string& taskId,
                                   const KitchenStation& station) {
    findMutableTask(taskId).assignStation(station);
}

void PreparationTicket::startTask(const std::string& taskId) {
    findMutableTask(taskId).start();
}

void PreparationTicket::completeTask(const std::string& taskId) {
    findMutableTask(taskId).complete();
}

void PreparationTicket::cancelTask(const std::string& taskId) {
    findMutableTask(taskId).cancel();
}

bool PreparationTicket::areAllTasksCompleted() const {
    return !tasks.empty() &&
        std::all_of(tasks.begin(), tasks.end(),
                    [](const PreparationTask& task) {
            return task.getStatus() == PreparationTaskStatus::Completed;
        });
}

const std::string& PreparationTicket::getId() const { return id; }
const std::string& PreparationTicket::getOrderId() const { return orderId; }
const std::vector<PreparationTask>& PreparationTicket::getTasks() const {
    return tasks;
}

StockMovement::StockMovement(const std::string& ingredientIdValue,
                             StockMovementType typeValue,
                             double quantityValue,
                             const std::string& noteValue)
    : id(IDGenerator::generate("STM")), ingredientId(ingredientIdValue),
      type(typeValue), quantity(quantityValue), note(noteValue) {
    requireText(ingredientId, "Ingredient ID");
    requirePositive(quantity, "Stock movement quantity");
    requireText(note, "Stock movement note");
}

void StockMovement::apply(Ingredient& ingredient) const {
    if (ingredient.getId() != ingredientId) {
        throw InvalidRestaurantDataException(
            "Stock movement references a different ingredient.");
    }
    if (type == StockMovementType::Received) {
        ingredient.restock(quantity);
    } else {
        ingredient.consume(quantity);
    }
}

const std::string& StockMovement::getId() const { return id; }
const std::string& StockMovement::getIngredientId() const {
    return ingredientId;
}
StockMovementType StockMovement::getType() const { return type; }
double StockMovement::getQuantity() const { return quantity; }
const std::string& StockMovement::getNote() const { return note; }

SupplierProduct::SupplierProduct(const std::string& ingredientIdValue,
                                 const std::string& productNameValue,
                                 const std::string& unitValue,
                                 double unitPriceValue,
                                 double minimumOrderQuantityValue)
    : id(IDGenerator::generate("SPP")), ingredientId(ingredientIdValue),
      productName(productNameValue), unit(unitValue),
      unitPrice(unitPriceValue),
      minimumOrderQuantity(minimumOrderQuantityValue) {
    requireText(ingredientId, "Ingredient ID");
    requireText(productName, "Supplier product name");
    requireText(unit, "Product unit");
    requireNonNegative(unitPrice, "Product unit price");
    requirePositive(minimumOrderQuantity, "Minimum order quantity");
}

void SupplierProduct::updatePrice(double value) {
    requireNonNegative(value, "Product unit price");
    unitPrice = value;
}

void SupplierProduct::updateMinimumOrderQuantity(double value) {
    requirePositive(value, "Minimum order quantity");
    minimumOrderQuantity = value;
}

double SupplierProduct::calculateCost(double quantity) const {
    requireNonNegative(quantity, "Product quantity");
    return quantity * unitPrice;
}

const std::string& SupplierProduct::getId() const { return id; }
const std::string& SupplierProduct::getIngredientId() const {
    return ingredientId;
}
const std::string& SupplierProduct::getProductName() const {
    return productName;
}
const std::string& SupplierProduct::getUnit() const { return unit; }
double SupplierProduct::getUnitPrice() const { return unitPrice; }
double SupplierProduct::getMinimumOrderQuantity() const {
    return minimumOrderQuantity;
}

Supplier::Supplier(const std::string& nameValue,
                   const std::string& phoneValue,
                   const std::string& emailValue)
    : id(IDGenerator::generate("SUP")), name(nameValue),
      phone(phoneValue), email(emailValue) {
    requireText(name, "Supplier name");
    if (!ValidationService::isValidPhone(phone) ||
        !ValidationService::isValidEmail(email)) {
        throw InvalidRestaurantDataException(
            "Supplier phone number or email is invalid.");
    }
}

void Supplier::rename(const std::string& value) {
    requireText(value, "Supplier name");
    name = value;
}

void Supplier::updateContact(const std::string& phoneValue,
                             const std::string& emailValue) {
    if (!ValidationService::isValidPhone(phoneValue) ||
        !ValidationService::isValidEmail(emailValue)) {
        throw InvalidRestaurantDataException(
            "Supplier phone number or email is invalid.");
    }
    phone = phoneValue;
    email = emailValue;
}

void Supplier::addProduct(const SupplierProduct& product) {
    if (std::any_of(products.begin(), products.end(),
                    [&](const SupplierProduct& existing) {
            return existing.getIngredientId() == product.getIngredientId();
        })) {
        throw InvalidRestaurantDataException(
            "Supplier already has this ingredient in its catalogue.");
    }
    products.push_back(product);
}

void Supplier::removeProduct(const std::string& productId) {
    const auto found = std::find_if(
        products.begin(), products.end(),
        [&](const SupplierProduct& product) {
            return product.getId() == productId;
        });
    if (found == products.end()) {
        throw SupplierNotFoundException("Supplier product was not found.");
    }
    products.erase(found);
}

const SupplierProduct& Supplier::findProduct(
    const std::string& productId) const {
    const auto found = std::find_if(
        products.begin(), products.end(),
        [&](const SupplierProduct& product) {
            return product.getId() == productId;
        });
    if (found == products.end()) {
        throw SupplierNotFoundException("Supplier product was not found.");
    }
    return *found;
}

bool Supplier::suppliesIngredient(const std::string& ingredientId) const {
    return std::any_of(products.begin(), products.end(),
                       [&](const SupplierProduct& product) {
        return product.getIngredientId() == ingredientId;
    });
}

const std::string& Supplier::getId() const { return id; }
const std::string& Supplier::getName() const { return name; }
const std::string& Supplier::getPhone() const { return phone; }
const std::string& Supplier::getEmail() const { return email; }
const std::vector<SupplierProduct>& Supplier::getProducts() const {
    return products;
}

PurchaseOrderItem::PurchaseOrderItem(const SupplierProduct& product,
                                     double quantity)
    : ingredientId(product.getIngredientId()),
      productName(product.getProductName()), unit(product.getUnit()),
      orderedQuantity(quantity), receivedQuantity(0.0),
      unitPrice(product.getUnitPrice()) {
    requirePositive(quantity, "Purchase order quantity");
    if (quantity < product.getMinimumOrderQuantity()) {
        throw InvalidRestaurantDataException(
            "Quantity is below the supplier minimum order quantity.");
    }
}

void PurchaseOrderItem::receive(double quantity) {
    requirePositive(quantity, "Received quantity");
    if (quantity > getOutstandingQuantity()) {
        throw InvalidRestaurantDataException(
            "Received quantity exceeds the outstanding order quantity.");
    }
    receivedQuantity += quantity;
}

double PurchaseOrderItem::getOutstandingQuantity() const {
    return orderedQuantity - receivedQuantity;
}

double PurchaseOrderItem::calculateSubtotal() const {
    return orderedQuantity * unitPrice;
}

const std::string& PurchaseOrderItem::getIngredientId() const {
    return ingredientId;
}
const std::string& PurchaseOrderItem::getProductName() const {
    return productName;
}
const std::string& PurchaseOrderItem::getUnit() const { return unit; }
double PurchaseOrderItem::getOrderedQuantity() const {
    return orderedQuantity;
}
double PurchaseOrderItem::getReceivedQuantity() const {
    return receivedQuantity;
}
double PurchaseOrderItem::getUnitPrice() const { return unitPrice; }

PurchaseOrder::PurchaseOrder(const std::string& supplierIdValue,
                             const std::string& branchIdValue)
    : id(IDGenerator::generate("PUR")), supplierId(supplierIdValue),
      branchId(branchIdValue), status(PurchaseOrderStatus::Draft) {
    requireText(supplierId, "Supplier ID");
    requireText(branchId, "Branch ID");
}

void PurchaseOrder::addItem(const SupplierProduct& product,
                            double quantity) {
    if (status != PurchaseOrderStatus::Draft) {
        throw InvalidOrderStateException(
            "Items can only be added to a draft purchase order.");
    }
    if (std::any_of(items.begin(), items.end(),
                    [&](const PurchaseOrderItem& item) {
            return item.getIngredientId() == product.getIngredientId();
        })) {
        throw InvalidRestaurantDataException(
            "Purchase order already contains this ingredient.");
    }
    items.emplace_back(product, quantity);
}

void PurchaseOrder::removeItem(const std::string& ingredientId) {
    if (status != PurchaseOrderStatus::Draft) {
        throw InvalidOrderStateException(
            "Items can only be removed from a draft purchase order.");
    }
    const auto found = std::find_if(
        items.begin(), items.end(),
        [&](const PurchaseOrderItem& item) {
            return item.getIngredientId() == ingredientId;
        });
    if (found == items.end()) {
        throw SupplierNotFoundException(
            "Purchase order ingredient was not found.");
    }
    items.erase(found);
}

void PurchaseOrder::submit() {
    if (status != PurchaseOrderStatus::Draft || items.empty()) {
        throw InvalidOrderStateException(
            "A non-empty draft purchase order is required for submission.");
    }
    status = PurchaseOrderStatus::Submitted;
}

PurchaseOrderItem& PurchaseOrder::findMutableItem(
    const std::string& ingredientId) {
    const auto found = std::find_if(
        items.begin(), items.end(),
        [&](const PurchaseOrderItem& item) {
            return item.getIngredientId() == ingredientId;
        });
    if (found == items.end()) {
        throw SupplierNotFoundException(
            "Purchase order ingredient was not found.");
    }
    return *found;
}

void PurchaseOrder::receiveItem(const std::string& ingredientId,
                                double quantity) {
    if (status != PurchaseOrderStatus::Submitted &&
        status != PurchaseOrderStatus::PartiallyReceived) {
        throw InvalidOrderStateException(
            "Only submitted purchase orders can receive goods.");
    }
    findMutableItem(ingredientId).receive(quantity);
    status = isFullyReceived() ? PurchaseOrderStatus::Received
                               : PurchaseOrderStatus::PartiallyReceived;
}

void PurchaseOrder::cancel() {
    if (status == PurchaseOrderStatus::Received ||
        status == PurchaseOrderStatus::Cancelled ||
        status == PurchaseOrderStatus::PartiallyReceived) {
        throw InvalidOrderStateException(
            "This purchase order can no longer be cancelled.");
    }
    status = PurchaseOrderStatus::Cancelled;
}

double PurchaseOrder::calculateTotal() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.calculateSubtotal();
    }
    return total;
}

double PurchaseOrder::calculateOutstandingValue() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.getOutstandingQuantity() * item.getUnitPrice();
    }
    return total;
}

bool PurchaseOrder::isFullyReceived() const {
    return !items.empty() &&
        std::all_of(items.begin(), items.end(),
                    [](const PurchaseOrderItem& item) {
            return item.getOutstandingQuantity() == 0.0;
        });
}

const std::string& PurchaseOrder::getId() const { return id; }
const std::string& PurchaseOrder::getSupplierId() const {
    return supplierId;
}
const std::string& PurchaseOrder::getBranchId() const { return branchId; }
PurchaseOrderStatus PurchaseOrder::getStatus() const { return status; }
const std::vector<PurchaseOrderItem>& PurchaseOrder::getItems() const {
    return items;
}

GoodsReceipt::GoodsReceipt(const std::string& purchaseOrderIdValue)
    : id(IDGenerator::generate("GRC")),
      purchaseOrderId(purchaseOrderIdValue) {
    requireText(purchaseOrderId, "Purchase order ID");
}

void GoodsReceipt::addReceivedItem(const std::string& ingredientId,
                                   double quantity) {
    requireText(ingredientId, "Ingredient ID");
    requirePositive(quantity, "Goods receipt quantity");
    items.emplace_back(ingredientId, quantity);
}

double GoodsReceipt::getTotalReceivedQuantity() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.second;
    }
    return total;
}

const std::string& GoodsReceipt::getId() const { return id; }
const std::string& GoodsReceipt::getPurchaseOrderId() const {
    return purchaseOrderId;
}
const std::vector<std::pair<std::string, double>>&
GoodsReceipt::getItems() const {
    return items;
}
