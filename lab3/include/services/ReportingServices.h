#pragma once

#include "entities/CustomerOrderEntities.h"
#include "entities/FinancialEntities.h"
#include "entities/OperationsEntities.h"
#include "entities/Reservation.h"
#include "entities/StaffEntities.h"

#include <cstddef>
#include <string>
#include <vector>

struct FinancialSummary {
    double grossRevenue = 0.0;
    double refunds = 0.0;
    double netRevenue = 0.0;
    double paidExpenses = 0.0;
    double netProfit = 0.0;
    std::size_t successfulPayments = 0;
    std::size_t failedPayments = 0;
    std::size_t pendingExpenses = 0;
};

class FinancialReport {
public:
    static FinancialSummary generate(
        const std::vector<Payment>& payments,
        const std::vector<Expense>& expenses,
        const std::string& branchId = ""
    );
};

struct BranchPerformanceSummary {
    std::string branchId;
    std::size_t totalOrders = 0;
    std::size_t completedOrders = 0;
    std::size_t activeEmployees = 0;
    double revenue = 0.0;
    double refunds = 0.0;
    double expenses = 0.0;
    double netProfit = 0.0;
    double scheduledHours = 0.0;
};

class BranchPerformanceReport {
public:
    static BranchPerformanceSummary generate(
        const std::string& branchId,
        const std::vector<Order>& orders,
        const std::vector<Payment>& payments,
        const std::vector<Expense>& expenses,
        const std::vector<Employee>& employees,
        const std::vector<WorkShift>& shifts
    );
};

struct ReservationSummary {
    std::size_t total = 0;
    std::size_t pending = 0;
    std::size_t confirmed = 0;
    std::size_t seated = 0;
    std::size_t completed = 0;
    std::size_t cancelled = 0;
    std::size_t noShows = 0;
    std::size_t totalGuests = 0;
};

class ReservationReport {
public:
    static ReservationSummary generate(
        const std::vector<Reservation>& reservations,
        const std::string& date = ""
    );
};

struct IngredientMovementSummary {
    std::string ingredientId;
    double received = 0.0;
    double used = 0.0;
    double wasted = 0.0;
    double netMovement = 0.0;
};

class InventoryReport {
public:
    static std::vector<IngredientMovementSummary> generate(
        const std::vector<StockMovement>& movements
    );
};

struct WorkforceSummary {
    std::string employeeId;
    std::size_t totalShifts = 0;
    std::size_t completedShifts = 0;
    std::size_t attendanceRecords = 0;
    std::size_t lateArrivals = 0;
    double scheduledHours = 0.0;
    double workedHours = 0.0;
};

class WorkforceReport {
public:
    static WorkforceSummary generate(
        const std::string& employeeId,
        const std::vector<WorkShift>& shifts,
        const std::vector<AttendanceRecord>& attendance,
        const std::string& date = ""
    );
};
