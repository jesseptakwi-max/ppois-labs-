# Restaurant Management System — Project Specification

## 1. Purpose

A C++17 console application for managing a restaurant company with one or
more branches. It supports restaurant operations, menu management, customers,
orders, kitchen workflows, inventory, suppliers, employees, payments and
reports.

The application manages restaurant information and transactions. It does
not process real card payments, connect to delivery platforms or control
physical kitchen equipment.

## 2. Main requirements

- Manage restaurant branches and their dining areas.
- Manage tables, reservations and seating.
- Manage menu categories, dishes, recipes, ingredients and allergens.
- Register customers and manage loyalty accounts.
- Create and process dine-in, takeaway and delivery orders.
- Calculate order totals, discounts, taxes and payment balances.
- Send orders through kitchen preparation stages.
- Manage suppliers, stock levels, stock movements and purchase orders.
- Manage employees, job roles, shifts and attendance.
- Record payments, invoices and expenses.
- Generate operational and financial reports.
- Validate data and relationships.
- Save and load data using structured local text-file storage.
- Provide a console menu independent of the domain implementation.

## 3. Domain rules

1. Every branch belongs to a restaurant company.
2. A table belongs to a dining area, which belongs to a branch.
3. A reservation must refer to a valid branch and customer.
4. A reservation cannot be confirmed for an unavailable table.
5. An order belongs to a branch and has a customer when required by its
   order type.
6. An order contains one or more order items.
7. An order item refers to a menu dish and stores the ordered quantity and
   price at the time of ordering.
8. A submitted order cannot be edited as if it were a draft.
9. Kitchen tickets track preparation independently from payment.
10. A dish may require multiple ingredients through its recipe.
11. Stock consumption cannot make available inventory negative.
12. Purchase orders refer to suppliers and contain purchase order items.
13. Employee shifts must have valid start and end times.
14. Payments cannot exceed the outstanding order balance.
15. Refunds cannot exceed the amount previously paid.
16. Discounts must satisfy their configured validity conditions.
17. All monetary calculations use a consistent decimal representation
    (integer minor currency units).
18. Persistent data must be validated when loaded.

## 4. Architectural boundaries

- Entities contain domain state and entity-level rules.
- Services coordinate operations across multiple entities.
- Repositories and storage components handle persistence.
- Exceptions represent invalid operations and domain failures.
- The CLI handles input, output and menu navigation only.
- Tests exercise domain logic, services and persistence independently
  of the interactive CLI.

## 5. Non-functional requirements

- C++17, CMake and Catch2 v3.
- Console build and test commands.
- More than 90% line coverage for the tested domain implementation.
- clang-tidy static analysis.
- Methods should generally remain around 20 lines or fewer.
- Nesting should not exceed three levels.
- Avoid magic numbers, dead code and unnecessary abstractions.
- Keep source lines below approximately 150 characters.
- Use descriptive names and consistent formatting.
- Do not commit build output, generated coverage files or local data.

## 6. Quantitative design targets

| Requirement | Minimum | Design target |
|---|---:|---:|
| Classes | 50 | 60+ |
| Fields | 150 | 200+ |
| Substantive behaviors | 100 | 130+ |
| Associations | 30 | 40+ |
| Custom exceptions | 12 | 15 |

These are planned targets. Final counts must be calculated from implemented
class declarations and substantive method definitions, not this proposal.

## 7. Initial implementation scope

The first implementation will use local structured text-file storage.
It will not require a database server, network service or external payment
provider. The menu will provide practical demonstrations of the core
restaurant workflows.
