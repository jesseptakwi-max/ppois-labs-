# Test Plan — Restaurant Management System

## 1. Testing Approach

The project uses Catch2 version 3 for automated C++ tests and CTest to discover and execute the test cases.

Testing is organised around domain entities, application behaviour, reporting, validation, and persistence.

## 2. Test Organisation

The current test suite contains the following files:

| Test file | Main testing area |
|---|---|
| `foundation_tests.cpp` | Foundation entities and shared functionality |
| `restaurant_entities_tests.cpp` | Restaurant company and branch entities |
| `dining_entities_tests.cpp` | Dining areas and tables |
| `customer_order_entities_tests.cpp` | Customers, loyalty, discounts, and orders |
| `menu_entities_tests.cpp` | Menu, dishes, recipes, and ingredients |
| `staff_entities_tests.cpp` | Employees, roles, shifts, and attendance |
| `operations_entities_tests.cpp` | Kitchen, stock, suppliers, and purchasing |
| `financial_entities_tests.cpp` | Payments, invoices, refunds, and expenses |
| `reporting_services_tests.cpp` | Reporting calculations |
| `storage_service_tests.cpp` | Record storage and retrieval |
| `restaurant_application_tests.cpp` | Application-level workflows |

## 3. Main Test Areas

### Entity tests

Verify:
- Object construction and initial state.
- Getters and setters.
- Valid and invalid state changes.
- Domain constraints.
- Relationships between related entities.
- Exception handling for invalid operations.

### Validation tests

Verify:
- Required field validation.
- Positive numeric values.
- Email and phone validation.
- Date and time validation.
- Validation issue collection and summaries.

### Reporting tests

Verify the calculation of:
- Financial summaries.
- Branch performance.
- Reservation statistics.
- Inventory movements.
- Workforce summaries.

### Persistence tests

Verify:
- Saving records.
- Loading records.
- Record field encoding and decoding.
- File handling and error conditions.
- Application data restoration.

### Application tests

Verify:
- Branch management.
- Reservation creation and lookup.
- Date-based reservation searching.
- Reservation status changes.
- Saving and reloading application data.

## 4. Build and Test Commands

Run from the repository root:

```bash
cmake -S lab3 -B lab3/build
cmake --build lab3/build
ctest --test-dir lab3/build --output-on-failure
```

## 5. Current Test Result

The latest confirmed test run completed successfully:

- Tests passed: 171.
- Tests failed: 0.
- Result: 100% passed.

This result refers to the test run previously executed. Run the commands above again after changes to confirm the current state.

## 6. Quality Gates

Before considering the project ready for submission:

1. Configure and build successfully.
2. Run the full CTest suite.
3. Resolve compiler warnings where practical.
4. Check formatting and whitespace errors with `git diff --check`.
5. Generate and inspect Doxygen documentation.
6. Verify that generated files and runtime data are excluded from version control.
7. Run the application and manually verify the available CLI workflows.

## 7. Testing Limitations

Passing automated tests does not guarantee that every possible scenario has been tested.

The current CLI exposes branch and reservation workflows. Other domain areas should be assessed through their automated tests and source implementation; their presence does not establish that complete end-to-end user workflows exist.

Additional integration tests and manual testing can be added as the interactive functionality expands.