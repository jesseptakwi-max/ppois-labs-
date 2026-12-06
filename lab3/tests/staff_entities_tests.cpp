#include <catch2/catch_test_macros.hpp>

#include "entities/StaffEntities.h"
#include "exceptions/RestaurantExceptions.h"

TEST_CASE("Employees validate and update their details") {
    Employee employee("Alex Smith", "alex@example.com", "+1234567890",
                      "BR-001");
    REQUIRE(employee.isActive());
    REQUIRE(employee.getName() == "Alex Smith");
    employee.updateName("Alex Brown");
    employee.updateContact("brown@example.com", "+1234567891");
    employee.transferToBranch("BR-002");
    REQUIRE(employee.getName() == "Alex Brown");
    REQUIRE(employee.getBranchId() == "BR-002");
    REQUIRE(employee.getEmail() == "brown@example.com");
    REQUIRE_THROWS_AS(employee.updateName(""), InvalidRestaurantDataException);
}

TEST_CASE("Employees reject invalid contact information") {
    REQUIRE_THROWS_AS(
        Employee("Alex", "not-an-email", "+1234567890", "BR-001"),
        InvalidRestaurantDataException);
}

TEST_CASE("Inactive employees cannot be assigned shifts") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    employee.setActive(false);
    REQUIRE_THROWS_AS(
        WorkShift(employee, "2026-12-10", "09:00", "17:00", 30),
        InvalidShiftException);
}

TEST_CASE("Staff roles manage permissions") {
    StaffRole role("Manager", "Restaurant manager");
    role.addPermission("manage-orders");
    role.addPermission("manage-staff");
    REQUIRE(role.hasPermission("manage-orders"));
    REQUIRE(role.getPermissions().size() == 2);
    role.removePermission("manage-orders");
    REQUIRE_FALSE(role.hasPermission("manage-orders"));
    REQUIRE_THROWS_AS(role.addPermission(""),
                      InvalidRestaurantDataException);
    REQUIRE_THROWS_AS(role.removePermission("missing"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Employee role assignments can be revoked") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    StaffRole role("Cashier", "Handles customer payments");
    role.addPermission("process-payment");
    EmployeeRole assignment(employee, role, "2026-12-01");

    REQUIRE(assignment.belongsTo(employee.getId()));
    REQUIRE(assignment.isActive());
    REQUIRE(assignment.grantsPermission("process-payment", role));
    assignment.revoke();
    REQUIRE_FALSE(assignment.isActive());
    REQUIRE_FALSE(assignment.grantsPermission("process-payment", role));
}

TEST_CASE("Employee role assignment validates date and employee status") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    StaffRole role("Chef", "Prepares food");
    REQUIRE_THROWS_AS(EmployeeRole(employee, role, "invalid"),
                      InvalidRestaurantDataException);
    employee.setActive(false);
    REQUIRE_THROWS_AS(EmployeeRole(employee, role, "2026-12-01"),
                      InvalidRestaurantDataException);
}

TEST_CASE("Work shifts calculate duration after breaks") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:30", 30);
    REQUIRE(shift.calculateHours() == 8.0);
    REQUIRE(shift.getStatus() == ShiftStatus::Scheduled);
}

TEST_CASE("Work shifts reject invalid dates times and breaks") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    REQUIRE_THROWS_AS(
        WorkShift(employee, "2026-02-30", "09:00", "17:00", 30),
        InvalidShiftException);
    REQUIRE_THROWS_AS(
        WorkShift(employee, "2026-12-10", "17:00", "09:00", 30),
        InvalidShiftException);
    REQUIRE_THROWS_AS(
        WorkShift(employee, "2026-12-10", "09:00", "17:00", 480),
        InvalidShiftException);
}

TEST_CASE("Work shifts can update times before starting") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    shift.updateTimes("10:00", "18:00", 60);
    REQUIRE(shift.getStartTime() == "10:00");
    REQUIRE(shift.calculateHours() == 7.0);
    shift.start();
    REQUIRE_THROWS_AS(shift.updateTimes("11:00", "19:00", 30),
                      InvalidShiftException);
}

TEST_CASE("Work shifts follow their lifecycle") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    shift.start();
    REQUIRE(shift.getStatus() == ShiftStatus::InProgress);
    shift.complete();
    REQUIRE(shift.getStatus() == ShiftStatus::Completed);
    REQUIRE_THROWS_AS(shift.start(), InvalidShiftException);
}

TEST_CASE("Scheduled shifts can be cancelled") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    shift.cancel();
    REQUIRE(shift.getStatus() == ShiftStatus::Cancelled);
    REQUIRE_THROWS_AS(shift.cancel(), InvalidShiftException);
}

TEST_CASE("Shift overlap detection checks employee and date") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    Employee other("Sam", "sam@example.com", "+1234567891", "BR-001");
    WorkShift first(employee, "2026-12-10", "09:00", "15:00", 30);
    WorkShift overlapping(employee, "2026-12-10", "14:00", "18:00", 30);
    WorkShift separate(employee, "2026-12-10", "15:00", "20:00", 30);
    WorkShift otherEmployee(other, "2026-12-10", "09:00", "15:00", 30);
    WorkShift otherDate(employee, "2026-12-11", "09:00", "15:00", 30);

    REQUIRE(first.overlaps(overlapping));
    REQUIRE_FALSE(first.overlaps(separate));
    REQUIRE_FALSE(first.overlaps(otherEmployee));
    REQUIRE_FALSE(first.overlaps(otherDate));
}

TEST_CASE("Shift schedule rejects overlapping shifts") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift first(employee, "2026-12-10", "09:00", "15:00", 30);
    WorkShift overlapping(employee, "2026-12-10", "14:00", "18:00", 30);
    ShiftSchedule schedule;
    schedule.addShift(first);
    REQUIRE_THROWS_AS(schedule.addShift(overlapping), InvalidShiftException);
    REQUIRE(schedule.getShiftCount() == 1);
}

TEST_CASE("Shift schedule finds shifts and calculates employee hours") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift first(employee, "2026-12-10", "09:00", "13:00", 30);
    WorkShift second(employee, "2026-12-10", "14:00", "18:00", 30);
    ShiftSchedule schedule;
    schedule.addShift(first);
    schedule.addShift(second);

    REQUIRE(schedule.findShift(first.getId()).getId() == first.getId());
    REQUIRE(schedule.findEmployeeShifts(employee.getId(),
                                        "2026-12-10").size() == 2);
    REQUIRE(schedule.calculateEmployeeHours(employee.getId(),
                                            "2026-12-10") == 7.0);
    REQUIRE_THROWS_AS(schedule.findShift("missing"),
                      EmployeeNotFoundException);
}

TEST_CASE("Shift schedule manages shift lifecycle") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    ShiftSchedule schedule;
    schedule.addShift(shift);
    schedule.startShift(shift.getId());
    REQUIRE(schedule.findShift(shift.getId()).getStatus() ==
            ShiftStatus::InProgress);
    schedule.completeShift(shift.getId());
    REQUIRE(schedule.findShift(shift.getId()).getStatus() ==
            ShiftStatus::Completed);
}

TEST_CASE("Cancelled shifts do not cause schedule conflicts") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift first(employee, "2026-12-10", "09:00", "15:00", 30);
    WorkShift second(employee, "2026-12-10", "10:00", "16:00", 30);
    ShiftSchedule schedule;
    schedule.addShift(first);
    schedule.cancelShift(first.getId());
    REQUIRE_NOTHROW(schedule.addShift(second));
    REQUIRE(schedule.getShiftCount() == 2);
}

TEST_CASE("Attendance records track clock in and clock out") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    AttendanceRecord attendance(shift);

    attendance.clockIn("09:15");
    REQUIRE(attendance.isClockedIn());
    REQUIRE(attendance.isLate());
    attendance.clockOut("17:15");
    REQUIRE(attendance.isClockedOut());
    REQUIRE(attendance.calculateWorkedHours() == 8.0);
    REQUIRE(attendance.getShiftId() == shift.getId());
}

TEST_CASE("Attendance records identify on-time arrival") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    AttendanceRecord attendance(shift);
    attendance.clockIn("09:00");
    REQUIRE_FALSE(attendance.isLate());
}

TEST_CASE("Attendance requires clock in before clock out") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    AttendanceRecord attendance(shift);
    REQUIRE_THROWS_AS(attendance.clockOut("17:00"), InvalidShiftException);
    attendance.clockIn("09:00");
    REQUIRE_THROWS_AS(attendance.clockOut("08:00"), InvalidShiftException);
    attendance.clockOut("17:00");
    REQUIRE_THROWS_AS(attendance.clockOut("18:00"), InvalidShiftException);
}

TEST_CASE("Attendance rejects cancelled shifts and incomplete hours") {
    Employee employee("Alex", "alex@example.com", "+1234567890", "BR-001");
    WorkShift shift(employee, "2026-12-10", "09:00", "17:00", 30);
    AttendanceRecord attendance(shift);
    REQUIRE_THROWS_AS(attendance.calculateWorkedHours(),
                      InvalidShiftException);
    shift.cancel();
    REQUIRE_THROWS_AS(AttendanceRecord(shift), InvalidShiftException);
}
