# Test Plan — Restaurant Management System

## Entity tests
- Validate required names, identifiers and values.
- Validate table capacity and availability.
- Validate reservation date, party size and seating rules.
- Validate dish prices, recipe quantities and ingredient data.
- Validate order state transitions.
- Validate stock quantities and stock movement rules.
- Validate shift times and attendance records.
- Validate payment and refund amounts.

## Service tests
- Create and manage branches and dining areas.
- Reserve, confirm, cancel and seat reservations.
- Create menus and manage dishes.
- Create customer orders and calculate totals.
- Apply valid and invalid discounts.
- Submit orders and create kitchen tickets.
- Advance preparation stages.
- Receive supplier goods and update stock.
- Reject stock consumption that would create negative inventory.
- Schedule employees and record attendance.
- Record payments and reject excessive refunds.
- Generate sales and inventory reports.

## Persistence tests
- Serialize and parse valid data.
- Reject malformed records.
- Save and load complete application data.
- Handle missing and inaccessible files.
- Preserve data when a save operation fails.
- Validate references after loading.

## Quality gates
- All tests run through CTest from the console.
- Line coverage exceeds 90% for the measured domain source.
- clang-tidy runs on project source files.
- CLI is excluded from domain coverage only when the coverage report
  explicitly documents that exclusion.
