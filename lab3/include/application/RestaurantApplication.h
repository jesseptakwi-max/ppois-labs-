#pragma once

#include "entities/Reservation.h"
#include "entities/RestaurantCompany.h"
#include "services/StorageService.h"

#include <filesystem>
#include <string>
#include <vector>

struct ReservationEntry {
    std::string branchId;
    Reservation reservation;
};

class RestaurantApplication {
public:
    RestaurantApplication(
        const std::filesystem::path& storagePath,
        const std::string& companyName,
        const std::string& legalName,
        const std::string& taxIdentifier
    );

    const RestaurantCompany& getCompany() const;

    void addBranch(const RestaurantBranch& branch);

    std::string addReservation(
        const std::string& branchId,
        const ReservationParty& party,
        const std::string& date,
        const std::string& time,
        int durationMinutes,
        const std::string& notes = ""
    );

    Reservation& findReservation(const std::string& reservationId);
    const Reservation& findReservation(
        const std::string& reservationId
    ) const;

    const std::vector<ReservationEntry>& getReservations() const;
    std::vector<ReservationEntry> findReservationsForDate(
        const std::string& date
    ) const;

    void save() const;
    void reload();

private:
    RestaurantCompany company;
    StorageService storage;
    std::vector<ReservationEntry> reservations;

    std::vector<StoredRecord> createRecords() const;
    void restoreRecords(const std::vector<StoredRecord>& records);
};
