#include "entities/RestaurantBranch.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

RestaurantBranch::RestaurantBranch(const std::string& nameValue,
                                   const Address& addressValue,
                                   const ContactInformation& contactValue,
                                   int capacityValue)
    : id(IDGenerator::generate("BR")),
      address(addressValue),
      contact(contactValue),
      capacity(capacityValue),
      status(BranchStatus::Active) {
    rename(nameValue);
    setCapacity(capacityValue);

    if (!address.isComplete() || !contact.isValid()) {
        throw InvalidRestaurantDataException("Branch address or contact details are invalid.");
    }
}

RestaurantBranch::RestaurantBranch(
    const std::string& idValue,
    const std::string& nameValue,
    const Address& addressValue,
    const ContactInformation& contactValue,
    int capacityValue,
    BranchStatus statusValue
) : RestaurantBranch(nameValue, addressValue, contactValue, capacityValue) {
    if (!ValidationService::isNotEmpty(idValue)) {
        throw InvalidRestaurantDataException("Branch ID cannot be empty.");
    }
    id = idValue;
    status = statusValue;
}

void RestaurantBranch::rename(const std::string& value) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException("Branch name cannot be empty.");
    }
    name = value;
}

void RestaurantBranch::updateAddress(const Address& value) {
    if (!value.isComplete()) {
        throw InvalidRestaurantDataException("Branch address is incomplete.");
    }
    address = value;
}

void RestaurantBranch::updateContact(const ContactInformation& value) {
    if (!value.isValid()) {
        throw InvalidRestaurantDataException("Branch contact details are invalid.");
    }
    contact = value;
}

void RestaurantBranch::changeStatus(BranchStatus value) {
    status = value;
}

void RestaurantBranch::setCapacity(int value) {
    if (value <= 0) {
        throw InvalidRestaurantDataException("Branch capacity must be positive.");
    }
    capacity = value;
}

bool RestaurantBranch::canAccommodate(int guests) const {
    return isOperational() && guests > 0 && guests <= capacity;
}

bool RestaurantBranch::isOperational() const {
    return status == BranchStatus::Active;
}

const std::string& RestaurantBranch::getId() const { return id; }
const std::string& RestaurantBranch::getName() const { return name; }
const Address& RestaurantBranch::getAddress() const { return address; }
const ContactInformation& RestaurantBranch::getContact() const { return contact; }
int RestaurantBranch::getCapacity() const { return capacity; }
BranchStatus RestaurantBranch::getStatus() const { return status; }
