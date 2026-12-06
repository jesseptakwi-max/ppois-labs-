#pragma once

#include <string>
#include <vector>

#include "entities/CustomerOrderEntities.h"
#include "entities/MenuEntities.h"

enum class PreparationTaskStatus {
    Pending,
    InProgress,
    Completed,
    Cancelled
};

enum class StockMovementType {
    Received,
    Used,
    Wasted
};

enum class PurchaseOrderStatus {
    Draft,
    Submitted,
    PartiallyReceived,
    Received,
    Cancelled
};

class KitchenStation {
public:
    KitchenStation(const std::string& name, const std::string& branchId,
                   int capacity);
    void rename(const std::string& name);
    void updateCapacity(int capacity);
    void setActive(bool active);
    bool canAcceptTasks(int currentTasks) const;
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getBranchId() const;
    int getCapacity() const;
    bool isActive() const;

private:
    std::string id;
    std::string name;
    std::string branchId;
    int capacity;
    bool active;
};

class PreparationTask {
public:
    PreparationTask(const std::string& dishId, const std::string& dishName,
                    int quantity);
    void assignStation(const KitchenStation& station);
    void start();
    void complete();
    void cancel();
    const std::string& getId() const;
    const std::string& getDishId() const;
    const std::string& getDishName() const;
    const std::string& getStationId() const;
    int getQuantity() const;
    PreparationTaskStatus getStatus() const;

private:
    std::string id;
    std::string dishId;
    std::string dishName;
    std::string stationId;
    int quantity;
    PreparationTaskStatus status;
};

class PreparationTicket {
public:
    explicit PreparationTicket(const std::string& orderId);
    void addOrderItem(const OrderItem& item);
    void assignTask(const std::string& taskId,
                    const KitchenStation& station);
    void startTask(const std::string& taskId);
    void completeTask(const std::string& taskId);
    void cancelTask(const std::string& taskId);
    bool areAllTasksCompleted() const;
    const PreparationTask& findTask(const std::string& taskId) const;
    const std::string& getId() const;
    const std::string& getOrderId() const;
    const std::vector<PreparationTask>& getTasks() const;

private:
    std::string id;
    std::string orderId;
    std::vector<PreparationTask> tasks;
    PreparationTask& findMutableTask(const std::string& taskId);
};

class StockMovement {
public:
    StockMovement(const std::string& ingredientId, StockMovementType type,
                  double quantity, const std::string& note);
    void apply(Ingredient& ingredient) const;
    const std::string& getId() const;
    const std::string& getIngredientId() const;
    StockMovementType getType() const;
    double getQuantity() const;
    const std::string& getNote() const;

private:
    std::string id;
    std::string ingredientId;
    StockMovementType type;
    double quantity;
    std::string note;
};

class SupplierProduct {
public:
    SupplierProduct(const std::string& ingredientId,
                    const std::string& productName,
                    const std::string& unit, double unitPrice,
                    double minimumOrderQuantity);
    void updatePrice(double unitPrice);
    void updateMinimumOrderQuantity(double quantity);
    double calculateCost(double quantity) const;
    const std::string& getId() const;
    const std::string& getIngredientId() const;
    const std::string& getProductName() const;
    const std::string& getUnit() const;
    double getUnitPrice() const;
    double getMinimumOrderQuantity() const;

private:
    std::string id;
    std::string ingredientId;
    std::string productName;
    std::string unit;
    double unitPrice;
    double minimumOrderQuantity;
};

class Supplier {
public:
    Supplier(const std::string& name, const std::string& phone,
             const std::string& email);
    void rename(const std::string& name);
    void updateContact(const std::string& phone, const std::string& email);
    void addProduct(const SupplierProduct& product);
    void removeProduct(const std::string& productId);
    const SupplierProduct& findProduct(const std::string& productId) const;
    bool suppliesIngredient(const std::string& ingredientId) const;
    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    const std::string& getEmail() const;
    const std::vector<SupplierProduct>& getProducts() const;

private:
    std::string id;
    std::string name;
    std::string phone;
    std::string email;
    std::vector<SupplierProduct> products;
};

class PurchaseOrderItem {
public:
    PurchaseOrderItem(const SupplierProduct& product, double quantity);
    void receive(double quantity);
    double getOutstandingQuantity() const;
    double calculateSubtotal() const;
    const std::string& getIngredientId() const;
    const std::string& getProductName() const;
    const std::string& getUnit() const;
    double getOrderedQuantity() const;
    double getReceivedQuantity() const;
    double getUnitPrice() const;

private:
    std::string ingredientId;
    std::string productName;
    std::string unit;
    double orderedQuantity;
    double receivedQuantity;
    double unitPrice;
};

class PurchaseOrder {
public:
    PurchaseOrder(const std::string& supplierId,
                  const std::string& branchId);
    void addItem(const SupplierProduct& product, double quantity);
    void removeItem(const std::string& ingredientId);
    void submit();
    void receiveItem(const std::string& ingredientId, double quantity);
    void cancel();
    double calculateTotal() const;
    double calculateOutstandingValue() const;
    bool isFullyReceived() const;
    const std::string& getId() const;
    const std::string& getSupplierId() const;
    const std::string& getBranchId() const;
    PurchaseOrderStatus getStatus() const;
    const std::vector<PurchaseOrderItem>& getItems() const;

private:
    std::string id;
    std::string supplierId;
    std::string branchId;
    PurchaseOrderStatus status;
    std::vector<PurchaseOrderItem> items;
    PurchaseOrderItem& findMutableItem(const std::string& ingredientId);
};

class GoodsReceipt {
public:
    explicit GoodsReceipt(const std::string& purchaseOrderId);
    void addReceivedItem(const std::string& ingredientId, double quantity);
    double getTotalReceivedQuantity() const;
    const std::string& getId() const;
    const std::string& getPurchaseOrderId() const;
    const std::vector<std::pair<std::string, double>>& getItems() const;

private:
    std::string id;
    std::string purchaseOrderId;
    std::vector<std::pair<std::string, double>> items;
};
