# Restaurant Management System — Project Specification

## 1. Purpose

The Restaurant Management System is a C++17 software project designed to model the main entities and operations of a restaurant business.

It provides a domain model covering restaurant branches, reservations, dining, customers, orders, menus, kitchen operations, suppliers, inventory, employees, and financial transactions.

The current interactive application focuses on branch and reservation management, while the wider codebase contains additional domain models and reporting components.

## 2. Functional Requirements

### 2.1 Restaurant and branch management

The system models a restaurant company and its branches.

The current CLI supports:
- Adding a restaurant branch.
- Listing registered branches.

### 2.2 Reservation management

The system models reservations, reservation parties, statuses, and branch associations.

The current CLI supports:
- Creating reservations for an existing branch.
- Listing reservations.
- Searching reservations by date.
- Updating reservation status.

### 2.3 Other domain areas

The codebase also contains entities for:
- Dining areas and tables.
- Customers, loyalty accounts, discounts, and orders.
- Menus, dishes, ingredients, recipes, and allergens.
- Kitchen preparation and stock movements.
- Suppliers, purchase orders, and goods receipts.
- Employees, staff roles, shifts, and attendance.
- Payments, invoices, refunds, and expenses.

These are implemented domain models. Their presence does not imply that every operation is available through the interactive CLI.

### 2.4 Reporting

Reporting components calculate:
- Financial summaries.
- Branch performance summaries.
- Reservation statistics.
- Inventory movement summaries.
- Workforce summaries.

## 3. Domain and Validation Rules

The system uses validation and domain-specific exceptions to help protect data integrity.

Examples include:
- Required values must not be empty.
- Numeric values that represent quantities or amounts must satisfy relevant positive-value constraints.
- Dates and times are validated using shared utility functions.
- Reservation statuses use a defined enumeration.
- Payment, invoice, refund, expense, and shift states use enumerated values.
- Invalid operations can raise specialised exceptions.

Exact rules are implemented in the relevant entity and utility classes.

## 4. Architecture and Technical Requirements

- Language: C++.
- Standard: C++17.
- Build system: CMake.
- Testing framework: Catch2 version 3.
- Test runner: CTest.
- Persistence: structured local text-file storage.
- Application interface: interactive command-line interface.

The application is organised into entity, application, reporting, storage, utility, exception, and test components.

## 5. Non-Functional Requirements

### Maintainability

Related classes and responsibilities are separated into headers and source files.

### Reliability

Validation, domain-specific exceptions, and automated tests help detect invalid data and unexpected conditions.

### Portability

The project uses standard C++17 and CMake to support compatible development environments.

### Testability

Core functionality is separated from interactive input so that automated tests can exercise application components.

### Data persistence

Application data can be saved locally and restored when the application starts.

## 6. Current Implementation Status

The following capabilities are available in the current interactive CLI:

| Capability | Status |
|---|---|
| Add restaurant branch | Implemented |
| List restaurant branches | Implemented |
| Create reservation | Implemented |
| List reservations | Implemented |
| Search reservations by date | Implemented |
| Update reservation status | Implemented |
| Save application data | Implemented |
| Load application data | Implemented |
| Interactive management of every domain entity | Not exposed in current CLI |

The wider domain model and reporting components are documented separately in `CLASS_REFERENCE.md`.

## 7. Quantitative Design Information

The current entity headers declare:
- 46 domain entity classes.
- 16 domain enumerations.

The wider project also includes application, reporting, storage, utility, and exception classes.

The exception hierarchy contains 18 classes, including the common base exception.

These are source declaration counts, not counts of user-facing menu operations.

## 8. Future Development

Potential future extensions include:
- Interactive management of menus, orders, staff, inventory, and finances.
- More comprehensive end-to-end workflows.
- Additional reporting and export options.
- Improved persistence recovery and data integrity mechanisms.
- A graphical user interface.

Future work should be distinguished from functionality currently implemented and tested.