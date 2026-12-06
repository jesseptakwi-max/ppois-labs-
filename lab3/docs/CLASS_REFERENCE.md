# Class Reference — Implemented Design

## 1. Overview

This document describes declarations found in the current Lab 3 source headers. It distinguishes implemented classes from planned functionality.

The project uses C++17 and contains domain entities, application and reporting components, storage, utilities, and custom exceptions.

## 2. Domain Entities

### Restaurant foundation
- `Address` — stores address information.
- `ContactInformation` — stores contact details.
- `CompanySettings` — stores company configuration.
- `RestaurantCompany` — represents the restaurant company.
- `RestaurantBranch` — represents a restaurant branch.

### Reservations and dining
- `Reservation` — represents a reservation and its status.
- `ReservationParty` — represents reservation party information.
- `DiningArea` — represents a dining area.
- `DiningTable` — represents a restaurant table and its status.
- `SeatingAssignment` — represents a seating assignment.

### Customers and orders
- `Customer` — stores customer information.
- `LoyaltyTransaction` — represents a loyalty account transaction.
- `LoyaltyAccount` — manages customer loyalty information.
- `Discount` — represents a discount.
- `OrderItem` — represents an item in an order.
- `Order` — represents a customer order.

### Menu and recipes
- `Allergen` — represents allergen information.
- `Ingredient` — represents an ingredient.
- `RecipeItem` — associates a recipe with an ingredient.
- `Recipe` — represents a dish recipe.
- `DishVariant` — represents a dish variation.
- `MenuDish` — represents a menu dish.
- `MenuCategory` — groups menu dishes.
- `Menu` — represents a restaurant menu.

### Kitchen and supply operations
- `KitchenStation` — represents a kitchen workstation.
- `PreparationTask` — represents a preparation task.
- `PreparationTicket` — groups preparation work.
- `StockMovement` — records stock changes.
- `SupplierProduct` — represents a supplier's product.
- `Supplier` — represents a supplier.
- `PurchaseOrderItem` — represents an item on a purchase order.
- `PurchaseOrder` — represents a supplier order.
- `GoodsReceipt` — represents received goods.

### Staff and workforce
- `Employee` — represents an employee.
- `StaffRole` — represents a staff role.
- `EmployeeRole` — associates an employee with a role.
- `WorkShift` — represents a scheduled shift.
- `ShiftSchedule` — manages work shifts.
- `AttendanceRecord` — records attendance.

### Financial entities
- `PaymentTransaction` — represents a payment transaction.
- `Payment` — represents a payment.
- `InvoiceItem` — represents an invoice line.
- `Invoice` — represents an invoice.
- `Refund` — represents a refund.
- `Expense` — represents a business expense.

## 3. Application, Reporting, and Storage

### Application
- `RestaurantApplication` — coordinates application workflows.
- `ReservationEntry` — associates a reservation with a branch identifier.

### Reporting
- `FinancialReport` — calculates financial summaries.
- `BranchPerformanceReport` — calculates branch performance.
- `ReservationReport` — summarises reservations.
- `InventoryReport` — summarises ingredient movements.
- `WorkforceReport` — summarises workforce activity.

Summary structures:
- `FinancialSummary`
- `BranchPerformanceSummary`
- `ReservationSummary`
- `IngredientMovementSummary`
- `WorkforceSummary`

### Storage
- `StoredRecord` — represents a serialised entity record.
- `StorageService` — saves and loads records.

## 4. Utilities

- `DateTimeUtility` — date and time validation and current date.
- `IDGenerator` — identifier generation.
- `ValidationService` — reusable validation operations.
- `ValidationResult` — validation result and issue collection.
- `ValidationIssue` — describes a validation issue.

## 5. Enumerations

The domain headers declare 16 enumerations:

- `LoyaltyTransactionType`
- `DiscountType`
- `OrderStatus`
- `TableStatus`
- `PaymentMethod`
- `PaymentStatus`
- `PaymentTransactionType`
- `InvoiceStatus`
- `RefundStatus`
- `ExpenseStatus`
- `PreparationTaskStatus`
- `StockMovementType`
- `PurchaseOrderStatus`
- `ReservationStatus`
- `BranchStatus`
- `ShiftStatus`

Enumerations represent fixed sets of states or categories.

## 6. Exception Hierarchy

`RestaurantException` derives from `std::runtime_error`.

The 17 specialised exceptions are:

- `InvalidRestaurantDataException`
- `BranchNotFoundException`
- `TableNotAvailableException`
- `ReservationNotFoundException`
- `InvalidReservationException`
- `MenuDishNotFoundException`
- `InvalidMenuDishException`
- `CustomerNotFoundException`
- `InvalidOrderStateException`
- `EmptyOrderException`
- `InsufficientStockException`
- `SupplierNotFoundException`
- `EmployeeNotFoundException`
- `InvalidShiftException`
- `PaymentFailedException`
- `RefundExceedsPaymentException`
- `StorageException`

## 7. Design Relationships

The declarations establish several important relationships:

- `RestaurantApplication` coordinates the company, reservations, and storage.
- `RestaurantCompany` contains restaurant branches.
- `ShiftSchedule` manages a collection of `WorkShift` objects.
- `AttendanceRecord` is constructed from a `WorkShift` and stores its shift and employee identifiers.
- `RecipeItem` connects recipes and ingredients.
- `Order` contains order items.
- `PurchaseOrder` contains purchase order items.
- `Invoice` contains invoice items.
- Specialised exceptions inherit from `RestaurantException`.

These relationships describe the implemented model at a high level; exact ownership and cardinality depend on the individual class declarations.

## 8. Counting Notes

The current entity headers declare:

- 46 domain entity classes.
- 16 domain enumerations.

The wider project also contains application, reporting, storage, utility, and exception classes. The 17 specialised exceptions plus the base exception make 18 exception classes.

Counts refer to declared types, not the number of source files or methods. Forwarding headers do not create additional class declarations.