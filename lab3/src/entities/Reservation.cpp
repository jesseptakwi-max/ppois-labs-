#include "entities/Reservation.h"

#include "exceptions/RestaurantExceptions.h"
#include "utilities/DateTimeUtility.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

Reservation::Reservation(
    const ReservationParty& partyValue,
    const std::string& dateValue,
    const std::string& timeValue,
    int duration,
    const std::string& notesValue
)
    : id(IDGenerator::generate("RES")),
      party(partyValue),
      date(dateValue),
      time(timeValue),
      durationMinutes(duration),
      status(ReservationStatus::Pending),
      notes(notesValue) {
    if (!DateTimeUtility::isValidDate(date) ||
        !DateTimeUtility::isValidTime(time) || durationMinutes <= 0) {
        throw InvalidReservationException("Invalid reservation date, time or duration.");
    }
}

Reservation::Reservation(
    const std::string& idValue,
    const ReservationParty& partyValue,
    const std::string& dateValue,
    const std::string& timeValue,
    int duration,
    ReservationStatus statusValue,
    const std::string& notesValue
) : Reservation(partyValue, dateValue, timeValue, duration, notesValue) {
    if (idValue.empty()) {
        throw InvalidReservationException("Reservation ID cannot be empty.");
    }
    id = idValue;
    status = statusValue;
}

void Reservation::requireStatus(
    ReservationStatus expected,
    const std::string& action
) const {
    if (status != expected) {
        throw InvalidReservationException(
            "Cannot " + action + " reservation in its current state."
        );
    }
}

void Reservation::confirm() {
    requireStatus(ReservationStatus::Pending, "confirm");
    status = ReservationStatus::Confirmed;
}

void Reservation::cancel() {
    if (status == ReservationStatus::Completed ||
        status == ReservationStatus::Cancelled ||
        status == ReservationStatus::NoShow) {
        throw InvalidReservationException("Reservation cannot be cancelled.");
    }
    status = ReservationStatus::Cancelled;
}

void Reservation::markSeated() {
    requireStatus(ReservationStatus::Confirmed, "seat");
    status = ReservationStatus::Seated;
}

void Reservation::complete() {
    requireStatus(ReservationStatus::Seated, "complete");
    status = ReservationStatus::Completed;
}

void Reservation::markNoShow() {
    requireStatus(ReservationStatus::Confirmed, "mark as no-show");
    status = ReservationStatus::NoShow;
}

void Reservation::reschedule(
    const std::string& dateValue,
    const std::string& timeValue
) {
    if (status != ReservationStatus::Pending &&
        status != ReservationStatus::Confirmed) {
        throw InvalidReservationException("Reservation cannot be rescheduled.");
    }

    if (!DateTimeUtility::isValidDate(dateValue) ||
        !DateTimeUtility::isValidTime(timeValue)) {
        throw InvalidReservationException("Invalid replacement date or time.");
    }

    date = dateValue;
    time = timeValue;
}

void Reservation::updateParty(const ReservationParty& partyValue) {
    if (status == ReservationStatus::Completed ||
        status == ReservationStatus::Cancelled ||
        status == ReservationStatus::NoShow) {
        throw InvalidReservationException("Reservation party cannot be changed.");
    }
    party = partyValue;
}

void Reservation::updateNotes(const std::string& notesValue) {
    notes = notesValue;
}

bool Reservation::isActive() const {
    return status == ReservationStatus::Pending ||
           status == ReservationStatus::Confirmed ||
           status == ReservationStatus::Seated;
}

bool Reservation::isForDate(const std::string& dateValue) const {
    return date == dateValue;
}

const std::string& Reservation::getId() const {
    return id;
}

const ReservationParty& Reservation::getParty() const {
    return party;
}

const std::string& Reservation::getDate() const {
    return date;
}

const std::string& Reservation::getTime() const {
    return time;
}

int Reservation::getDurationMinutes() const {
    return durationMinutes;
}

ReservationStatus Reservation::getStatus() const {
    return status;
}

const std::string& Reservation::getNotes() const {
    return notes;
}
