#include "entities/CompanySettings.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/ValidationService.h"

CompanySettings::CompanySettings()
    : currency("GBP"),
      timeZone("Europe/London"),
      defaultReservationMinutes(90),
      maximumPartySize(12),
      cancellationNoticeHours(2) {}

void CompanySettings::setCurrency(const std::string& value) {
    if (value.size() != 3) {
        throw InvalidRestaurantDataException("Currency must use a three-letter code.");
    }
    currency = value;
}

void CompanySettings::setTimeZone(const std::string& value) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException("Time zone cannot be empty.");
    }
    timeZone = value;
}

void CompanySettings::setDefaultReservationMinutes(int minutes) {
    if (minutes <= 0) {
        throw InvalidRestaurantDataException("Reservation duration must be positive.");
    }
    defaultReservationMinutes = minutes;
}

void CompanySettings::setMaximumPartySize(int size) {
    if (size <= 0) {
        throw InvalidRestaurantDataException("Maximum party size must be positive.");
    }
    maximumPartySize = size;
}

void CompanySettings::setCancellationNoticeHours(int hours) {
    if (hours < 0) {
        throw InvalidRestaurantDataException("Cancellation notice cannot be negative.");
    }
    cancellationNoticeHours = hours;
}

bool CompanySettings::allowsPartySize(int size) const {
    return size > 0 && size <= maximumPartySize;
}

bool CompanySettings::requiresCancellationNotice(int hoursBefore) const {
    return hoursBefore < cancellationNoticeHours;
}

const std::string& CompanySettings::getCurrency() const { return currency; }
const std::string& CompanySettings::getTimeZone() const { return timeZone; }
int CompanySettings::getDefaultReservationMinutes() const {
    return defaultReservationMinutes;
}
int CompanySettings::getMaximumPartySize() const { return maximumPartySize; }
int CompanySettings::getCancellationNoticeHours() const {
    return cancellationNoticeHours;
}
