#include "entities/SeatingAssignment.h"

#include "exceptions/RestaurantExceptions.h"
#include "utilities/DateTimeUtility.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

SeatingAssignment::SeatingAssignment(
    const std::string& reservationIdValue,
    const std::string& tableIdValue,
    int guestCountValue,
    const std::string& assignedAtValue
)
    : id(IDGenerator::generate("SEAT")),
      reservationId(reservationIdValue),
      tableId(tableIdValue),
      guestCount(guestCountValue),
      assignedAt(assignedAtValue) {
    if (!ValidationService::isNotEmpty(reservationId) ||
        !ValidationService::isNotEmpty(tableId) || guestCount <= 0 ||
        !DateTimeUtility::isValidTime(assignedAt)) {
        throw InvalidReservationException("Invalid seating assignment details.");
    }
}

void SeatingAssignment::changeTable(const std::string& tableIdValue) {
    if (!ValidationService::isNotEmpty(tableIdValue)) {
        throw InvalidReservationException("Table identifier is required.");
    }
    tableId = tableIdValue;
}

void SeatingAssignment::updateGuestCount(int guestCountValue) {
    if (guestCountValue <= 0) {
        throw InvalidReservationException("Guest count must be positive.");
    }
    guestCount = guestCountValue;
}

void SeatingAssignment::updateAssignmentTime(const std::string& time) {
    if (!DateTimeUtility::isValidTime(time)) {
        throw InvalidReservationException("Invalid seating assignment time.");
    }
    assignedAt = time;
}

bool SeatingAssignment::isForReservation(const std::string& value) const {
    return reservationId == value;
}

bool SeatingAssignment::isForTable(const std::string& value) const {
    return tableId == value;
}

const std::string& SeatingAssignment::getId() const {
    return id;
}

const std::string& SeatingAssignment::getReservationId() const {
    return reservationId;
}

const std::string& SeatingAssignment::getTableId() const {
    return tableId;
}

int SeatingAssignment::getGuestCount() const {
    return guestCount;
}

const std::string& SeatingAssignment::getAssignedAt() const {
    return assignedAt;
}
