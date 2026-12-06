#include "services/ReportingServices.h"

#include <algorithm>

FinancialSummary FinancialReport::generate(
    const std::vector<Payment>& payments,
    const std::vector<Expense>& expenses,
    const std::string& branchId
) {
    FinancialSummary result;

    for (const Payment& payment : payments) {
        if (!branchId.empty() && payment.getBranchId() != branchId) {
            continue;
        }

        if (payment.isSuccessful()) {
            result.grossRevenue += payment.getAmount();
            result.refunds += payment.getRefundedAmount();
            ++result.successfulPayments;
        } else if (payment.getStatus() == PaymentStatus::Failed) {
            ++result.failedPayments;
        }
    }

    for (const Expense& expense : expenses) {
        if (!branchId.empty() && expense.getBranchId() != branchId) {
            continue;
        }

        if (expense.getStatus() == ExpenseStatus::Paid) {
            result.paidExpenses += expense.getAmount();
        } else if (expense.getStatus() == ExpenseStatus::Pending) {
            ++result.pendingExpenses;
        }
    }

    result.netRevenue = result.grossRevenue - result.refunds;
    result.netProfit = result.netRevenue - result.paidExpenses;
    return result;
}

BranchPerformanceSummary BranchPerformanceReport::generate(
    const std::string& branchId,
    const std::vector<Order>& orders,
    const std::vector<Payment>& payments,
    const std::vector<Expense>& expenses,
    const std::vector<Employee>& employees,
    const std::vector<WorkShift>& shifts
) {
    BranchPerformanceSummary result;
    result.branchId = branchId;

    for (const Order& order : orders) {
        if (order.getBranchId() != branchId) {
            continue;
        }
        ++result.totalOrders;
        if (order.getStatus() == OrderStatus::Completed) {
            ++result.completedOrders;
        }
    }

    for (const Payment& payment : payments) {
        if (payment.getBranchId() == branchId && payment.isSuccessful()) {
            result.revenue += payment.getAmount();
            result.refunds += payment.getRefundedAmount();
        }
    }

    for (const Expense& expense : expenses) {
        if (expense.getBranchId() == branchId &&
            expense.getStatus() == ExpenseStatus::Paid) {
            result.expenses += expense.getAmount();
        }
    }

    for (const Employee& employee : employees) {
        if (employee.getBranchId() == branchId && employee.isActive()) {
            ++result.activeEmployees;
        }
    }

    for (const WorkShift& shift : shifts) {
        if (shift.getBranchId() == branchId &&
            shift.getStatus() != ShiftStatus::Cancelled) {
            result.scheduledHours += shift.calculateHours();
        }
    }

    result.netProfit = result.revenue - result.refunds - result.expenses;
    return result;
}

ReservationSummary ReservationReport::generate(
    const std::vector<Reservation>& reservations,
    const std::string& date
) {
    ReservationSummary result;

    for (const Reservation& reservation : reservations) {
        if (!date.empty() && !reservation.isForDate(date)) {
            continue;
        }

        ++result.total;
        result.totalGuests += static_cast<std::size_t>(
            reservation.getParty().getPartySize()
        );

        switch (reservation.getStatus()) {
            case ReservationStatus::Pending:
                ++result.pending;
                break;
            case ReservationStatus::Confirmed:
                ++result.confirmed;
                break;
            case ReservationStatus::Seated:
                ++result.seated;
                break;
            case ReservationStatus::Completed:
                ++result.completed;
                break;
            case ReservationStatus::Cancelled:
                ++result.cancelled;
                break;
            case ReservationStatus::NoShow:
                ++result.noShows;
                break;
        }
    }

    return result;
}

std::vector<IngredientMovementSummary> InventoryReport::generate(
    const std::vector<StockMovement>& movements
) {
    std::vector<IngredientMovementSummary> result;

    for (const StockMovement& movement : movements) {
        auto iterator = std::find_if(
            result.begin(), result.end(),
            [&movement](const IngredientMovementSummary& item) {
                return item.ingredientId == movement.getIngredientId();
            }
        );

        if (iterator == result.end()) {
            result.push_back({movement.getIngredientId()});
            iterator = result.end() - 1;
        }

        switch (movement.getType()) {
            case StockMovementType::Received:
                iterator->received += movement.getQuantity();
                break;
            case StockMovementType::Used:
                iterator->used += movement.getQuantity();
                break;
            case StockMovementType::Wasted:
                iterator->wasted += movement.getQuantity();
                break;
        }
    }

    for (IngredientMovementSummary& item : result) {
        item.netMovement = item.received - item.used - item.wasted;
    }

    return result;
}

WorkforceSummary WorkforceReport::generate(
    const std::string& employeeId,
    const std::vector<WorkShift>& shifts,
    const std::vector<AttendanceRecord>& attendance,
    const std::string& date
) {
    WorkforceSummary result;
    result.employeeId = employeeId;

    for (const WorkShift& shift : shifts) {
        if (shift.getEmployeeId() != employeeId ||
            (!date.empty() && shift.getDate() != date) ||
            shift.getStatus() == ShiftStatus::Cancelled) {
            continue;
        }

        ++result.totalShifts;
        result.scheduledHours += shift.calculateHours();

        if (shift.getStatus() == ShiftStatus::Completed) {
            ++result.completedShifts;
        }
    }

    for (const AttendanceRecord& record : attendance) {
        if (record.getEmployeeId() != employeeId ||
            !record.isClockedIn()) {
            continue;
        }

        ++result.attendanceRecords;
        if (record.isLate()) {
            ++result.lateArrivals;
        }
        if (record.isClockedOut()) {
            result.workedHours += record.calculateWorkedHours();
        }
    }

    return result;
}
