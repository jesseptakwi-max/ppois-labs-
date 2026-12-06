#include "entities/ReservationParty.h"

#include "exceptions/RestaurantExceptions.h"
#include "utilities/ValidationService.h"

ReservationParty::ReservationParty(
    const std::string& guestNameValue,
    const std::string& contactPhoneValue,
    int partySizeValue,
    const std::string& requests
)
    : guestName(guestNameValue),
      contactPhone(contactPhoneValue),
      partySize(partySizeValue),
      specialRequests(requests) {
    if (!ValidationService::isNotEmpty(guestName) || partySize <= 0) {
        throw InvalidReservationException("Invalid reservation party details.");
    }
}

void ReservationParty::updateGuestName(const std::string& name) {
    if (!ValidationService::isNotEmpty(name)) {
        throw InvalidReservationException("Guest name is required.");
    }
    guestName = name;
}

void ReservationParty::updateContactPhone(const std::string& phone) {
    contactPhone = phone;
}

void ReservationParty::changePartySize(int size) {
    if (size <= 0) {
        throw InvalidReservationException("Party size must be positive.");
    }
    partySize = size;
}

void ReservationParty::updateSpecialRequests(const std::string& requests) {
    specialRequests = requests;
}

bool ReservationParty::hasSpecialRequests() const {
    return !specialRequests.empty();
}

const std::string& ReservationParty::getGuestName() const {
    return guestName;
}

const std::string& ReservationParty::getContactPhone() const {
    return contactPhone;
}

int ReservationParty::getPartySize() const {
    return partySize;
}

const std::string& ReservationParty::getSpecialRequests() const {
    return specialRequests;
}
