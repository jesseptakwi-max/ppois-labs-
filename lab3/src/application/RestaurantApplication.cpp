#include "application/RestaurantApplication.h"

#include "exceptions/InvalidRestaurantDataException.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {
std::string branchStatusToString(BranchStatus status) {
    switch (status) {
        case BranchStatus::Active:
            return "Active";
        case BranchStatus::TemporarilyClosed:
            return "TemporarilyClosed";
        case BranchStatus::PermanentlyClosed:
            return "PermanentlyClosed";
    }
    throw StorageException("Unknown branch status.");
}

BranchStatus branchStatusFromString(const std::string& value) {
    if (value == "Active") {
        return BranchStatus::Active;
    }
    if (value == "TemporarilyClosed") {
        return BranchStatus::TemporarilyClosed;
    }
    if (value == "PermanentlyClosed") {
        return BranchStatus::PermanentlyClosed;
    }
    throw StorageException("Invalid stored branch status: " + value);
}

std::string reservationStatusToString(ReservationStatus status) {
    switch (status) {
        case ReservationStatus::Pending:
            return "Pending";
        case ReservationStatus::Confirmed:
            return "Confirmed";
        case ReservationStatus::Seated:
            return "Seated";
        case ReservationStatus::Completed:
            return "Completed";
        case ReservationStatus::Cancelled:
            return "Cancelled";
        case ReservationStatus::NoShow:
            return "NoShow";
    }
    throw StorageException("Unknown reservation status.");
}

ReservationStatus reservationStatusFromString(
    const std::string& value
) {
    if (value == "Pending") {
        return ReservationStatus::Pending;
    }
    if (value == "Confirmed") {
        return ReservationStatus::Confirmed;
    }
    if (value == "Seated") {
        return ReservationStatus::Seated;
    }
    if (value == "Completed") {
        return ReservationStatus::Completed;
    }
    if (value == "Cancelled") {
        return ReservationStatus::Cancelled;
    }
    if (value == "NoShow") {
        return ReservationStatus::NoShow;
    }
    throw StorageException("Invalid stored reservation status: " + value);
}

int readInteger(const StoredRecord& record, const std::string& field) {
    const std::string value = record.getField(field);

    try {
        std::size_t position = 0;
        const int result = std::stoi(value, &position);

        if (position != value.size()) {
            throw StorageException("Invalid integer in field: " + field);
        }
        return result;
    } catch (const std::exception&) {
        throw StorageException("Invalid integer in field: " + field);
    }
}

void requireFields(
    const StoredRecord& record,
    const std::vector<std::string>& fields
) {
    for (const auto& field : fields) {
        if (!record.hasField(field)) {
            throw StorageException(
                "Missing field '" + field + "' in " + record.entityType
            );
        }
    }
}
}

RestaurantApplication::RestaurantApplication(
    const std::filesystem::path& storagePath,
    const std::string& companyName,
    const std::string& legalName,
    const std::string& taxIdentifier
)
    : company(companyName, legalName, taxIdentifier),
      storage(storagePath) {
    if (storage.fileExists()) {
        reload();
    }
}

const RestaurantCompany& RestaurantApplication::getCompany() const {
    return company;
}

void RestaurantApplication::addBranch(const RestaurantBranch& branch) {
    company.addBranch(branch);
}

std::string RestaurantApplication::addReservation(
    const std::string& branchId,
    const ReservationParty& party,
    const std::string& date,
    const std::string& time,
    int durationMinutes,
    const std::string& notes
) {
    const RestaurantBranch& branch = company.findBranch(branchId);

    if (!branch.canAccommodate(party.getPartySize())) {
        throw InvalidRestaurantDataException(
            "Branch is closed or cannot accommodate this party size."
        );
    }

    Reservation reservation(
        party, date, time, durationMinutes, notes
    );
    const std::string reservationId = reservation.getId();

    reservations.push_back({branchId, std::move(reservation)});
    return reservationId;
}

Reservation& RestaurantApplication::findReservation(
    const std::string& reservationId
) {
    const auto found = std::find_if(
        reservations.begin(),
        reservations.end(),
        [&reservationId](const ReservationEntry& entry) {
            return entry.reservation.getId() == reservationId;
        }
    );

    if (found == reservations.end()) {
        throw StorageException("Reservation not found: " + reservationId);
    }
    return found->reservation;
}

const Reservation& RestaurantApplication::findReservation(
    const std::string& reservationId
) const {
    const auto found = std::find_if(
        reservations.begin(),
        reservations.end(),
        [&reservationId](const ReservationEntry& entry) {
            return entry.reservation.getId() == reservationId;
        }
    );

    if (found == reservations.end()) {
        throw StorageException("Reservation not found: " + reservationId);
    }
    return found->reservation;
}

const std::vector<ReservationEntry>&
RestaurantApplication::getReservations() const {
    return reservations;
}

std::vector<ReservationEntry>
RestaurantApplication::findReservationsForDate(
    const std::string& date
) const {
    std::vector<ReservationEntry> result;

    for (const auto& entry : reservations) {
        if (entry.reservation.isForDate(date)) {
            result.push_back(entry);
        }
    }
    return result;
}

std::vector<StoredRecord> RestaurantApplication::createRecords() const {
    std::vector<StoredRecord> records;

    StoredRecord companyRecord{"Company", company.getId(), {}};
    companyRecord.setField("name", company.getName());
    companyRecord.setField("legalName", company.getLegalName());
    companyRecord.setField("taxIdentifier", company.getTaxIdentifier());
    records.push_back(companyRecord);

    for (const auto& branch : company.getBranches()) {
        StoredRecord record{"Branch", branch.getId(), {}};
        const Address& address = branch.getAddress();
        const ContactInformation& contact = branch.getContact();

        record.setField("name", branch.getName());
        record.setField("street", address.getStreet());
        record.setField("city", address.getCity());
        record.setField("region", address.getRegion());
        record.setField("postalCode", address.getPostalCode());
        record.setField("country", address.getCountry());
        record.setField("phone", contact.getPhone());
        record.setField("email", contact.getEmail());
        record.setField("website", contact.getWebsite());
        record.setField("capacity", std::to_string(branch.getCapacity()));
        record.setField("status", branchStatusToString(branch.getStatus()));
        records.push_back(record);
    }

    for (const auto& entry : reservations) {
        const Reservation& reservation = entry.reservation;
        const ReservationParty& party = reservation.getParty();

        StoredRecord record{"Reservation", reservation.getId(), {}};
        record.setField("branchId", entry.branchId);
        record.setField("guestName", party.getGuestName());
        record.setField("contactPhone", party.getContactPhone());
        record.setField("partySize", std::to_string(party.getPartySize()));
        record.setField("specialRequests", party.getSpecialRequests());
        record.setField("date", reservation.getDate());
        record.setField("time", reservation.getTime());
        record.setField(
            "durationMinutes",
            std::to_string(reservation.getDurationMinutes())
        );
        record.setField(
            "status",
            reservationStatusToString(reservation.getStatus())
        );
        record.setField("notes", reservation.getNotes());
        records.push_back(record);
    }

    return records;
}

void RestaurantApplication::save() const {
    storage.save(createRecords());
}

void RestaurantApplication::reload() {
    restoreRecords(storage.load());
}

void RestaurantApplication::restoreRecords(
    const std::vector<StoredRecord>& records
) {
    const StoredRecord* companyRecord = nullptr;

    for (const auto& record : records) {
        if (record.entityType == "Company") {
            if (companyRecord != nullptr) {
                throw StorageException("Multiple company records found.");
            }
            companyRecord = &record;
        }
    }

    if (companyRecord == nullptr) {
        throw StorageException("Company record is missing.");
    }

    requireFields(
        *companyRecord, {"name", "legalName", "taxIdentifier"}
    );

    RestaurantCompany restoredCompany(
        companyRecord->id,
        companyRecord->getField("name"),
        companyRecord->getField("legalName"),
        companyRecord->getField("taxIdentifier")
    );

    for (const auto& record : records) {
        if (record.entityType != "Branch") {
            continue;
        }

        requireFields(
            record,
            {
                "name", "street", "city", "region", "postalCode",
                "country", "phone", "email", "website", "capacity",
                "status"
            }
        );

        Address address(
            record.getField("street"),
            record.getField("city"),
            record.getField("region"),
            record.getField("postalCode"),
            record.getField("country")
        );
        ContactInformation contact(
            record.getField("phone"),
            record.getField("email"),
            record.getField("website")
        );

        RestaurantBranch branch(
            record.id,
            record.getField("name"),
            address,
            contact,
            readInteger(record, "capacity"),
            branchStatusFromString(record.getField("status"))
        );
        restoredCompany.addBranch(branch);
    }

    std::vector<ReservationEntry> restoredReservations;

    for (const auto& record : records) {
        if (record.entityType != "Reservation") {
            continue;
        }

        requireFields(
            record,
            {
                "branchId", "guestName", "contactPhone", "partySize",
                "specialRequests", "date", "time", "durationMinutes",
                "status", "notes"
            }
        );

        const std::string branchId = record.getField("branchId");
        if (!restoredCompany.hasBranch(branchId)) {
            throw StorageException(
                "Reservation references an unknown branch: " + branchId
            );
        }

        ReservationParty party(
            record.getField("guestName"),
            record.getField("contactPhone"),
            readInteger(record, "partySize"),
            record.getField("specialRequests")
        );

        Reservation reservation(
            record.id,
            party,
            record.getField("date"),
            record.getField("time"),
            readInteger(record, "durationMinutes"),
            reservationStatusFromString(record.getField("status")),
            record.getField("notes")
        );

        restoredReservations.push_back(
            {branchId, std::move(reservation)}
        );
    }

    company = std::move(restoredCompany);
    reservations = std::move(restoredReservations);
}
