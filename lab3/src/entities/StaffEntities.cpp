#include "entities/StaffEntities.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "exceptions/RestaurantExceptions.h"
#include "utilities/DateTimeUtility.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

namespace {
void requireText(const std::string& value, const std::string& field) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException(field + " cannot be empty.");
    }
}

void validateContact(const std::string& email, const std::string& phone) {
    if (!ValidationService::isValidEmail(email)) {
        throw InvalidRestaurantDataException("Invalid employee email.");
    }
    if (!ValidationService::isValidPhone(phone)) {
        throw InvalidRestaurantDataException("Invalid employee phone.");
    }
}

int timeInMinutes(const std::string& time) {
    return std::stoi(time.substr(0, 2)) * 60 +
           std::stoi(time.substr(3, 2));
}
}

Employee::Employee(const std::string& name, const std::string& email,
                   const std::string& phone, const std::string& branchId)
    : id(IDGenerator::generate("EMP")), name(name), email(email),
      phone(phone), branchId(branchId), active(true) {
    requireText(name, "Employee name");
    requireText(branchId, "Branch ID");
    validateContact(email, phone);
}

void Employee::updateName(const std::string& value) {
    requireText(value, "Employee name");
    name = value;
}

void Employee::updateContact(const std::string& newEmail,
                             const std::string& newPhone) {
    validateContact(newEmail, newPhone);
    email = newEmail;
    phone = newPhone;
}

void Employee::transferToBranch(const std::string& value) {
    requireText(value, "Branch ID");
    branchId = value;
}

void Employee::setActive(bool value) { active = value; }
const std::string& Employee::getId() const { return id; }
const std::string& Employee::getName() const { return name; }
const std::string& Employee::getEmail() const { return email; }
const std::string& Employee::getPhone() const { return phone; }
const std::string& Employee::getBranchId() const { return branchId; }
bool Employee::isActive() const { return active; }

StaffRole::StaffRole(const std::string& name, const std::string& description)
    : id(IDGenerator::generate("ROLE")), name(name),
      description(description) {
    requireText(name, "Role name");
    requireText(description, "Role description");
}

void StaffRole::rename(const std::string& value) {
    requireText(value, "Role name");
    name = value;
}

void StaffRole::updateDescription(const std::string& value) {
    requireText(value, "Role description");
    description = value;
}

void StaffRole::addPermission(const std::string& permission) {
    requireText(permission, "Permission");
    if (hasPermission(permission)) {
        throw InvalidRestaurantDataException("Permission already exists.");
    }
    permissions.push_back(permission);
}

void StaffRole::removePermission(const std::string& permission) {
    const auto found = std::find(permissions.begin(), permissions.end(),
                                 permission);
    if (found == permissions.end()) {
        throw InvalidRestaurantDataException("Permission was not found.");
    }
    permissions.erase(found);
}

bool StaffRole::hasPermission(const std::string& permission) const {
    return std::find(permissions.begin(), permissions.end(), permission) !=
           permissions.end();
}

const std::string& StaffRole::getId() const { return id; }
const std::string& StaffRole::getName() const { return name; }
const std::string& StaffRole::getDescription() const { return description; }
const std::vector<std::string>& StaffRole::getPermissions() const {
    return permissions;
}

EmployeeRole::EmployeeRole(const Employee& employee, const StaffRole& role,
                           const std::string& assignedDate)
    : id(IDGenerator::generate("ERL")), employeeId(employee.getId()),
      roleId(role.getId()), assignedDate(assignedDate), active(true) {
    if (!employee.isActive()) {
        throw InvalidRestaurantDataException(
            "Inactive employees cannot receive roles.");
    }
    if (!DateTimeUtility::isValidDate(assignedDate)) {
        throw InvalidRestaurantDataException("Invalid role assignment date.");
    }
}

void EmployeeRole::revoke() { active = false; }
bool EmployeeRole::isActive() const { return active; }
bool EmployeeRole::belongsTo(const std::string& value) const {
    return employeeId == value;
}
bool EmployeeRole::grantsPermission(const std::string& permission,
                                    const StaffRole& role) const {
    return active && role.getId() == roleId &&
           role.hasPermission(permission);
}
const std::string& EmployeeRole::getId() const { return id; }
const std::string& EmployeeRole::getEmployeeId() const { return employeeId; }
const std::string& EmployeeRole::getRoleId() const { return roleId; }
const std::string& EmployeeRole::getAssignedDate() const {
    return assignedDate;
}

int WorkShift::toMinutes(const std::string& time) {
    return timeInMinutes(time);
}

void WorkShift::validateTimes(const std::string& start,
                              const std::string& end, int breakMinutes) {
    if (!DateTimeUtility::isValidTime(start) ||
        !DateTimeUtility::isValidTime(end)) {
        throw InvalidShiftException("Shift contains an invalid time.");
    }
    const int duration = toMinutes(end) - toMinutes(start);
    if (duration <= 0 || breakMinutes < 0 || breakMinutes >= duration) {
        throw InvalidShiftException("Shift time range or break is invalid.");
    }
}

WorkShift::WorkShift(const Employee& employee, const std::string& date,
                     const std::string& startTime,
                     const std::string& endTime, int breakMinutes)
    : id(IDGenerator::generate("SHF")), employeeId(employee.getId()),
      branchId(employee.getBranchId()), date(date), startTime(startTime),
      endTime(endTime), breakMinutes(breakMinutes),
      status(ShiftStatus::Scheduled) {
    if (!employee.isActive()) {
        throw InvalidShiftException("Inactive employees cannot be scheduled.");
    }
    if (!DateTimeUtility::isValidDate(date)) {
        throw InvalidShiftException("Shift date is invalid.");
    }
    validateTimes(startTime, endTime, breakMinutes);
}

void WorkShift::updateTimes(const std::string& start,
                            const std::string& end, int breakMinutes) {
    if (status != ShiftStatus::Scheduled) {
        throw InvalidShiftException("Only scheduled shifts can be changed.");
    }
    validateTimes(start, end, breakMinutes);
    startTime = start;
    endTime = end;
    this->breakMinutes = breakMinutes;
}

void WorkShift::start() {
    if (status != ShiftStatus::Scheduled) {
        throw InvalidShiftException("Shift cannot be started in this state.");
    }
    status = ShiftStatus::InProgress;
}

void WorkShift::complete() {
    if (status != ShiftStatus::InProgress) {
        throw InvalidShiftException("Only active shifts can be completed.");
    }
    status = ShiftStatus::Completed;
}

void WorkShift::cancel() {
    if (status != ShiftStatus::Scheduled) {
        throw InvalidShiftException("Only scheduled shifts can be cancelled.");
    }
    status = ShiftStatus::Cancelled;
}

bool WorkShift::overlaps(const WorkShift& other) const {
    if (employeeId != other.employeeId || date != other.date ||
        status == ShiftStatus::Cancelled ||
        other.status == ShiftStatus::Cancelled) {
        return false;
    }
    return toMinutes(startTime) < toMinutes(other.endTime) &&
           toMinutes(other.startTime) < toMinutes(endTime);
}

double WorkShift::calculateHours() const {
    return (toMinutes(endTime) - toMinutes(startTime) - breakMinutes) / 60.0;
}

const std::string& WorkShift::getId() const { return id; }
const std::string& WorkShift::getEmployeeId() const { return employeeId; }
const std::string& WorkShift::getBranchId() const { return branchId; }
const std::string& WorkShift::getDate() const { return date; }
const std::string& WorkShift::getStartTime() const { return startTime; }
const std::string& WorkShift::getEndTime() const { return endTime; }
int WorkShift::getBreakMinutes() const { return breakMinutes; }
ShiftStatus WorkShift::getStatus() const { return status; }

void ShiftSchedule::addShift(const WorkShift& shift) {
    if (std::any_of(shifts.begin(), shifts.end(),
                    [&shift](const WorkShift& existing) {
                        return existing.getId() == shift.getId();
                    })) {
        throw InvalidShiftException("Shift is already in the schedule.");
    }
    for (const auto& existing : shifts) {
        if (existing.overlaps(shift)) {
            throw InvalidShiftException(
                "Employee already has an overlapping shift.");
        }
    }
    shifts.push_back(shift);
}

WorkShift& ShiftSchedule::findMutableShift(const std::string& shiftId) {
    const auto found = std::find_if(
        shifts.begin(), shifts.end(),
        [&shiftId](const WorkShift& shift) {
            return shift.getId() == shiftId;
        });
    if (found == shifts.end()) {
        throw EmployeeNotFoundException("Scheduled shift was not found.");
    }
    return *found;
}

const WorkShift& ShiftSchedule::findShift(const std::string& shiftId) const {
    const auto found = std::find_if(
        shifts.begin(), shifts.end(),
        [&shiftId](const WorkShift& shift) {
            return shift.getId() == shiftId;
        });
    if (found == shifts.end()) {
        throw EmployeeNotFoundException("Scheduled shift was not found.");
    }
    return *found;
}

void ShiftSchedule::cancelShift(const std::string& id) {
    findMutableShift(id).cancel();
}
void ShiftSchedule::startShift(const std::string& id) {
    findMutableShift(id).start();
}
void ShiftSchedule::completeShift(const std::string& id) {
    findMutableShift(id).complete();
}

std::vector<WorkShift> ShiftSchedule::findEmployeeShifts(
    const std::string& employeeId, const std::string& date) const {
    std::vector<WorkShift> result;
    for (const auto& shift : shifts) {
        if (shift.getEmployeeId() == employeeId && shift.getDate() == date) {
            result.push_back(shift);
        }
    }
    return result;
}

double ShiftSchedule::calculateEmployeeHours(
    const std::string& employeeId, const std::string& date) const {
    double total = 0.0;
    for (const auto& shift : shifts) {
        if (shift.getEmployeeId() == employeeId && shift.getDate() == date &&
            shift.getStatus() != ShiftStatus::Cancelled) {
            total += shift.calculateHours();
        }
    }
    return total;
}

std::size_t ShiftSchedule::getShiftCount() const { return shifts.size(); }
const std::vector<WorkShift>& ShiftSchedule::getShifts() const {
    return shifts;
}

int AttendanceRecord::toMinutes(const std::string& time) {
    return timeInMinutes(time);
}

AttendanceRecord::AttendanceRecord(const WorkShift& shift)
    : id(IDGenerator::generate("ATT")), shiftId(shift.getId()),
      employeeId(shift.getEmployeeId()),
      scheduledStart(shift.getStartTime()) {
    if (shift.getStatus() == ShiftStatus::Cancelled) {
        throw InvalidShiftException(
            "Attendance cannot be recorded for a cancelled shift.");
    }
}

void AttendanceRecord::clockIn(const std::string& time) {
    if (!DateTimeUtility::isValidTime(time) || !clockInTime.empty()) {
        throw InvalidShiftException("Invalid or duplicate clock-in.");
    }
    clockInTime = time;
}

void AttendanceRecord::clockOut(const std::string& time) {
    if (!DateTimeUtility::isValidTime(time) || clockInTime.empty() ||
        !clockOutTime.empty() || toMinutes(time) <= toMinutes(clockInTime)) {
        throw InvalidShiftException("Invalid clock-out time.");
    }
    clockOutTime = time;
}

bool AttendanceRecord::isClockedIn() const {
    return !clockInTime.empty();
}
bool AttendanceRecord::isClockedOut() const {
    return !clockOutTime.empty();
}
bool AttendanceRecord::isLate() const {
    return isClockedIn() &&
           toMinutes(clockInTime) > toMinutes(scheduledStart);
}
double AttendanceRecord::calculateWorkedHours() const {
    if (!isClockedOut()) {
        throw InvalidShiftException(
            "Worked hours require both clock-in and clock-out.");
    }
    return (toMinutes(clockOutTime) - toMinutes(clockInTime)) / 60.0;
}
const std::string& AttendanceRecord::getId() const { return id; }
const std::string& AttendanceRecord::getShiftId() const { return shiftId; }
const std::string& AttendanceRecord::getEmployeeId() const {
    return employeeId;
}
const std::string& AttendanceRecord::getClockInTime() const {
    return clockInTime;
}
const std::string& AttendanceRecord::getClockOutTime() const {
    return clockOutTime;
}
