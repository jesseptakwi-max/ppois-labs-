#include <catch2/catch_test_macros.hpp>

#include "services/ReportingServices.h"

TEST_CASE("Financial report calculates revenue refunds and paid expenses") {
    Payment payment("ORD1", "BR1", 100.0, PaymentMethod::Card);
    payment.authorize();
    payment.complete();
    payment.recordRefund(20.0, "Partial refund");

    Expense paid("BR1", "Rent", "Monthly rent", 30.0, "2026-12-01");
    paid.approve();
    paid.markPaid();

    Expense pending("BR1", "Utilities", "Electricity", 15.0, "2026-12-01");

    const FinancialSummary report = FinancialReport::generate(
        {payment}, {paid, pending}
    );

    REQUIRE(report.grossRevenue == 100.0);
    REQUIRE(report.refunds == 20.0);
    REQUIRE(report.netRevenue == 80.0);
    REQUIRE(report.paidExpenses == 30.0);
    REQUIRE(report.netProfit == 50.0);
    REQUIRE(report.successfulPayments == 1);
    REQUIRE(report.pendingExpenses == 1);
}

TEST_CASE("Financial report excludes failed payments") {
    Payment failed("ORD1", "BR1", 50.0, PaymentMethod::Cash);
    failed.fail("Declined");

    const FinancialSummary report = FinancialReport::generate({failed}, {});

    REQUIRE(report.grossRevenue == 0.0);
    REQUIRE(report.failedPayments == 1);
    REQUIRE(report.successfulPayments == 0);
}

TEST_CASE("Financial report filters by branch") {
    Payment first("ORD1", "BR1", 40.0, PaymentMethod::Cash);
    first.authorize();
    first.complete();

    Payment second("ORD2", "BR2", 90.0, PaymentMethod::Cash);
    second.authorize();
    second.complete();

    const FinancialSummary report = FinancialReport::generate(
        {first, second}, {}, "BR1"
    );

    REQUIRE(report.grossRevenue == 40.0);
}

TEST_CASE("Financial report handles empty collections") {
    const FinancialSummary report = FinancialReport::generate({}, {});

    REQUIRE(report.grossRevenue == 0.0);
    REQUIRE(report.netProfit == 0.0);
    REQUIRE(report.successfulPayments == 0);
}

TEST_CASE("Reservation report counts all reservation statuses") {
    ReservationParty party1("Alex", "+12025550101", 2);
    ReservationParty party2("Sam", "+12025550102", 4);
    ReservationParty party3("Taylor", "789", 3);

    Reservation pending(party1, "2026-12-10", "18:00", 90);
    Reservation confirmed(party2, "2026-12-10", "19:00", 90);
    confirmed.confirm();

    Reservation seated(party3, "2026-12-10", "20:00", 90);
    seated.confirm();
    seated.markSeated();

    Reservation cancelled(party1, "2026-12-11", "18:00", 90);
    cancelled.cancel();

    const ReservationSummary report = ReservationReport::generate(
        {pending, confirmed, seated, cancelled}
    );

    REQUIRE(report.total == 4);
    REQUIRE(report.pending == 1);
    REQUIRE(report.confirmed == 1);
    REQUIRE(report.seated == 1);
    REQUIRE(report.cancelled == 1);
    REQUIRE(report.totalGuests == 11);
}

TEST_CASE("Reservation report filters by date") {
    ReservationParty party("Alex", "+12025550101", 2);
    Reservation first(party, "2026-12-10", "18:00", 90);
    Reservation second(party, "2026-12-11", "19:00", 90);

    const ReservationSummary report = ReservationReport::generate(
        {first, second}, "2026-12-10"
    );

    REQUIRE(report.total == 1);
    REQUIRE(report.totalGuests == 2);
}

TEST_CASE("Reservation report returns zero for an empty date") {
    const ReservationSummary report = ReservationReport::generate(
        {}, "2026-12-10"
    );

    REQUIRE(report.total == 0);
    REQUIRE(report.totalGuests == 0);
}

TEST_CASE("Inventory report aggregates movements by ingredient") {
    StockMovement received("ING1", StockMovementType::Received, 50.0, "Delivery");
    StockMovement used("ING1", StockMovementType::Used, 12.0, "Kitchen use");
    StockMovement wasted("ING1", StockMovementType::Wasted, 3.0, "Spoilage");
    StockMovement other("ING2", StockMovementType::Received, 20.0, "Delivery");

    const auto report = InventoryReport::generate(
        {received, used, wasted, other}
    );

    REQUIRE(report.size() == 2);
    REQUIRE(report[0].ingredientId == "ING1");
    REQUIRE(report[0].received == 50.0);
    REQUIRE(report[0].used == 12.0);
    REQUIRE(report[0].wasted == 3.0);
    REQUIRE(report[0].netMovement == 35.0);
    REQUIRE(report[1].ingredientId == "ING2");
    REQUIRE(report[1].netMovement == 20.0);
}

TEST_CASE("Inventory report handles empty movements") {
    REQUIRE(InventoryReport::generate({}).empty());
}

TEST_CASE("Inventory report preserves ingredient insertion order") {
    StockMovement first("ING2", StockMovementType::Received, 4.0, "Delivery");
    StockMovement second("ING1", StockMovementType::Received, 7.0, "Delivery");

    const auto report = InventoryReport::generate({first, second});

    REQUIRE(report.size() == 2);
    REQUIRE(report[0].ingredientId == "ING2");
    REQUIRE(report[1].ingredientId == "ING1");
}

TEST_CASE("Workforce report calculates scheduled and actual hours") {
    Employee employee("Jordan", "jordan@example.com", "+12025550101", "BR1");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 60);
    shift.start();
    shift.complete();

    AttendanceRecord attendance(shift);
    attendance.clockIn("09:00");
    attendance.clockOut("17:00");

    const WorkforceSummary report = WorkforceReport::generate(
        employee.getId(), {shift}, {attendance}
    );

    REQUIRE(report.totalShifts == 1);
    REQUIRE(report.completedShifts == 1);
    REQUIRE(report.attendanceRecords == 1);
    REQUIRE(report.lateArrivals == 0);
    REQUIRE(report.scheduledHours == 7.0);
    REQUIRE(report.workedHours == 8.0);
}

TEST_CASE("Workforce report identifies late arrivals") {
    Employee employee("Morgan", "morgan@example.com", "+12025550101", "BR1");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 60);

    AttendanceRecord attendance(shift);
    attendance.clockIn("09:15");

    const WorkforceSummary report = WorkforceReport::generate(
        employee.getId(), {shift}, {attendance}
    );

    REQUIRE(report.lateArrivals == 1);
    REQUIRE(report.attendanceRecords == 1);
    REQUIRE(report.workedHours == 0.0);
}

TEST_CASE("Workforce report filters shifts by employee") {
    Employee first("Jordan", "jordan@example.com", "+12025550101", "BR1");
    Employee second("Morgan", "morgan@example.com", "+12025550102", "BR1");

    WorkShift firstShift(first, "2026-12-10", "09:00", "17:00", 60);
    WorkShift secondShift(second, "2026-12-10", "09:00", "17:00", 60);

    const WorkforceSummary report = WorkforceReport::generate(
        first.getId(), {firstShift, secondShift}, {}
    );

    REQUIRE(report.totalShifts == 1);
    REQUIRE(report.scheduledHours == 7.0);
}

TEST_CASE("Workforce report filters shifts by date") {
    Employee employee("Jordan", "jordan@example.com", "+12025550101", "BR1");
    WorkShift first(employee, "2026-12-10", "09:00", "17:00", 60);
    WorkShift second(employee, "2026-12-11", "09:00", "17:00", 60);

    const WorkforceSummary report = WorkforceReport::generate(
        employee.getId(), {first, second}, {}, "2026-12-10"
    );

    REQUIRE(report.totalShifts == 1);
}

TEST_CASE("Workforce report excludes cancelled shifts") {
    Employee employee("Jordan", "jordan@example.com", "+12025550101", "BR1");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 60);
    shift.cancel();

    const WorkforceSummary report = WorkforceReport::generate(
        employee.getId(), {shift}, {}
    );

    REQUIRE(report.totalShifts == 0);
    REQUIRE(report.scheduledHours == 0.0);
}

TEST_CASE("Branch report aggregates branch-specific performance") {
    Employee employee("Jordan", "jordan@example.com", "+12025550101", "BR1");
    Employee inactive("Morgan", "morgan@example.com", "+12025550102", "BR1");
    inactive.setActive(false);

    Payment payment("ORD1", "BR1", 100.0, PaymentMethod::Cash);
    payment.authorize();
    payment.complete();
    payment.recordRefund(10.0, "Adjustment");

    Expense expense("BR1", "Rent", "Rent", 20.0, "2026-12-01");
    expense.approve();
    expense.markPaid();

    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 60);

    const auto report = BranchPerformanceReport::generate(
        "BR1", {}, {payment}, {expense}, {employee, inactive}, {shift}
    );

    REQUIRE(report.branchId == "BR1");
    REQUIRE(report.revenue == 100.0);
    REQUIRE(report.refunds == 10.0);
    REQUIRE(report.expenses == 20.0);
    REQUIRE(report.netProfit == 70.0);
    REQUIRE(report.activeEmployees == 1);
    REQUIRE(report.scheduledHours == 7.0);
}

TEST_CASE("Branch report excludes records belonging to other branches") {
    Payment payment("ORD1", "BR2", 100.0, PaymentMethod::Cash);
    payment.authorize();
    payment.complete();

    const auto report = BranchPerformanceReport::generate(
        "BR1", {}, {payment}, {}, {}, {}
    );

    REQUIRE(report.revenue == 0.0);
    REQUIRE(report.netProfit == 0.0);
}

TEST_CASE("Branch report counts orders and completed orders") {
    Recipe recipe("Report recipe");
    MenuDish dish("Soup", "Soup", "CAT1", 10.0, recipe);

    Order completed("CUS1", "BR1");
    completed.addItem(dish, 1);
    completed.confirm();
    completed.startPreparation();
    completed.markReady();
    completed.complete();

    Order pending("CUS2", "BR1");
    pending.addItem(dish, 1);

    Order otherBranch("CUS3", "BR2");
    otherBranch.addItem(dish, 1);

    const auto report = BranchPerformanceReport::generate(
        "BR1", {completed, pending, otherBranch}, {}, {}, {}, {}
    );

    REQUIRE(report.totalOrders == 2);
    REQUIRE(report.completedOrders == 1);
}

TEST_CASE("Branch report excludes cancelled shifts from scheduled hours") {
    Employee employee("Jordan", "jordan@example.com", "+12025550101", "BR1");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 60);
    shift.cancel();

    const auto report = BranchPerformanceReport::generate(
        "BR1", {}, {}, {}, {employee}, {shift}
    );

    REQUIRE(report.scheduledHours == 0.0);
}

TEST_CASE("Workforce report handles empty data") {
    const auto report = WorkforceReport::generate("EMP1", {}, {});

    REQUIRE(report.totalShifts == 0);
    REQUIRE(report.workedHours == 0.0);
    REQUIRE(report.lateArrivals == 0);
}
