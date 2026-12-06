# Class Reference — Restaurant Management System

## 1. Overview

This document describes the implemented C++17 class model for the Restaurant Management System. It records the principal attributes, meaningful public operations, enumerations, custom exceptions, and relationships declared in the project headers.

The reference distinguishes:
- **Composition/containment:** an object stores another object or a collection of objects.
- **Identifier association:** an object stores an identifier that refers to another domain object.
- **Service dependency:** an operation accepts or processes another domain type without necessarily owning it.

Getters and setters are omitted from the operation lists where they merely expose or assign an attribute. Constructors are also omitted unless their role is important to understanding a relationship.

## 2. Domain Classes

### 2.1 Restaurant foundation

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `Address` | `street`, `city`, `region`, `postalCode`, `country` | `isComplete`, `format`, `update` |
| `ContactInformation` | `phone`, `email`, `website` | `isValid`, `updatePhone`, `updateEmail`, `updateWebsite` |
| `CompanySettings` | `currency`, `timeZone`, `defaultReservationMinutes`, `maximumPartySize`, `cancellationNoticeHours` | `allowsPartySize`, `requiresCancellationNotice` |
| `RestaurantCompany` | `id`, `name`, `legalName`, `taxIdentifier`, `settings`, `branches` | `rename`, `updateLegalName`, `updateTaxIdentifier`, `addBranch`, `removeBranch`, `findBranch`, `getBranchCount`, `getActiveBranchCount`, `hasBranch` |
| `RestaurantBranch` | `id`, `name`, `address`, `contact`, `capacity`, `status` | `rename`, `updateAddress`, `updateContact`, `changeStatus`, `setCapacity`, `canAccommodate`, `isOperational` |

### 2.2 Reservations and dining

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `Reservation` | `id`, `party`, `date`, `time`, `durationMinutes`, `status`, `notes` | `confirm`, `cancel`, `markSeated`, `complete`, `markNoShow`, `reschedule`, `updateParty`, `updateNotes`, `isActive`, `isForDate` |
| `ReservationParty` | `guestName`, `contactPhone`, `partySize`, `specialRequests` | `updateGuestName`, `updateContactPhone`, `changePartySize`, `updateSpecialRequests`, `hasSpecialRequests` |
| `DiningArea` | `id`, `name`, `description`, `tables` | `rename`, `updateDescription`, `addTable`, `removeTable`, `findTable`, `findAvailableTableIds`, `getTotalCapacity`, `getAvailableTableCount`, `hasTable` |
| `DiningTable` | `id`, `tableNumber`, `capacity`, `location`, `status` | `updateCapacity`, `updateLocation`, `reserve`, `occupy`, `release`, `markForMaintenance`, `restoreAvailability`, `canSeat`, `isAvailable` |
| `SeatingAssignment` | `id`, `reservationId`, `tableId`, `guestCount`, `assignedAt` | `changeTable`, `updateGuestCount`, `updateAssignmentTime`, `isForReservation`, `isForTable` |

### 2.3 Customers, loyalty, and orders

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `Customer` | `id`, `name`, `phone`, `email` | `updateName`, `updateContact` |
| `LoyaltyTransaction` | `id`, `type`, `points`, `description` | Represents an individual earned, redeemed, or adjusted points transaction |
| `LoyaltyAccount` | `id`, `customerId`, `balance`, `transactions` | `earnPoints`, `redeemPoints`, `adjustPoints`, `canRedeem` |
| `Discount` | `id`, `code`, `type`, `value`, `active` | `updateValue`, `setActive`, `calculate` |
| `OrderItem` | `dishId`, `dishName`, `quantity`, `unitPrice` | `updateQuantity`, `calculateSubtotal` |
| `Order` | `id`, `customerId`, `branchId`, `status`, `items`, `hasDiscount`, `discountCode`, `discount` | `addItem`, `removeItem`, `updateItem`, `applyDiscount`, `removeDiscount`, `confirm`, `startPreparation`, `markReady`, `complete`, `cancel`, `calculateSubtotal`, `calculateDiscount`, `calculateTotal`, `containsDish` |

### 2.4 Menu, ingredients, and recipes

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `Allergen` | `id`, `name`, `description` | `rename`, `updateDescription` |
| `Ingredient` | `id`, `name`, `unit`, `stock`, `unitCost`, `allergenIds` | `rename`, `updateUnit`, `restock`, `consume`, `updateUnitCost`, `addAllergen`, `removeAllergen`, `hasAllergen`, `hasStock` |
| `RecipeItem` | `ingredientId`, `quantity`, `unit` | `changeQuantity`, `changeUnit` |
| `Recipe` | `id`, `name`, `items` | `rename`, `addItem`, `removeItem`, `updateItem`, `containsIngredient`, `calculateCost`, `hasAllergen` |
| `DishVariant` | `id`, `name`, `additionalPrice` | `rename`, `updateAdditionalPrice` |
| `MenuDish` | `id`, `name`, `description`, `categoryId`, `price`, `available`, `recipe`, `variants`, `allergenIds` | `rename`, `updateDescription`, `updatePrice`, `setAvailable`, `addVariant`, `removeVariant`, `addAllergen`, `removeAllergen`, `containsAllergen`, `getPriceWithVariant` |
| `MenuCategory` | `id`, `name`, `description`, `active` | `rename`, `updateDescription`, `setActive` |
| `Menu` | `id`, `name`, `active`, `categories`, `dishes` | `rename`, `setActive`, `addCategory`, `removeCategory`, `addDish`, `removeDish`, `updateDishAvailability`, `findCategory`, `findDish`, `getAvailableDishes`, `getDishesByCategory`, `containsDish`, category and dish counts |

### 2.5 Kitchen, inventory, and suppliers

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `KitchenStation` | `id`, `name`, `branchId`, `capacity`, `active` | `rename`, `updateCapacity`, `setActive`, `canAcceptTasks` |
| `PreparationTask` | `id`, `dishId`, `dishName`, `stationId`, `quantity`, `status` | `assignStation`, `start`, `complete`, `cancel` |
| `PreparationTicket` | `id`, `orderId`, `tasks` | `addOrderItem`, `assignTask`, `startTask`, `completeTask`, `cancelTask`, `areAllTasksCompleted`, `findTask` |
| `StockMovement` | `id`, `ingredientId`, `type`, `quantity`, `note` | `apply` to an `Ingredient` |
| `SupplierProduct` | `id`, `ingredientId`, `productName`, `unit`, `unitPrice`, `minimumOrderQuantity` | `updatePrice`, `updateMinimumOrderQuantity`, `calculateCost` |
| `Supplier` | `id`, `name`, `phone`, `email`, `products` | `rename`, `updateContact`, `addProduct`, `removeProduct`, `findProduct`, `suppliesIngredient` |
| `PurchaseOrderItem` | `ingredientId`, `productName`, `unit`, `orderedQuantity`, `receivedQuantity`, `unitPrice` | `receive`, `getOutstandingQuantity`, `calculateSubtotal` |
| `PurchaseOrder` | `id`, `supplierId`, `branchId`, `status`, `items` | `addItem`, `removeItem`, `submit`, `receiveItem`, `cancel`, `calculateTotal`, `calculateOutstandingValue`, `isFullyReceived` |
| `GoodsReceipt` | `id`, `purchaseOrderId`, `items` | `addReceivedItem`, `getTotalReceivedQuantity` |

### 2.6 Staff and workforce

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `Employee` | `id`, `name`, `email`, `phone`, `branchId`, `active` | `updateName`, `updateContact`, `transferToBranch`, `setActive` |
| `StaffRole` | `id`, `name`, `description`, `permissions` | `rename`, `updateDescription`, `addPermission`, `removePermission`, `hasPermission` |
| `EmployeeRole` | `id`, `employeeId`, `roleId`, `assignedDate`, `active` | `revoke`, `isActive`, `belongsTo`, `grantsPermission` |
| `WorkShift` | `id`, `employeeId`, `branchId`, `date`, `startTime`, `endTime`, `breakMinutes`, `status` | `updateTimes`, `start`, `complete`, `cancel`, `overlaps`, `calculateHours` |
| `ShiftSchedule` | `shifts` | `addShift`, `cancelShift`, `startShift`, `completeShift`, `findShift`, `findEmployeeShifts`, `calculateEmployeeHours`, `getShiftCount` |
| `AttendanceRecord` | `id`, `shiftId`, `employeeId`, `scheduledStart`, `clockInTime`, `clockOutTime` | `clockIn`, `clockOut`, `isClockedIn`, `isClockedOut`, `isLate`, `calculateWorkedHours` |

### 2.7 Financial entities

| Class | Principal attributes | Meaningful operations |
|---|---|---|
| `PaymentTransaction` | `id`, `type`, `amount`, `description` | Represents an individual payment, authorisation, refund, or failure transaction |
| `Payment` | `id`, `orderId`, `branchId`, `amount`, `refundedAmount`, `method`, `status`, `transactions` | `authorize`, `complete`, `fail`, `recordRefund`, `getRemainingRefundableAmount`, `isSuccessful` |
| `InvoiceItem` | `description`, `quantity`, `unitPrice` | `calculateSubtotal` |
| `Invoice` | `id`, `orderId`, `customerId`, `branchId`, `issueDate`, `taxRate`, `amountPaid`, `status`, `items` | `recordPayment`, `cancel`, `calculateSubtotal`, `calculateTax`, `calculateTotal`, `getOutstandingBalance`, `isPaid` |
| `Refund` | `payment` pointer, `id`, `paymentId`, `amount`, `reason`, `rejectionReason`, `status` | `process`, `reject` |
| `Expense` | `id`, `branchId`, `category`, `description`, `date`, `rejectionReason`, `amount`, `status` | `approve`, `reject`, `markPaid` |

## 3. Application, Reporting, Storage, and Utilities

### 3.1 Application

| Type | Principal attributes | Meaningful operations |
|---|---|---|
| `ReservationEntry` (struct) | `branchId`, `reservation` | Data structure associating a reservation with its branch identifier |
| `RestaurantApplication` | `company`, `storage`, `reservations` | `addBranch`, `addReservation`, `findReservation`, `getReservations`, `findReservationsForDate`, `save`, `reload` |

`RestaurantApplication` coordinates the application-level company, reservation, and persistence workflows. Its private record-conversion operations translate application data to and from stored records.

### 3.2 Reporting

| Type | Principal attributes | Meaningful operations |
|---|---|---|
| `FinancialSummary` (struct) | `grossRevenue`, `refunds`, `netRevenue`, `paidExpenses`, `netProfit`, `successfulPayments`, `failedPayments`, `pendingExpenses` | Holds calculated financial indicators |
| `FinancialReport` | No persistent domain attributes | `generate` a financial summary from payments, expenses, and an optional branch identifier |
| `BranchPerformanceSummary` (struct) | `branchId`, `totalOrders`, `completedOrders`, `activeEmployees`, `revenue`, `refunds`, `expenses`, `netProfit`, `scheduledHours` | Holds branch performance indicators |
| `BranchPerformanceReport` | No persistent domain attributes | `generate` a branch summary from orders, payments, expenses, employees, and shifts |
| `ReservationSummary` (struct) | `total`, `pending`, `confirmed`, `seated`, `completed`, `cancelled`, `noShows`, `totalGuests` | Holds reservation counts and guest totals |
| `ReservationReport` | No persistent domain attributes | `generate` a reservation summary, optionally filtered by date |
| `IngredientMovementSummary` (struct) | `ingredientId`, `received`, `used`, `wasted`, `netMovement` | Holds inventory movement totals for an ingredient |
| `InventoryReport` | No persistent domain attributes | `generate` ingredient movement summaries from stock movements |
| `WorkforceSummary` (struct) | `employeeId`, `totalShifts`, `completedShifts`, `attendanceRecords`, `lateArrivals`, `scheduledHours`, `workedHours` | Holds workforce and attendance indicators |
| `WorkforceReport` | No persistent domain attributes | `generate` a workforce summary from shifts and attendance records |

### 3.3 Storage

| Type | Principal attributes | Meaningful operations |
|---|---|---|
| `StoredRecord` (struct) | `entityType`, `id`, `fields` | `hasField`, `getField`, `setField` |
| `StorageService` | `filePath` | `save`, `load`, `fileExists`, `getFilePath`; private `encode` and `decode` helpers |

`StoredRecord` is the storage representation of an entity. Its fields are represented as string key/value pairs.

### 3.4 Utilities and validation

| Type | Principal attributes | Meaningful operations |
|---|---|---|
| `DateTimeUtility` | No instance attributes | Static `isValidDate`, `isValidTime`, `currentDate` |
| `IDGenerator` | Static atomic identifier counter | Static `generate` |
| `ValidationIssue` (struct) | `field`, `message` | Describes one validation problem |
| `ValidationResult` | `issues` | `addIssue`, `isValid`, `getIssues`, `getSummary` |
| `ValidationService` | No instance attributes | Static `isNotEmpty`, `isPositive`, `isValidEmail`, `isValidPhone`, `validateRequired` |

## 4. Enumerations

The project declares the following 16 scoped enumerations.

| Enumeration | Values |
|---|---|
| `LoyaltyTransactionType` | `Earned`, `Redeemed`, `Adjusted` |
| `DiscountType` | `Percentage`, `FixedAmount` |
| `OrderStatus` | `Pending`, `Confirmed`, `Preparing`, `Ready`, `Completed`, `Cancelled` |
| `TableStatus` | `Available`, `Reserved`, `Occupied`, `Maintenance` |
| `PaymentMethod` | `Cash`, `Card`, `BankTransfer`, `DigitalWallet` |
| `PaymentStatus` | `Pending`, `Authorized`, `Completed`, `PartiallyRefunded`, `Refunded`, `Failed` |
| `PaymentTransactionType` | `Authorization`, `Payment`, `Refund`, `Failure` |
| `InvoiceStatus` | `Issued`, `PartiallyPaid`, `Paid`, `Cancelled` |
| `RefundStatus` | `Pending`, `Processed`, `Rejected` |
| `ExpenseStatus` | `Pending`, `Approved`, `Rejected`, `Paid` |
| `PreparationTaskStatus` | `Pending`, `InProgress`, `Completed`, `Cancelled` |
| `StockMovementType` | `Received`, `Used`, `Wasted` |
| `PurchaseOrderStatus` | `Draft`, `Submitted`, `PartiallyReceived`, `Received`, `Cancelled` |
| `ReservationStatus` | `Pending`, `Confirmed`, `Seated`, `Completed`, `Cancelled`, `NoShow` |
| `BranchStatus` | `Active`, `TemporarilyClosed`, `PermanentlyClosed` |
| `ShiftStatus` | `Scheduled`, `InProgress`, `Completed`, `Cancelled` |

These enumerations constrain state and category values used by the domain entities and their operations.

## 5. Custom Exception Hierarchy

`RestaurantException` derives from `std::runtime_error` and is the common base for the specialised application exceptions.

| Exception | Purpose |
|---|---|
| `RestaurantException` | Common base exception for restaurant application errors |
| `InvalidRestaurantDataException` | Invalid restaurant or company data |
| `BranchNotFoundException` | Requested restaurant branch cannot be found |
| `TableNotAvailableException` | Requested table is unavailable |
| `ReservationNotFoundException` | Requested reservation cannot be found |
| `InvalidReservationException` | Reservation data or operation is invalid |
| `MenuDishNotFoundException` | Requested menu dish cannot be found |
| `InvalidMenuDishException` | Menu dish data or operation is invalid |
| `CustomerNotFoundException` | Requested customer cannot be found |
| `InvalidOrderStateException` | Requested order operation is invalid for its current state |
| `EmptyOrderException` | An operation requires an order containing items |
| `InsufficientStockException` | Ingredient stock is insufficient for an operation |
| `SupplierNotFoundException` | Requested supplier cannot be found |
| `EmployeeNotFoundException` | Requested employee cannot be found |
| `InvalidShiftException` | Shift data or operation is invalid |
| `PaymentFailedException` | Payment operation failed |
| `RefundExceedsPaymentException` | Requested refund exceeds the refundable payment amount |
| `StorageException` | Storage or persistence operation failed |

The specialised exceptions provide more precise error categories while retaining compatibility with code that catches `RestaurantException` or `std::exception`.

## 6. Associations and Relationships

The following relationships are derived from object-valued members, collections, pointer members, method parameters, and stored identifiers in the declarations. An identifier association does not by itself imply C++ object ownership or enforce referential integrity.

### 6.1 Object-valued members and maintained collections

| No. | Source | Target | Relationship |
|---:|---|---|---|
| 1 | `RestaurantCompany` | `CompanySettings` | Company contains its settings object |
| 2 | `RestaurantCompany` | `RestaurantBranch` | Company maintains a collection of branches |
| 3 | `RestaurantBranch` | `Address` | Branch contains an address value |
| 4 | `RestaurantBranch` | `ContactInformation` | Branch contains contact information |
| 5 | `RestaurantApplication` | `RestaurantCompany` | Application contains the company model |
| 6 | `RestaurantApplication` | `StorageService` | Application holds and uses a storage service member |
| 7 | `RestaurantApplication` | `ReservationEntry` | Application maintains reservation entries |
| 8 | `ReservationEntry` | `Reservation` | Entry contains a reservation value |
| 9 | `Reservation` | `ReservationParty` | Reservation contains party details |
| 10 | `DiningArea` | `DiningTable` | Dining area maintains a table collection |
| 11 | `LoyaltyAccount` | `LoyaltyTransaction` | Account maintains transaction history |
| 12 | `Order` | `OrderItem` | Order maintains its item collection |
| 13 | `Order` | `Discount` | Order stores an applied discount |
| 14 | `Menu` | `MenuCategory` | Menu maintains category objects |
| 15 | `Menu` | `MenuDish` | Menu maintains dish objects |
| 16 | `MenuDish` | `Recipe` | Dish contains its recipe |
| 17 | `MenuDish` | `DishVariant` | Dish maintains variant objects |
| 18 | `Recipe` | `RecipeItem` | Recipe maintains ingredient-line objects |
| 19 | `PreparationTicket` | `PreparationTask` | Ticket maintains preparation tasks |
| 20 | `Supplier` | `SupplierProduct` | Supplier maintains its product collection |
| 21 | `PurchaseOrder` | `PurchaseOrderItem` | Purchase order maintains order lines |
| 22 | `Payment` | `PaymentTransaction` | Payment maintains transaction history |
| 23 | `Invoice` | `InvoiceItem` | Invoice maintains invoice lines |
| 24 | `ShiftSchedule` | `WorkShift` | Schedule maintains shift objects |
| 25 | `ValidationResult` | `ValidationIssue` | Validation result maintains issue objects |

### 6.2 Identifier-based associations and dependencies

| No. | Source | Target | Association basis |
|---:|---|---|---|
| 26 | `SeatingAssignment` | `Reservation` | `reservationId` |
| 27 | `SeatingAssignment` | `DiningTable` | `tableId` |
| 28 | `LoyaltyAccount` | `Customer` | `customerId` |
| 29 | `Order` | `Customer` | `customerId` |
| 30 | `Order` | `RestaurantBranch` | `branchId` |
| 31 | `OrderItem` | `MenuDish` | `dishId` |
| 32 | `Ingredient` | `Allergen` | `allergenIds` |
| 33 | `RecipeItem` | `Ingredient` | `ingredientId` |
| 34 | `MenuDish` | `MenuCategory` | `categoryId` |
| 35 | `MenuDish` | `Allergen` | `allergenIds` |
| 36 | `KitchenStation` | `RestaurantBranch` | `branchId` |
| 37 | `PreparationTask` | `MenuDish` | `dishId` |
| 38 | `PreparationTask` | `KitchenStation` | `stationId` |
| 39 | `PreparationTicket` | `Order` | `orderId` |
| 40 | `StockMovement` | `Ingredient` | `ingredientId`; `apply` accepts an `Ingredient` |
| 41 | `SupplierProduct` | `Ingredient` | `ingredientId` |
| 42 | `PurchaseOrder` | `Supplier` | `supplierId` |
| 43 | `PurchaseOrder` | `RestaurantBranch` | `branchId` |
| 44 | `PurchaseOrderItem` | `Ingredient` | `ingredientId` |
| 45 | `GoodsReceipt` | `PurchaseOrder` | `purchaseOrderId` |
| 46 | `Employee` | `RestaurantBranch` | `branchId` |
| 47 | `EmployeeRole` | `Employee` | `employeeId` |
| 48 | `EmployeeRole` | `StaffRole` | `roleId` |
| 49 | `WorkShift` | `Employee` | `employeeId` |
| 50 | `WorkShift` | `RestaurantBranch` | `branchId` |
| 51 | `AttendanceRecord` | `WorkShift` | `shiftId` |
| 52 | `AttendanceRecord` | `Employee` | `employeeId` |
| 53 | `Payment` | `Order` | `orderId` |
| 54 | `Payment` | `RestaurantBranch` | `branchId` |
| 55 | `Refund` | `Payment` | `Payment*` and `paymentId` |
| 56 | `Invoice` | `Order` | `orderId` |
| 57 | `Invoice` | `Customer` | `customerId` |
| 58 | `Invoice` | `RestaurantBranch` | `branchId` |
| 59 | `Expense` | `RestaurantBranch` | `branchId` |

The reporting components also depend on domain collections supplied to their `generate` operations. For example, `BranchPerformanceReport` processes orders, payments, expenses, employees, and shifts; `WorkforceReport` processes shifts and attendance records.

## 7. Design Notes

- Domain entities encapsulate state changes and business rules rather than placing all behaviour in the console interface.
- State-related operations are represented by explicit enumerations and entity methods.
- Collections are used where an entity manages multiple related objects, such as menu dishes, order items, shifts, and payment transactions.
- Identifier-based links keep references between independently managed domain records.
- Reporting classes calculate summaries from supplied domain data.
- `StorageService` separates record persistence from the application workflow.
- `ValidationService`, `DateTimeUtility`, and `IDGenerator` provide reusable utility operations.
- Custom exceptions represent invalid data, missing entities, invalid state transitions, financial errors, and persistence failures.

## 8. Counting and Scope Notes

The source headers declare the domain, application, reporting, storage, utility, and exception types documented above. The project also declares 16 enumerations and 8 data structures.

The declaration inventory distinguishes:
- Classes from `enum class` declarations.
- Structs from classes.
- Specialised exceptions from their common base.
- Meaningful operations from simple accessors and constructors.

The field inventory script produced 278 candidate data members: 234 in class declarations and 44 in structs. These are source-level candidate counts; the assignment's final attribute count should follow its definition of a field.

The method inventory script reported 637 method declarations before excluding accessors, constructors, and implementation helpers. That number is not presented as the number of meaningful behaviours.

Relationship counts distinguish direct object containment from identifier-based associations. They should not be interpreted as 59 composition relationships.

This reference documents the declarations and relationships present in the source headers; it does not claim that every domain operation is exposed through the console menu.

## 9. Complete Class and Struct Declaration Inventory

Generated from Doxygen's parsed C++ declarations. This inventory includes function declarations, constructors, overloads, accessors, mutators, private helpers, and data members.

Access levels are shown explicitly. Function signatures include return types, parameter types, and qualifiers captured by Doxygen.

### `Address` (class)

- **private field:** `std::string street`
- **private field:** `std::string city`
- **private field:** `std::string region`
- **private field:** `std::string postalCode`
- **private field:** `std::string country`
- **public function:** `Address()=default`
- **public function:** `Address(const std::string &street, const std::string &city, const std::string &region, const std::string &postalCode, const std::string &country)`
- **public function:** `bool isComplete() const`
- **public function:** `std::string format() const`
- **public function:** `void update(const std::string &street, const std::string &city, const std::string &region, const std::string &postalCode, const std::string &country)`
- **public function:** `const std::string & getStreet() const`
- **public function:** `const std::string & getCity() const`
- **public function:** `const std::string & getRegion() const`
- **public function:** `const std::string & getPostalCode() const`
- **public function:** `const std::string & getCountry() const`

### `Allergen` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string description`
- **public function:** `Allergen(const std::string &name, const std::string &description="")`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateDescription(const std::string &description)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getDescription() const`

### `AttendanceRecord` (class)

- **private field:** `std::string id`
- **private field:** `std::string shiftId`
- **private field:** `std::string employeeId`
- **private field:** `std::string scheduledStart`
- **private field:** `std::string clockInTime`
- **private field:** `std::string clockOutTime`
- **public function:** `AttendanceRecord(const WorkShift &shift)`
- **public function:** `void clockIn(const std::string &time)`
- **public function:** `void clockOut(const std::string &time)`
- **public function:** `bool isClockedIn() const`
- **public function:** `bool isClockedOut() const`
- **public function:** `bool isLate() const`
- **public function:** `double calculateWorkedHours() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getShiftId() const`
- **public function:** `const std::string & getEmployeeId() const`
- **public function:** `const std::string & getClockInTime() const`
- **public function:** `const std::string & getClockOutTime() const`
- **private function:** `static int toMinutes(const std::string &time)`

### `BranchNotFoundException` (class)

- **public function:** `BranchNotFoundException(const std::string &message)`

### `BranchPerformanceReport` (class)

- **public function:** `static BranchPerformanceSummary generate(const std::string &branchId, const std::vector< Order > &orders, const std::vector< Payment > &payments, const std::vector< Expense > &expenses, const std::vector< Employee > &employees, const std::vector< WorkShift > &shifts)`

### `BranchPerformanceSummary` (struct)

- **public field:** `std::string branchId`
- **public field:** `std::size_t totalOrders = = 0`
- **public field:** `std::size_t completedOrders = = 0`
- **public field:** `std::size_t activeEmployees = = 0`
- **public field:** `double revenue = = 0.0`
- **public field:** `double refunds = = 0.0`
- **public field:** `double expenses = = 0.0`
- **public field:** `double netProfit = = 0.0`
- **public field:** `double scheduledHours = = 0.0`

### `CompanySettings` (class)

- **private field:** `std::string currency`
- **private field:** `std::string timeZone`
- **private field:** `int defaultReservationMinutes`
- **private field:** `int maximumPartySize`
- **private field:** `int cancellationNoticeHours`
- **public function:** `CompanySettings()`
- **public function:** `void setCurrency(const std::string &currency)`
- **public function:** `void setTimeZone(const std::string &timeZone)`
- **public function:** `void setDefaultReservationMinutes(int minutes)`
- **public function:** `void setMaximumPartySize(int size)`
- **public function:** `void setCancellationNoticeHours(int hours)`
- **public function:** `bool allowsPartySize(int size) const`
- **public function:** `bool requiresCancellationNotice(int hoursBefore) const`
- **public function:** `const std::string & getCurrency() const`
- **public function:** `const std::string & getTimeZone() const`
- **public function:** `int getDefaultReservationMinutes() const`
- **public function:** `int getMaximumPartySize() const`
- **public function:** `int getCancellationNoticeHours() const`

### `ContactInformation` (class)

- **private field:** `std::string phone`
- **private field:** `std::string email`
- **private field:** `std::string website`
- **public function:** `ContactInformation()=default`
- **public function:** `ContactInformation(const std::string &phone, const std::string &email, const std::string &website="")`
- **public function:** `bool isValid() const`
- **public function:** `void updatePhone(const std::string &phone)`
- **public function:** `void updateEmail(const std::string &email)`
- **public function:** `void updateWebsite(const std::string &website)`
- **public function:** `const std::string & getPhone() const`
- **public function:** `const std::string & getEmail() const`
- **public function:** `const std::string & getWebsite() const`

### `Customer` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string phone`
- **private field:** `std::string email`
- **public function:** `Customer(const std::string &name, const std::string &phone, const std::string &email)`
- **public function:** `void updateName(const std::string &name)`
- **public function:** `void updateContact(const std::string &phone, const std::string &email)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getPhone() const`
- **public function:** `const std::string & getEmail() const`

### `CustomerNotFoundException` (class)

- **public function:** `CustomerNotFoundException(const std::string &message)`

### `DateTimeUtility` (class)

- **public function:** `static bool isValidDate(const std::string &date)`
- **public function:** `static bool isValidTime(const std::string &time)`
- **public function:** `static std::string currentDate()`

### `DiningArea` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string description`
- **private field:** `std::vector< DiningTable > tables`
- **public function:** `DiningArea(const std::string &name, const std::string &description)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateDescription(const std::string &description)`
- **public function:** `void addTable(const DiningTable &table)`
- **public function:** `bool removeTable(const std::string &tableId)`
- **public function:** `DiningTable & findTable(const std::string &tableId)`
- **public function:** `const DiningTable & findTable(const std::string &tableId) const`
- **public function:** `std::vector< std::string > findAvailableTableIds(int guests) const`
- **public function:** `int getTotalCapacity() const`
- **public function:** `std::size_t getAvailableTableCount() const`
- **public function:** `bool hasTable(const std::string &tableId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `const std::vector< DiningTable > & getTables() const`

### `DiningTable` (class)

- **private field:** `std::string id`
- **private field:** `int tableNumber`
- **private field:** `int capacity`
- **private field:** `std::string location`
- **private field:** `TableStatus status`
- **public function:** `DiningTable(int tableNumber, int capacity, const std::string &location)`
- **public function:** `void updateCapacity(int capacity)`
- **public function:** `void updateLocation(const std::string &location)`
- **public function:** `void reserve(int guests)`
- **public function:** `void occupy()`
- **public function:** `void release()`
- **public function:** `void markForMaintenance()`
- **public function:** `void restoreAvailability()`
- **public function:** `bool canSeat(int guests) const`
- **public function:** `bool isAvailable() const`
- **public function:** `const std::string & getId() const`
- **public function:** `int getTableNumber() const`
- **public function:** `int getCapacity() const`
- **public function:** `const std::string & getLocation() const`
- **public function:** `TableStatus getStatus() const`

### `Discount` (class)

- **private field:** `std::string id`
- **private field:** `std::string code`
- **private field:** `DiscountType type`
- **private field:** `double value`
- **private field:** `bool active`
- **public function:** `Discount(const std::string &code, DiscountType type, double value)`
- **public function:** `void updateValue(double value)`
- **public function:** `void setActive(bool active)`
- **public function:** `double calculate(double subtotal) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getCode() const`
- **public function:** `DiscountType getType() const`
- **public function:** `double getValue() const`
- **public function:** `bool isActive() const`

### `DishVariant` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `double additionalPrice`
- **public function:** `DishVariant(const std::string &name, double additionalPrice)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateAdditionalPrice(double price)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `double getAdditionalPrice() const`

### `Employee` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string email`
- **private field:** `std::string phone`
- **private field:** `std::string branchId`
- **private field:** `bool active`
- **public function:** `Employee(const std::string &name, const std::string &email, const std::string &phone, const std::string &branchId)`
- **public function:** `void updateName(const std::string &name)`
- **public function:** `void updateContact(const std::string &email, const std::string &phone)`
- **public function:** `void transferToBranch(const std::string &branchId)`
- **public function:** `void setActive(bool active)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getEmail() const`
- **public function:** `const std::string & getPhone() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `bool isActive() const`

### `EmployeeNotFoundException` (class)

- **public function:** `EmployeeNotFoundException(const std::string &message)`

### `EmployeeRole` (class)

- **private field:** `std::string id`
- **private field:** `std::string employeeId`
- **private field:** `std::string roleId`
- **private field:** `std::string assignedDate`
- **private field:** `bool active`
- **public function:** `EmployeeRole(const Employee &employee, const StaffRole &role, const std::string &assignedDate)`
- **public function:** `void revoke()`
- **public function:** `bool isActive() const`
- **public function:** `bool belongsTo(const std::string &employeeId) const`
- **public function:** `bool grantsPermission(const std::string &permission, const StaffRole &role) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getEmployeeId() const`
- **public function:** `const std::string & getRoleId() const`
- **public function:** `const std::string & getAssignedDate() const`

### `EmptyOrderException` (class)

- **public function:** `EmptyOrderException(const std::string &message)`

### `Expense` (class)

- **private field:** `std::string id`
- **private field:** `std::string branchId`
- **private field:** `std::string category`
- **private field:** `std::string description`
- **private field:** `std::string date`
- **private field:** `std::string rejectionReason`
- **private field:** `double amount`
- **private field:** `ExpenseStatus status`
- **public function:** `Expense(const std::string &branchId, const std::string &category, const std::string &description, double amount, const std::string &date)`
- **public function:** `void approve()`
- **public function:** `void reject(const std::string &reason)`
- **public function:** `void markPaid()`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `const std::string & getCategory() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `const std::string & getDate() const`
- **public function:** `const std::string & getRejectionReason() const`
- **public function:** `double getAmount() const`
- **public function:** `ExpenseStatus getStatus() const`

### `FinancialReport` (class)

- **public function:** `static FinancialSummary generate(const std::vector< Payment > &payments, const std::vector< Expense > &expenses, const std::string &branchId="")`

### `FinancialSummary` (struct)

- **public field:** `double grossRevenue = = 0.0`
- **public field:** `double refunds = = 0.0`
- **public field:** `double netRevenue = = 0.0`
- **public field:** `double paidExpenses = = 0.0`
- **public field:** `double netProfit = = 0.0`
- **public field:** `std::size_t successfulPayments = = 0`
- **public field:** `std::size_t failedPayments = = 0`
- **public field:** `std::size_t pendingExpenses = = 0`

### `GoodsReceipt` (class)

- **private field:** `std::string id`
- **private field:** `std::string purchaseOrderId`
- **private field:** `std::vector< std::pair< std::string, double > > items`
- **public function:** `GoodsReceipt(const std::string &purchaseOrderId)`
- **public function:** `void addReceivedItem(const std::string &ingredientId, double quantity)`
- **public function:** `double getTotalReceivedQuantity() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getPurchaseOrderId() const`
- **public function:** `const std::vector< std::pair< std::string, double > > & getItems() const`

### `IDGenerator` (class)

- **private field:** `std::atomic< unsigned long long > nextId = {1}`
- **public function:** `static std::string generate(const std::string &prefix)`

### `Ingredient` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string unit`
- **private field:** `double stock`
- **private field:** `double unitCost`
- **private field:** `std::vector< std::string > allergenIds`
- **public function:** `Ingredient(const std::string &name, const std::string &unit, double stock, double unitCost)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateUnit(const std::string &unit)`
- **public function:** `void restock(double quantity)`
- **public function:** `void consume(double quantity)`
- **public function:** `void updateUnitCost(double cost)`
- **public function:** `void addAllergen(const std::string &allergenId)`
- **public function:** `void removeAllergen(const std::string &allergenId)`
- **public function:** `bool hasAllergen(const std::string &allergenId) const`
- **public function:** `bool hasStock(double quantity) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getUnit() const`
- **public function:** `double getStock() const`
- **public function:** `double getUnitCost() const`
- **public function:** `const std::vector< std::string > & getAllergenIds() const`

### `IngredientMovementSummary` (struct)

- **public field:** `std::string ingredientId`
- **public field:** `double received = = 0.0`
- **public field:** `double used = = 0.0`
- **public field:** `double wasted = = 0.0`
- **public field:** `double netMovement = = 0.0`

### `InsufficientStockException` (class)

- **public function:** `InsufficientStockException(const std::string &message)`

### `InvalidMenuDishException` (class)

- **public function:** `InvalidMenuDishException(const std::string &message)`

### `InvalidOrderStateException` (class)

- **public function:** `InvalidOrderStateException(const std::string &message)`

### `InvalidReservationException` (class)

- **public function:** `InvalidReservationException(const std::string &message)`

### `InvalidRestaurantDataException` (class)

- **public function:** `InvalidRestaurantDataException(const std::string &message)`

### `InvalidShiftException` (class)

- **public function:** `InvalidShiftException(const std::string &message)`

### `InventoryReport` (class)

- **public function:** `static std::vector< IngredientMovementSummary > generate(const std::vector< StockMovement > &movements)`

### `Invoice` (class)

- **private field:** `std::string id`
- **private field:** `std::string orderId`
- **private field:** `std::string customerId`
- **private field:** `std::string branchId`
- **private field:** `std::string issueDate`
- **private field:** `double taxRate`
- **private field:** `double amountPaid`
- **private field:** `InvoiceStatus status`
- **private field:** `std::vector< InvoiceItem > items`
- **public function:** `Invoice(const Order &order, double taxRate=0.0)`
- **public function:** `void recordPayment(double amount)`
- **public function:** `void cancel()`
- **public function:** `double calculateSubtotal() const`
- **public function:** `double calculateTax() const`
- **public function:** `double calculateTotal() const`
- **public function:** `double getOutstandingBalance() const`
- **public function:** `bool isPaid() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getOrderId() const`
- **public function:** `const std::string & getCustomerId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `const std::string & getIssueDate() const`
- **public function:** `double getTaxRate() const`
- **public function:** `double getAmountPaid() const`
- **public function:** `InvoiceStatus getStatus() const`
- **public function:** `const std::vector< InvoiceItem > & getItems() const`

### `InvoiceItem` (class)

- **private field:** `std::string description`
- **private field:** `int quantity`
- **private field:** `double unitPrice`
- **public function:** `InvoiceItem(const std::string &description, int quantity, double unitPrice)`
- **public function:** `double calculateSubtotal() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `int getQuantity() const`
- **public function:** `double getUnitPrice() const`

### `KitchenStation` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string branchId`
- **private field:** `int capacity`
- **private field:** `bool active`
- **public function:** `KitchenStation(const std::string &name, const std::string &branchId, int capacity)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateCapacity(int capacity)`
- **public function:** `void setActive(bool active)`
- **public function:** `bool canAcceptTasks(int currentTasks) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `int getCapacity() const`
- **public function:** `bool isActive() const`

### `LoyaltyAccount` (class)

- **private field:** `std::string id`
- **private field:** `std::string customerId`
- **private field:** `int balance`
- **private field:** `std::vector< LoyaltyTransaction > transactions`
- **public function:** `LoyaltyAccount(const std::string &customerId)`
- **public function:** `void earnPoints(int points, const std::string &description)`
- **public function:** `void redeemPoints(int points, const std::string &description)`
- **public function:** `void adjustPoints(int points, const std::string &description)`
- **public function:** `bool canRedeem(int points) const`
- **public function:** `int getBalance() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getCustomerId() const`
- **public function:** `const std::vector< LoyaltyTransaction > & getTransactions() const`

### `LoyaltyTransaction` (class)

- **private field:** `std::string id`
- **private field:** `LoyaltyTransactionType type`
- **private field:** `int points`
- **private field:** `std::string description`
- **public function:** `LoyaltyTransaction(LoyaltyTransactionType type, int points, const std::string &description)`
- **public function:** `const std::string & getId() const`
- **public function:** `LoyaltyTransactionType getType() const`
- **public function:** `int getPoints() const`
- **public function:** `const std::string & getDescription() const`

### `Menu` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `bool active`
- **private field:** `std::vector< MenuCategory > categories`
- **private field:** `std::vector< MenuDish > dishes`
- **public function:** `Menu(const std::string &name)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void setActive(bool active)`
- **public function:** `void addCategory(const MenuCategory &category)`
- **public function:** `void removeCategory(const std::string &categoryId)`
- **public function:** `void addDish(const MenuDish &dish)`
- **public function:** `void removeDish(const std::string &dishId)`
- **public function:** `void updateDishAvailability(const std::string &dishId, bool available)`
- **public function:** `const MenuCategory & findCategory(const std::string &categoryId) const`
- **public function:** `const MenuDish & findDish(const std::string &dishId) const`
- **public function:** `std::vector< MenuDish > getAvailableDishes() const`
- **public function:** `std::vector< MenuDish > getDishesByCategory(const std::string &categoryId) const`
- **public function:** `bool containsDish(const std::string &dishId) const`
- **public function:** `std::size_t getDishCount() const`
- **public function:** `std::size_t getCategoryCount() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `bool isActive() const`
- **public function:** `const std::vector< MenuCategory > & getCategories() const`
- **public function:** `const std::vector< MenuDish > & getDishes() const`

### `MenuCategory` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string description`
- **private field:** `bool active`
- **public function:** `MenuCategory(const std::string &name, const std::string &description="")`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateDescription(const std::string &description)`
- **public function:** `void setActive(bool active)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `bool isActive() const`

### `MenuDish` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string description`
- **private field:** `std::string categoryId`
- **private field:** `double price`
- **private field:** `bool available`
- **private field:** `Recipe recipe`
- **private field:** `std::vector< DishVariant > variants`
- **private field:** `std::vector< std::string > allergenIds`
- **public function:** `MenuDish(const std::string &name, const std::string &description, const std::string &categoryId, double price, const Recipe &recipe)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateDescription(const std::string &description)`
- **public function:** `void updatePrice(double price)`
- **public function:** `void setAvailable(bool available)`
- **public function:** `void addVariant(const DishVariant &variant)`
- **public function:** `void removeVariant(const std::string &variantId)`
- **public function:** `void addAllergen(const std::string &allergenId)`
- **public function:** `void removeAllergen(const std::string &allergenId)`
- **public function:** `bool containsAllergen(const std::string &allergenId) const`
- **public function:** `double getPriceWithVariant(const std::string &variantId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `const std::string & getCategoryId() const`
- **public function:** `double getPrice() const`
- **public function:** `bool isAvailable() const`
- **public function:** `const Recipe & getRecipe() const`
- **public function:** `const std::vector< DishVariant > & getVariants() const`
- **public function:** `const std::vector< std::string > & getAllergenIds() const`

### `MenuDishNotFoundException` (class)

- **public function:** `MenuDishNotFoundException(const std::string &message)`

### `Order` (class)

- **private field:** `std::string id`
- **private field:** `std::string customerId`
- **private field:** `std::string branchId`
- **private field:** `OrderStatus status`
- **private field:** `std::vector< OrderItem > items`
- **private field:** `bool hasDiscount`
- **private field:** `std::string discountCode`
- **private field:** `Discount discount`
- **public function:** `Order(const std::string &customerId, const std::string &branchId)`
- **public function:** `void addItem(const MenuDish &dish, int quantity)`
- **public function:** `void removeItem(const std::string &dishId)`
- **public function:** `void updateItemQuantity(const std::string &dishId, int quantity)`
- **public function:** `void applyDiscount(const Discount &discount)`
- **public function:** `void removeDiscount()`
- **public function:** `void confirm()`
- **public function:** `void startPreparation()`
- **public function:** `void markReady()`
- **public function:** `void complete()`
- **public function:** `void cancel()`
- **public function:** `double calculateSubtotal() const`
- **public function:** `double calculateDiscount() const`
- **public function:** `double calculateTotal() const`
- **public function:** `bool containsDish(const std::string &dishId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getCustomerId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `OrderStatus getStatus() const`
- **public function:** `const std::string & getDiscountCode() const`
- **public function:** `const std::vector< OrderItem > & getItems() const`
- **private function:** `void requireEditable() const`

### `OrderItem` (class)

- **private field:** `std::string dishId`
- **private field:** `std::string dishName`
- **private field:** `int quantity`
- **private field:** `double unitPrice`
- **public function:** `OrderItem(const MenuDish &dish, int quantity)`
- **public function:** `void updateQuantity(int quantity)`
- **public function:** `double calculateSubtotal() const`
- **public function:** `const std::string & getDishId() const`
- **public function:** `const std::string & getDishName() const`
- **public function:** `int getQuantity() const`
- **public function:** `double getUnitPrice() const`

### `Payment` (class)

- **private field:** `std::string id`
- **private field:** `std::string orderId`
- **private field:** `std::string branchId`
- **private field:** `double amount`
- **private field:** `double refundedAmount`
- **private field:** `PaymentMethod method`
- **private field:** `PaymentStatus status`
- **private field:** `std::vector< PaymentTransaction > transactions`
- **public function:** `Payment(const std::string &orderId, const std::string &branchId, double amount, PaymentMethod method)`
- **public function:** `void authorize()`
- **public function:** `void complete()`
- **public function:** `void fail(const std::string &reason)`
- **public function:** `void recordRefund(double amount, const std::string &reason)`
- **public function:** `double getRemainingRefundableAmount() const`
- **public function:** `bool isSuccessful() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getOrderId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `double getAmount() const`
- **public function:** `double getRefundedAmount() const`
- **public function:** `PaymentMethod getMethod() const`
- **public function:** `PaymentStatus getStatus() const`
- **public function:** `const std::vector< PaymentTransaction > & getTransactions() const`

### `PaymentFailedException` (class)

- **public function:** `PaymentFailedException(const std::string &message)`

### `PaymentTransaction` (class)

- **private field:** `std::string id`
- **private field:** `PaymentTransactionType type`
- **private field:** `double amount`
- **private field:** `std::string description`
- **public function:** `PaymentTransaction(PaymentTransactionType type, double amount, const std::string &description)`
- **public function:** `const std::string & getId() const`
- **public function:** `PaymentTransactionType getType() const`
- **public function:** `double getAmount() const`
- **public function:** `const std::string & getDescription() const`

### `PreparationTask` (class)

- **private field:** `std::string id`
- **private field:** `std::string dishId`
- **private field:** `std::string dishName`
- **private field:** `std::string stationId`
- **private field:** `int quantity`
- **private field:** `PreparationTaskStatus status`
- **public function:** `PreparationTask(const std::string &dishId, const std::string &dishName, int quantity)`
- **public function:** `void assignStation(const KitchenStation &station)`
- **public function:** `void start()`
- **public function:** `void complete()`
- **public function:** `void cancel()`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getDishId() const`
- **public function:** `const std::string & getDishName() const`
- **public function:** `const std::string & getStationId() const`
- **public function:** `int getQuantity() const`
- **public function:** `PreparationTaskStatus getStatus() const`

### `PreparationTicket` (class)

- **private field:** `std::string id`
- **private field:** `std::string orderId`
- **private field:** `std::vector< PreparationTask > tasks`
- **public function:** `PreparationTicket(const std::string &orderId)`
- **public function:** `void addOrderItem(const OrderItem &item)`
- **public function:** `void assignTask(const std::string &taskId, const KitchenStation &station)`
- **public function:** `void startTask(const std::string &taskId)`
- **public function:** `void completeTask(const std::string &taskId)`
- **public function:** `void cancelTask(const std::string &taskId)`
- **public function:** `bool areAllTasksCompleted() const`
- **public function:** `const PreparationTask & findTask(const std::string &taskId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getOrderId() const`
- **public function:** `const std::vector< PreparationTask > & getTasks() const`
- **private function:** `PreparationTask & findMutableTask(const std::string &taskId)`

### `PurchaseOrder` (class)

- **private field:** `std::string id`
- **private field:** `std::string supplierId`
- **private field:** `std::string branchId`
- **private field:** `PurchaseOrderStatus status`
- **private field:** `std::vector< PurchaseOrderItem > items`
- **public function:** `PurchaseOrder(const std::string &supplierId, const std::string &branchId)`
- **public function:** `void addItem(const SupplierProduct &product, double quantity)`
- **public function:** `void removeItem(const std::string &ingredientId)`
- **public function:** `void submit()`
- **public function:** `void receiveItem(const std::string &ingredientId, double quantity)`
- **public function:** `void cancel()`
- **public function:** `double calculateTotal() const`
- **public function:** `double calculateOutstandingValue() const`
- **public function:** `bool isFullyReceived() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getSupplierId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `PurchaseOrderStatus getStatus() const`
- **public function:** `const std::vector< PurchaseOrderItem > & getItems() const`
- **private function:** `PurchaseOrderItem & findMutableItem(const std::string &ingredientId)`

### `PurchaseOrderItem` (class)

- **private field:** `std::string ingredientId`
- **private field:** `std::string productName`
- **private field:** `std::string unit`
- **private field:** `double orderedQuantity`
- **private field:** `double receivedQuantity`
- **private field:** `double unitPrice`
- **public function:** `PurchaseOrderItem(const SupplierProduct &product, double quantity)`
- **public function:** `void receive(double quantity)`
- **public function:** `double getOutstandingQuantity() const`
- **public function:** `double calculateSubtotal() const`
- **public function:** `const std::string & getIngredientId() const`
- **public function:** `const std::string & getProductName() const`
- **public function:** `const std::string & getUnit() const`
- **public function:** `double getOrderedQuantity() const`
- **public function:** `double getReceivedQuantity() const`
- **public function:** `double getUnitPrice() const`

### `Recipe` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::vector< RecipeItem > items`
- **public function:** `Recipe(const std::string &name)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void addItem(const RecipeItem &item)`
- **public function:** `void removeItem(const std::string &ingredientId)`
- **public function:** `void updateItem(const std::string &ingredientId, double quantity)`
- **public function:** `bool containsIngredient(const std::string &ingredientId) const`
- **public function:** `double calculateCost(const std::vector< Ingredient > &ingredients) const`
- **public function:** `bool hasAllergen(const std::string &allergenId, const std::vector< Ingredient > &ingredients) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::vector< RecipeItem > & getItems() const`

### `RecipeItem` (class)

- **private field:** `std::string ingredientId`
- **private field:** `double quantity`
- **private field:** `std::string unit`
- **public function:** `RecipeItem(const std::string &ingredientId, double quantity, const std::string &unit)`
- **public function:** `void changeQuantity(double quantity)`
- **public function:** `void changeUnit(const std::string &unit)`
- **public function:** `const std::string & getIngredientId() const`
- **public function:** `double getQuantity() const`
- **public function:** `const std::string & getUnit() const`

### `Refund` (class)

- **private field:** `Payment * payment`
- **private field:** `std::string id`
- **private field:** `std::string paymentId`
- **private field:** `double amount`
- **private field:** `std::string reason`
- **private field:** `std::string rejectionReason`
- **private field:** `RefundStatus status`
- **public function:** `Refund(Payment &payment, double amount, const std::string &reason)`
- **public function:** `void process()`
- **public function:** `void reject(const std::string &reason)`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getPaymentId() const`
- **public function:** `double getAmount() const`
- **public function:** `const std::string & getReason() const`
- **public function:** `const std::string & getRejectionReason() const`
- **public function:** `RefundStatus getStatus() const`

### `RefundExceedsPaymentException` (class)

- **public function:** `RefundExceedsPaymentException(const std::string &message)`

### `Reservation` (class)

- **private field:** `std::string id`
- **private field:** `ReservationParty party`
- **private field:** `std::string date`
- **private field:** `std::string time`
- **private field:** `int durationMinutes`
- **private field:** `ReservationStatus status`
- **private field:** `std::string notes`
- **public function:** `Reservation(const ReservationParty &party, const std::string &date, const std::string &time, int durationMinutes, const std::string &notes="")`
- **public function:** `Reservation(const std::string &id, const ReservationParty &party, const std::string &date, const std::string &time, int durationMinutes, ReservationStatus status, const std::string &notes)`
- **public function:** `void confirm()`
- **public function:** `void cancel()`
- **public function:** `void markSeated()`
- **public function:** `void complete()`
- **public function:** `void markNoShow()`
- **public function:** `void reschedule(const std::string &date, const std::string &time)`
- **public function:** `void updateParty(const ReservationParty &party)`
- **public function:** `void updateNotes(const std::string &notes)`
- **public function:** `bool isActive() const`
- **public function:** `bool isForDate(const std::string &date) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const ReservationParty & getParty() const`
- **public function:** `const std::string & getDate() const`
- **public function:** `const std::string & getTime() const`
- **public function:** `int getDurationMinutes() const`
- **public function:** `ReservationStatus getStatus() const`
- **public function:** `const std::string & getNotes() const`
- **private function:** `void requireStatus(ReservationStatus expected, const std::string &action) const`

### `ReservationEntry` (struct)

- **public field:** `std::string branchId`
- **public field:** `Reservation reservation`

### `ReservationNotFoundException` (class)

- **public function:** `ReservationNotFoundException(const std::string &message)`

### `ReservationParty` (class)

- **private field:** `std::string guestName`
- **private field:** `std::string contactPhone`
- **private field:** `int partySize`
- **private field:** `std::string specialRequests`
- **public function:** `ReservationParty(const std::string &guestName, const std::string &contactPhone, int partySize, const std::string &specialRequests="")`
- **public function:** `void updateGuestName(const std::string &guestName)`
- **public function:** `void updateContactPhone(const std::string &contactPhone)`
- **public function:** `void changePartySize(int partySize)`
- **public function:** `void updateSpecialRequests(const std::string &requests)`
- **public function:** `bool hasSpecialRequests() const`
- **public function:** `const std::string & getGuestName() const`
- **public function:** `const std::string & getContactPhone() const`
- **public function:** `int getPartySize() const`
- **public function:** `const std::string & getSpecialRequests() const`

### `ReservationReport` (class)

- **public function:** `static ReservationSummary generate(const std::vector< Reservation > &reservations, const std::string &date="")`

### `ReservationSummary` (struct)

- **public field:** `std::size_t total = = 0`
- **public field:** `std::size_t pending = = 0`
- **public field:** `std::size_t confirmed = = 0`
- **public field:** `std::size_t seated = = 0`
- **public field:** `std::size_t completed = = 0`
- **public field:** `std::size_t cancelled = = 0`
- **public field:** `std::size_t noShows = = 0`
- **public field:** `std::size_t totalGuests = = 0`

### `RestaurantApplication` (class)

- **private field:** `RestaurantCompany company`
- **private field:** `StorageService storage`
- **private field:** `std::vector< ReservationEntry > reservations`
- **public function:** `RestaurantApplication(const std::filesystem::path &storagePath, const std::string &companyName, const std::string &legalName, const std::string &taxIdentifier)`
- **public function:** `const RestaurantCompany & getCompany() const`
- **public function:** `void addBranch(const RestaurantBranch &branch)`
- **public function:** `std::string addReservation(const std::string &branchId, const ReservationParty &party, const std::string &date, const std::string &time, int durationMinutes, const std::string &notes="")`
- **public function:** `Reservation & findReservation(const std::string &reservationId)`
- **public function:** `const Reservation & findReservation(const std::string &reservationId) const`
- **public function:** `const std::vector< ReservationEntry > & getReservations() const`
- **public function:** `std::vector< ReservationEntry > findReservationsForDate(const std::string &date) const`
- **public function:** `void save() const`
- **public function:** `void reload()`
- **private function:** `std::vector< StoredRecord > createRecords() const`
- **private function:** `void restoreRecords(const std::vector< StoredRecord > &records)`

### `RestaurantBranch` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `Address address`
- **private field:** `ContactInformation contact`
- **private field:** `int capacity`
- **private field:** `BranchStatus status`
- **public function:** `RestaurantBranch(const std::string &name, const Address &address, const ContactInformation &contact, int capacity)`
- **public function:** `RestaurantBranch(const std::string &id, const std::string &name, const Address &address, const ContactInformation &contact, int capacity, BranchStatus status)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateAddress(const Address &address)`
- **public function:** `void updateContact(const ContactInformation &contact)`
- **public function:** `void changeStatus(BranchStatus status)`
- **public function:** `void setCapacity(int capacity)`
- **public function:** `bool canAccommodate(int guests) const`
- **public function:** `bool isOperational() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const Address & getAddress() const`
- **public function:** `const ContactInformation & getContact() const`
- **public function:** `int getCapacity() const`
- **public function:** `BranchStatus getStatus() const`

### `RestaurantCompany` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string legalName`
- **private field:** `std::string taxIdentifier`
- **private field:** `CompanySettings settings`
- **private field:** `std::vector< RestaurantBranch > branches`
- **public function:** `RestaurantCompany(const std::string &name, const std::string &legalName, const std::string &taxIdentifier)`
- **public function:** `RestaurantCompany(const std::string &id, const std::string &name, const std::string &legalName, const std::string &taxIdentifier)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateLegalName(const std::string &legalName)`
- **public function:** `void updateTaxIdentifier(const std::string &taxIdentifier)`
- **public function:** `void addBranch(const RestaurantBranch &branch)`
- **public function:** `bool removeBranch(const std::string &branchId)`
- **public function:** `RestaurantBranch & findBranch(const std::string &branchId)`
- **public function:** `const RestaurantBranch & findBranch(const std::string &branchId) const`
- **public function:** `std::size_t getBranchCount() const`
- **public function:** `std::size_t getActiveBranchCount() const`
- **public function:** `bool hasBranch(const std::string &branchId) const`
- **public function:** `CompanySettings & getSettings()`
- **public function:** `const CompanySettings & getSettings() const`
- **public function:** `const std::vector< RestaurantBranch > & getBranches() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getLegalName() const`
- **public function:** `const std::string & getTaxIdentifier() const`

### `RestaurantException` (class)

- **public function:** `RestaurantException(const std::string &message)`

### `SeatingAssignment` (class)

- **private field:** `std::string id`
- **private field:** `std::string reservationId`
- **private field:** `std::string tableId`
- **private field:** `int guestCount`
- **private field:** `std::string assignedAt`
- **public function:** `SeatingAssignment(const std::string &reservationId, const std::string &tableId, int guestCount, const std::string &assignedAt)`
- **public function:** `void changeTable(const std::string &tableId)`
- **public function:** `void updateGuestCount(int guestCount)`
- **public function:** `void updateAssignmentTime(const std::string &assignedAt)`
- **public function:** `bool isForReservation(const std::string &reservationId) const`
- **public function:** `bool isForTable(const std::string &tableId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getReservationId() const`
- **public function:** `const std::string & getTableId() const`
- **public function:** `int getGuestCount() const`
- **public function:** `const std::string & getAssignedAt() const`

### `ShiftSchedule` (class)

- **private field:** `std::vector< WorkShift > shifts`
- **public function:** `void addShift(const WorkShift &shift)`
- **public function:** `void cancelShift(const std::string &shiftId)`
- **public function:** `void startShift(const std::string &shiftId)`
- **public function:** `void completeShift(const std::string &shiftId)`
- **public function:** `const WorkShift & findShift(const std::string &shiftId) const`
- **public function:** `std::vector< WorkShift > findEmployeeShifts(const std::string &employeeId, const std::string &date) const`
- **public function:** `double calculateEmployeeHours(const std::string &employeeId, const std::string &date) const`
- **public function:** `std::size_t getShiftCount() const`
- **public function:** `const std::vector< WorkShift > & getShifts() const`
- **private function:** `WorkShift & findMutableShift(const std::string &shiftId)`

### `StaffRole` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string description`
- **private field:** `std::vector< std::string > permissions`
- **public function:** `StaffRole(const std::string &name, const std::string &description)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateDescription(const std::string &description)`
- **public function:** `void addPermission(const std::string &permission)`
- **public function:** `void removePermission(const std::string &permission)`
- **public function:** `bool hasPermission(const std::string &permission) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getDescription() const`
- **public function:** `const std::vector< std::string > & getPermissions() const`

### `StockMovement` (class)

- **private field:** `std::string id`
- **private field:** `std::string ingredientId`
- **private field:** `StockMovementType type`
- **private field:** `double quantity`
- **private field:** `std::string note`
- **public function:** `StockMovement(const std::string &ingredientId, StockMovementType type, double quantity, const std::string &note)`
- **public function:** `void apply(Ingredient &ingredient) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getIngredientId() const`
- **public function:** `StockMovementType getType() const`
- **public function:** `double getQuantity() const`
- **public function:** `const std::string & getNote() const`

### `StorageException` (class)

- **public function:** `StorageException(const std::string &message)`

### `StorageService` (class)

- **private field:** `std::filesystem::path filePath`
- **public function:** `StorageService(const std::filesystem::path &filePath)`
- **public function:** `void save(const std::vector< StoredRecord > &records) const`
- **public function:** `std::vector< StoredRecord > load() const`
- **public function:** `bool fileExists() const`
- **public function:** `const std::filesystem::path & getFilePath() const`
- **private function:** `static std::string encode(const std::string &value)`
- **private function:** `static std::string decode(const std::string &value)`

### `StoredRecord` (struct)

- **public field:** `std::string entityType`
- **public field:** `std::string id`
- **public field:** `std::vector< std::pair< std::string, std::string > > fields`
- **public function:** `bool hasField(const std::string &name) const`
- **public function:** `std::string getField(const std::string &name) const`
- **public function:** `void setField(const std::string &name, const std::string &value)`

### `Supplier` (class)

- **private field:** `std::string id`
- **private field:** `std::string name`
- **private field:** `std::string phone`
- **private field:** `std::string email`
- **private field:** `std::vector< SupplierProduct > products`
- **public function:** `Supplier(const std::string &name, const std::string &phone, const std::string &email)`
- **public function:** `void rename(const std::string &name)`
- **public function:** `void updateContact(const std::string &phone, const std::string &email)`
- **public function:** `void addProduct(const SupplierProduct &product)`
- **public function:** `void removeProduct(const std::string &productId)`
- **public function:** `const SupplierProduct & findProduct(const std::string &productId) const`
- **public function:** `bool suppliesIngredient(const std::string &ingredientId) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getName() const`
- **public function:** `const std::string & getPhone() const`
- **public function:** `const std::string & getEmail() const`
- **public function:** `const std::vector< SupplierProduct > & getProducts() const`

### `SupplierNotFoundException` (class)

- **public function:** `SupplierNotFoundException(const std::string &message)`

### `SupplierProduct` (class)

- **private field:** `std::string id`
- **private field:** `std::string ingredientId`
- **private field:** `std::string productName`
- **private field:** `std::string unit`
- **private field:** `double unitPrice`
- **private field:** `double minimumOrderQuantity`
- **public function:** `SupplierProduct(const std::string &ingredientId, const std::string &productName, const std::string &unit, double unitPrice, double minimumOrderQuantity)`
- **public function:** `void updatePrice(double unitPrice)`
- **public function:** `void updateMinimumOrderQuantity(double quantity)`
- **public function:** `double calculateCost(double quantity) const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getIngredientId() const`
- **public function:** `const std::string & getProductName() const`
- **public function:** `const std::string & getUnit() const`
- **public function:** `double getUnitPrice() const`
- **public function:** `double getMinimumOrderQuantity() const`

### `TableNotAvailableException` (class)

- **public function:** `TableNotAvailableException(const std::string &message)`

### `ValidationIssue` (struct)

- **public field:** `std::string field`
- **public field:** `std::string message`

### `ValidationResult` (class)

- **private field:** `std::vector< ValidationIssue > issues`
- **public function:** `void addIssue(const std::string &field, const std::string &message)`
- **public function:** `bool isValid() const`
- **public function:** `const std::vector< ValidationIssue > & getIssues() const`
- **public function:** `std::string getSummary() const`

### `ValidationService` (class)

- **public function:** `static bool isNotEmpty(const std::string &value)`
- **public function:** `static bool isPositive(double value)`
- **public function:** `static bool isValidEmail(const std::string &email)`
- **public function:** `static bool isValidPhone(const std::string &phone)`
- **public function:** `static ValidationResult validateRequired(const std::vector< std::pair< std::string, std::string > > &fields)`

### `WorkforceReport` (class)

- **public function:** `static WorkforceSummary generate(const std::string &employeeId, const std::vector< WorkShift > &shifts, const std::vector< AttendanceRecord > &attendance, const std::string &date="")`

### `WorkforceSummary` (struct)

- **public field:** `std::string employeeId`
- **public field:** `std::size_t totalShifts = = 0`
- **public field:** `std::size_t completedShifts = = 0`
- **public field:** `std::size_t attendanceRecords = = 0`
- **public field:** `std::size_t lateArrivals = = 0`
- **public field:** `double scheduledHours = = 0.0`
- **public field:** `double workedHours = = 0.0`

### `WorkShift` (class)

- **private field:** `std::string id`
- **private field:** `std::string employeeId`
- **private field:** `std::string branchId`
- **private field:** `std::string date`
- **private field:** `std::string startTime`
- **private field:** `std::string endTime`
- **private field:** `int breakMinutes`
- **private field:** `ShiftStatus status`
- **public function:** `WorkShift(const Employee &employee, const std::string &date, const std::string &startTime, const std::string &endTime, int breakMinutes)`
- **public function:** `void updateTimes(const std::string &startTime, const std::string &endTime, int breakMinutes)`
- **public function:** `void start()`
- **public function:** `void complete()`
- **public function:** `void cancel()`
- **public function:** `bool overlaps(const WorkShift &other) const`
- **public function:** `double calculateHours() const`
- **public function:** `const std::string & getId() const`
- **public function:** `const std::string & getEmployeeId() const`
- **public function:** `const std::string & getBranchId() const`
- **public function:** `const std::string & getDate() const`
- **public function:** `const std::string & getStartTime() const`
- **public function:** `const std::string & getEndTime() const`
- **public function:** `int getBreakMinutes() const`
- **public function:** `ShiftStatus getStatus() const`
- **private function:** `static int toMinutes(const std::string &time)`
- **private function:** `static void validateTimes(const std::string &startTime, const std::string &endTime, int breakMinutes)`
