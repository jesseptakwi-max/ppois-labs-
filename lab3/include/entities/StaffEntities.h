#pragma once

#include <string>
#include <vector>

enum class ShiftStatus {
    Scheduled,
    InProgress,
    Completed,
    Cancelled
};

class Employee {
public:
    Employee(const std::string& name, const std::string& email,
             const std::string& phone, const std::string& branchId);

    void updateName(const std::string& name);
    void updateContact(const std::string& email, const std::string& phone);
    void transferToBranch(const std::string& branchId);
    void setActive(bool active);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::string& getPhone() const;
    const std::string& getBranchId() const;
    bool isActive() const;

private:
    std::string id;
    std::string name;
    std::string email;
    std::string phone;
    std::string branchId;
    bool active;
};

class StaffRole {
public:
    StaffRole(const std::string& name, const std::string& description);

    void rename(const std::string& name);
    void updateDescription(const std::string& description);
    void addPermission(const std::string& permission);
    void removePermission(const std::string& permission);
    bool hasPermission(const std::string& permission) const;

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<std::string>& getPermissions() const;

private:
    std::string id;
    std::string name;
    std::string description;
    std::vector<std::string> permissions;
};

class EmployeeRole {
public:
    EmployeeRole(const Employee& employee, const StaffRole& role,
                 const std::string& assignedDate);

    void revoke();
    bool isActive() const;
    bool belongsTo(const std::string& employeeId) const;
    bool grantsPermission(const std::string& permission,
                          const StaffRole& role) const;

    const std::string& getId() const;
    const std::string& getEmployeeId() const;
    const std::string& getRoleId() const;
    const std::string& getAssignedDate() const;

private:
    std::string id;
    std::string employeeId;
    std::string roleId;
    std::string assignedDate;
    bool active;
};

class WorkShift {
public:
    WorkShift(const Employee& employee, const std::string& date,
              const std::string& startTime, const std::string& endTime,
              int breakMinutes);

    void updateTimes(const std::string& startTime,
                     const std::string& endTime, int breakMinutes);
    void start();
    void complete();
    void cancel();

    bool overlaps(const WorkShift& other) const;
    double calculateHours() const;

    const std::string& getId() const;
    const std::string& getEmployeeId() const;
    const std::string& getBranchId() const;
    const std::string& getDate() const;
    const std::string& getStartTime() const;
    const std::string& getEndTime() const;
    int getBreakMinutes() const;
    ShiftStatus getStatus() const;

private:
    std::string id;
    std::string employeeId;
    std::string branchId;
    std::string date;
    std::string startTime;
    std::string endTime;
    int breakMinutes;
    ShiftStatus status;

    static int toMinutes(const std::string& time);
    static void validateTimes(const std::string& startTime,
                              const std::string& endTime,
                              int breakMinutes);
};

class ShiftSchedule {
public:
    void addShift(const WorkShift& shift);
    void cancelShift(const std::string& shiftId);
    void startShift(const std::string& shiftId);
    void completeShift(const std::string& shiftId);

    const WorkShift& findShift(const std::string& shiftId) const;
    std::vector<WorkShift> findEmployeeShifts(
        const std::string& employeeId, const std::string& date) const;
    double calculateEmployeeHours(const std::string& employeeId,
                                  const std::string& date) const;
    std::size_t getShiftCount() const;
    const std::vector<WorkShift>& getShifts() const;

private:
    std::vector<WorkShift> shifts;
    WorkShift& findMutableShift(const std::string& shiftId);
};

class AttendanceRecord {
public:
    explicit AttendanceRecord(const WorkShift& shift);

    void clockIn(const std::string& time);
    void clockOut(const std::string& time);

    bool isClockedIn() const;
    bool isClockedOut() const;
    bool isLate() const;
    double calculateWorkedHours() const;

    const std::string& getId() const;
    const std::string& getShiftId() const;
    const std::string& getEmployeeId() const;
    const std::string& getClockInTime() const;
    const std::string& getClockOutTime() const;

private:
    std::string id;
    std::string shiftId;
    std::string employeeId;
    std::string scheduledStart;
    std::string clockInTime;
    std::string clockOutTime;

    static int toMinutes(const std::string& time);
};
