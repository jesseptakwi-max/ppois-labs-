#include <catch2/catch_test_macros.hpp>

#include "entities/OperationsEntities.h"
#include "exceptions/RestaurantExceptions.h"

namespace {
MenuDish makeOperationsDish(const std::string& name, double price) {
    Recipe recipe("Operations recipe");
    return MenuDish(name, "Test dish", "CAT-OPS", price, recipe);
}

SupplierProduct makeSupplierProduct(const std::string& ingredientId,
                                     const std::string& name,
                                     double price = 2.5) {
    return SupplierProduct(ingredientId, name, "kg", price, 1.0);
}
}

TEST_CASE("Kitchen stations validate capacity and availability") {
    KitchenStation station("Grill", "BR-001", 3);
    REQUIRE(station.getCapacity() == 3);
    REQUIRE(station.canAcceptTasks(0));
    REQUIRE(station.canAcceptTasks(2));
    REQUIRE_FALSE(station.canAcceptTasks(3));
    station.setActive(false);
    REQUIRE_FALSE(station.canAcceptTasks(0));
    station.setActive(true);
    station.updateCapacity(5);
    station.rename("Main grill");
    REQUIRE(station.getName() == "Main grill");
    REQUIRE(station.getCapacity() == 5);
    REQUIRE_THROWS_AS(KitchenStation("", "BR-1", 2),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(station.updateCapacity(0),
                      InvalidRestaurantDataException);
}

TEST_CASE("Preparation tasks follow assignment and preparation lifecycle") {
    KitchenStation station("Oven", "BR-001", 2);
    PreparationTask task("DISH-1", "Roast chicken", 2);
    REQUIRE(task.getStatus() == PreparationTaskStatus::Pending);
    REQUIRE_THROWS_AS(task.start(), InvalidOrderStateException);
    task.assignStation(station);
    REQUIRE(task.getStationId() == station.getId());
    task.start();
    REQUIRE(task.getStatus() == PreparationTaskStatus::InProgress);
    task.complete();
    REQUIRE(task.getStatus() == PreparationTaskStatus::Completed);
    REQUIRE_THROWS_AS(task.cancel(), InvalidOrderStateException);
    REQUIRE_THROWS_AS(PreparationTask("D1", "Dish", 0),
                      InvalidRestaurantDataException);
}

TEST_CASE("Preparation tickets manage tasks created from order items") {
    MenuDish dish = makeOperationsDish("Burger", 12.0);
    OrderItem item(dish, 2);
    PreparationTicket ticket("ORD-001");
    ticket.addOrderItem(item);
    REQUIRE(ticket.getTasks().size() == 1);
    REQUIRE(ticket.getTasks()[0].getDishName() == "Burger");
    REQUIRE_FALSE(ticket.areAllTasksCompleted());

    KitchenStation station("Grill", "BR-001", 4);
    const std::string taskId = ticket.getTasks()[0].getId();
    ticket.assignTask(taskId, station);
    ticket.startTask(taskId);
    ticket.completeTask(taskId);
    REQUIRE(ticket.areAllTasksCompleted());
    REQUIRE_THROWS_AS(ticket.startTask("missing"),
                      MenuDishNotFoundException);
    REQUIRE_THROWS_AS(ticket.addOrderItem(item),
                      InvalidRestaurantDataException);
}

TEST_CASE("Stock movements update the referenced ingredient") {
    Ingredient flour("Flour", "kg", 10.0, 1.5);
    StockMovement received(flour.getId(), StockMovementType::Received,
                           5.0, "Supplier delivery");
    received.apply(flour);
    REQUIRE(flour.getStock() == 15.0);

    StockMovement used(flour.getId(), StockMovementType::Used,
                       3.0, "Kitchen usage");
    used.apply(flour);
    REQUIRE(flour.getStock() == 12.0);

    StockMovement wasted(flour.getId(), StockMovementType::Wasted,
                         2.0, "Damaged stock");
    wasted.apply(flour);
    REQUIRE(flour.getStock() == 10.0);

    Ingredient other("Sugar", "kg", 2.0, 2.0);
    REQUIRE_THROWS_AS(received.apply(other),
                      InvalidRestaurantDataException);
    StockMovement excessive(flour.getId(), StockMovementType::Used,
                            100.0, "Excessive usage");
    REQUIRE_THROWS_AS(excessive.apply(flour), InsufficientStockException);
    REQUIRE_THROWS_AS(
        StockMovement(flour.getId(), StockMovementType::Received,
                      -1.0, "Invalid"),
        InvalidRestaurantDataException);
}

TEST_CASE("Supplier products calculate costs and validate minimum orders") {
    SupplierProduct product("ING-1", "Tomatoes", "kg", 3.0, 2.0);
    REQUIRE(product.calculateCost(4.0) == 12.0);
    product.updatePrice(3.5);
    product.updateMinimumOrderQuantity(1.0);
    REQUIRE(product.getUnitPrice() == 3.5);
    REQUIRE(product.getMinimumOrderQuantity() == 1.0);
    REQUIRE_THROWS_AS(product.calculateCost(-1.0),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(
        SupplierProduct("ING-1", "Tomatoes", "kg", -1.0, 1.0),
        InvalidRestaurantDataException);
}

TEST_CASE("Suppliers manage their product catalogues") {
    Supplier supplier("Fresh Foods", "+441234567890",
                      "sales@freshfoods.example");
    SupplierProduct tomatoes = makeSupplierProduct("ING-TOM", "Tomatoes");
    SupplierProduct flour = makeSupplierProduct("ING-FLO", "Flour");
    supplier.addProduct(tomatoes);
    supplier.addProduct(flour);
    REQUIRE(supplier.getProducts().size() == 2);
    REQUIRE(supplier.suppliesIngredient("ING-TOM"));
    REQUIRE_FALSE(supplier.suppliesIngredient("ING-MISSING"));
    REQUIRE(supplier.findProduct(tomatoes.getId()).getProductName()
            == "Tomatoes");
    REQUIRE_THROWS_AS(supplier.addProduct(tomatoes),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(supplier.findProduct("missing"),
                      SupplierNotFoundException);
    supplier.removeProduct(flour.getId());
    REQUIRE(supplier.getProducts().size() == 1);
    supplier.rename("Fresh Foods Ltd");
    REQUIRE(supplier.getName() == "Fresh Foods Ltd");
    REQUIRE_THROWS_AS(supplier.updateContact("bad", "bad"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Supplier and purchase order edge cases are validated") {
    REQUIRE_THROWS_AS(
        Supplier("Invalid Supplier", "bad", "bad"),
        InvalidRestaurantDataException
    );

    Supplier supplier("Fresh Foods", "+441234567890",
                      "sales@freshfoods.example");
    SupplierProduct rice = makeSupplierProduct("ING-RICE", "Rice");

    supplier.updateContact("+441234567891", "orders@freshfoods.example");
    REQUIRE(supplier.getPhone() == "+441234567891");
    REQUIRE(supplier.getEmail() == "orders@freshfoods.example");

    REQUIRE_THROWS_AS(supplier.removeProduct("missing"),
                      SupplierNotFoundException);
    supplier.addProduct(rice);
    supplier.removeProduct(rice.getId());
    REQUIRE(supplier.getProducts().empty());

    REQUIRE_THROWS_AS(PurchaseOrder("", "BR-001"),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(PurchaseOrder("SUP-001", ""),
                      InvalidRestaurantDataException);

    SupplierProduct beans = makeSupplierProduct("ING-BEANS", "Beans");
    PurchaseOrder order("SUP-001", "BR-001");

    REQUIRE_FALSE(order.isFullyReceived());
    REQUIRE(order.getItems().empty());
    REQUIRE(order.getSupplierId() == "SUP-001");
    REQUIRE(order.getBranchId() == "BR-001");

    order.addItem(rice, 2.0);
    order.addItem(beans, 3.0);

    REQUIRE_THROWS_AS(order.addItem(rice, 1.0),
                      InvalidRestaurantDataException);

    order.removeItem("ING-BEANS");
    REQUIRE(order.getItems().size() == 1);
    REQUIRE_THROWS_AS(order.removeItem("missing"),
                      SupplierNotFoundException);

    REQUIRE_THROWS_AS(order.receiveItem("ING-RICE", 1.0),
                      InvalidOrderStateException);

    order.submit();
    REQUIRE_THROWS_AS(order.submit(), InvalidOrderStateException);
    REQUIRE_THROWS_AS(order.removeItem("ING-RICE"),
                      InvalidOrderStateException);
    REQUIRE_THROWS_AS(order.receiveItem("missing", 1.0),
                      SupplierNotFoundException);

    order.receiveItem("ING-RICE", 1.0);
    REQUIRE(order.getStatus() == PurchaseOrderStatus::PartiallyReceived);
    REQUIRE_THROWS_AS(order.cancel(), InvalidOrderStateException);

    order.receiveItem("ING-RICE", 1.0);
    REQUIRE(order.isFullyReceived());
}

TEST_CASE("Purchase order items track partial and complete receipts") {
    SupplierProduct product = makeSupplierProduct("ING-1", "Rice", 2.0);
    PurchaseOrderItem item(product, 10.0);
    REQUIRE(item.calculateSubtotal() == 20.0);
    REQUIRE(item.getOutstandingQuantity() == 10.0);
    item.receive(4.0);
    REQUIRE(item.getReceivedQuantity() == 4.0);
    REQUIRE(item.getOutstandingQuantity() == 6.0);
    REQUIRE_THROWS_AS(item.receive(7.0),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(PurchaseOrderItem(product, 0.5),
                      InvalidRestaurantDataException);
}

TEST_CASE("Purchase orders manage submission and goods receiving") {
    SupplierProduct rice = makeSupplierProduct("ING-RICE", "Rice", 2.0);
    SupplierProduct beans = makeSupplierProduct("ING-BEANS", "Beans", 3.0);
    PurchaseOrder order("SUP-001", "BR-001");
    order.addItem(rice, 10.0);
    order.addItem(beans, 5.0);
    REQUIRE(order.calculateTotal() == 35.0);
    REQUIRE(order.calculateOutstandingValue() == 35.0);

    PurchaseOrder emptyOrder("SUP-EMPTY", "BR-001");
    REQUIRE_THROWS_AS(emptyOrder.submit(), InvalidOrderStateException);

    order.submit();
    REQUIRE(order.getStatus() == PurchaseOrderStatus::Submitted);
    REQUIRE_THROWS_AS(order.addItem(rice, 1.0),
                      InvalidOrderStateException);
    order.receiveItem("ING-RICE", 4.0);
    REQUIRE(order.getStatus() == PurchaseOrderStatus::PartiallyReceived);
    REQUIRE(order.calculateOutstandingValue() == 27.0);
    order.receiveItem("ING-RICE", 6.0);
    order.receiveItem("ING-BEANS", 5.0);
    REQUIRE(order.isFullyReceived());
    REQUIRE(order.getStatus() == PurchaseOrderStatus::Received);
    REQUIRE_THROWS_AS(order.cancel(), InvalidOrderStateException);
    REQUIRE_THROWS_AS(order.receiveItem("missing", 1.0),
                      InvalidOrderStateException);
}

TEST_CASE("Purchase orders can be cancelled before receiving") {
    PurchaseOrder draft("SUP-002", "BR-001");
    draft.cancel();
    REQUIRE(draft.getStatus() == PurchaseOrderStatus::Cancelled);

    PurchaseOrder submitted("SUP-003", "BR-001");
    submitted.addItem(makeSupplierProduct("ING-3", "Oil"), 2.0);
    submitted.submit();
    submitted.cancel();
    REQUIRE(submitted.getStatus() == PurchaseOrderStatus::Cancelled);
    REQUIRE_THROWS_AS(submitted.submit(), InvalidOrderStateException);
}

TEST_CASE("Goods receipts record received quantities") {
    GoodsReceipt receipt("PUR-001");
    receipt.addReceivedItem("ING-1", 5.0);
    receipt.addReceivedItem("ING-2", 3.5);
    REQUIRE(receipt.getItems().size() == 2);
    REQUIRE(receipt.getTotalReceivedQuantity() == 8.5);
    REQUIRE(receipt.getPurchaseOrderId() == "PUR-001");
    REQUIRE_THROWS_AS(receipt.addReceivedItem("ING-3", 0.0),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(GoodsReceipt(""),
                      InvalidRestaurantDataException);
}

TEST_CASE("Kitchen and preparation tasks reject invalid states and inputs") {
    REQUIRE_THROWS_AS(
        KitchenStation("Grill", "", 2),
        InvalidRestaurantDataException
    );
    REQUIRE_THROWS_AS(
        KitchenStation("Grill", "BR-1", 0),
        InvalidRestaurantDataException
    );

    KitchenStation station("Grill", "BR-1", 2);
    REQUIRE_THROWS_AS(station.rename(" "), InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(station.updateCapacity(-1),
                      InvalidRestaurantDataException);
    REQUIRE_FALSE(station.canAcceptTasks(-1));

    REQUIRE_THROWS_AS(PreparationTask("", "Dish", 1),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(PreparationTask("D1", "", 1),
                      InvalidRestaurantDataException);

    PreparationTask task("D1", "Burger", 1);
    station.setActive(false);
    REQUIRE_THROWS_AS(task.assignStation(station), InvalidOrderStateException);

    station.setActive(true);
    task.assignStation(station);
    task.start();

    REQUIRE_THROWS_AS(task.assignStation(station), InvalidOrderStateException);
    REQUIRE_THROWS_AS(task.start(), InvalidOrderStateException);

    PreparationTask pendingTask("D2", "Salad", 1);
    REQUIRE_THROWS_AS(pendingTask.complete(), InvalidOrderStateException);

    pendingTask.cancel();
    REQUIRE(task.getStatus() == PreparationTaskStatus::InProgress);
    REQUIRE(pendingTask.getStatus() == PreparationTaskStatus::Cancelled);
    REQUIRE_THROWS_AS(pendingTask.cancel(), InvalidOrderStateException);
}

TEST_CASE("Preparation tickets cover task lookup and cancellation paths") {
    PreparationTicket emptyTicket("ORD-EMPTY");
    REQUIRE_FALSE(emptyTicket.areAllTasksCompleted());

    MenuDish dish = makeOperationsDish("Pasta", 14.0);
    OrderItem item(dish, 1);

    PreparationTicket ticket("ORD-TEST");
    ticket.addOrderItem(item);

    const std::string taskId = ticket.getTasks().front().getId();
    const PreparationTicket& constTicket = ticket;

    REQUIRE(constTicket.findTask(taskId).getDishName() == "Pasta");
    REQUIRE_THROWS_AS(constTicket.findTask("missing"),
                      MenuDishNotFoundException);

    ticket.cancelTask(taskId);
    REQUIRE(ticket.findTask(taskId).getStatus()
            == PreparationTaskStatus::Cancelled);
    REQUIRE_FALSE(ticket.areAllTasksCompleted());

    REQUIRE_THROWS_AS(ticket.cancelTask("missing"),
                      MenuDishNotFoundException);
}
