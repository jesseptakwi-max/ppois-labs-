#pragma once

#include <string>

class SeatingAssignment {
public:
    SeatingAssignment(
        const std::string& reservationId,
        const std::string& tableId,
        int guestCount,
        const std::string& assignedAt
    );

    void changeTable(const std::string& tableId);
    void updateGuestCount(int guestCount);
    void updateAssignmentTime(const std::string& assignedAt);

    bool isForReservation(const std::string& reservationId) const;
    bool isForTable(const std::string& tableId) const;

    const std::string& getId() const;
    const std::string& getReservationId() const;
    const std::string& getTableId() const;
    int getGuestCount() const;
    const std::string& getAssignedAt() const;

private:
    std::string id;
    std::string reservationId;
    std::string tableId;
    int guestCount;
    std::string assignedAt;
};
