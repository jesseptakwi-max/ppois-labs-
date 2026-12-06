# Architecture — Restaurant Management System

## 1. Overview

The Restaurant Management System is a C++17 application organised around domain entities, an application coordinator, reporting components, file persistence, and shared utilities.

The design uses object-oriented programming, encapsulation, composition, inheritance for custom exceptions, and standard C++ containers.

## 2. Main Components

### Application

`RestaurantApplication` coordinates the main application workflow. It manages the restaurant company, branches, reservations, date-based reservation searches, and saving and reloading application data.

`ReservationEntry` associates a reservation with its branch identifier.

### Domain entities

The `entities` directory contains the business objects for restaurant branches, reservations, dining areas, tables, customers, orders, menus, ingredients, employees, shifts, kitchen operations, suppliers, stock movements, payments, invoices, refunds, and expenses.

Entities encapsulate their data and expose operations through public interfaces.

### Reporting

`ReportingServices.h` defines five reporting components:

- `FinancialReport`
- `BranchPerformanceReport`
- `ReservationReport`
- `InventoryReport`
- `WorkforceReport`

They calculate summaries from supplied collections of domain objects.

### Storage

`StorageService` handles local file persistence. `StoredRecord` represents an entity using its type, identifier, and named fields.

`RestaurantApplication` converts application data to stored records and restores it after loading.

### Utilities

- `DateTimeUtility` validates dates and times.
- `IDGenerator` generates identifiers.
- `ValidationService` provides reusable validation.
- `ValidationResult` and `ValidationIssue` represent validation outcomes.

### Exceptions

`RestaurantException` is the common base class for specialised application exceptions. These cover invalid data, reservations, branches, orders, stock, employees, payments, and storage.

### Command-line interface

`src/main.cpp` provides the interactive interface. Its current workflows cover branch management and reservations, including creation, listing, date-based searching, status updates, and saving.

Not every domain entity has a corresponding CLI menu.

## 3. Dependency Direction

1. The command-line interface invokes `RestaurantApplication`.
2. The application coordinates domain entities and storage.
3. Domain entities use shared utilities and exceptions where needed.
4. Reporting components calculate summaries from supplied domain data.
5. Storage handles record encoding, decoding, and file operations.

## 4. Persistence

Application data is stored locally in the structured text file `restaurant_data.rdb`.

`StorageService` handles file operations, while `RestaurantApplication` creates and restores stored records.

The runtime data file is excluded from version control.

## 5. Testing

The project uses Catch2 version 3 and CTest. Tests are organised across entity, application, reporting, and storage test files.

Run the tests from the repository root:

```bash
cmake --build lab3/build
ctest --test-dir lab3/build --output-on-failure
```