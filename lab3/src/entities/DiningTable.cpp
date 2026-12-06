#include "entities/DiningTable.h"

#include "exceptions/RestaurantExceptions.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

DiningTable::DiningTable(
    int tableNumberValue,
    int capacityValue,
    const std::string& locationValue
)
    : id(IDGenerator::generate("TBL")),
      tableNumber(tableNumberValue),
      capacity(capacityValue),
      location(locationValue),
      status(TableStatus::Available) {
    if (tableNumber <= 0 || capacity <= 0 ||
        !ValidationService::isNotEmpty(location)) {
        throw InvalidRestaurantDataException("Invalid dining table details.");
    }
}

void DiningTable::updateCapacity(int capacityValue) {
    if (capacityValue <= 0) {
        throw InvalidRestaurantDataException("Table capacity must be positive.");
    }
    capacity = capacityValue;
}

void DiningTable::updateLocation(const std::string& locationValue) {
    if (!ValidationService::isNotEmpty(locationValue)) {
        throw InvalidRestaurantDataException("Table location is required.");
    }
    location = locationValue;
}

void DiningTable::reserve(int guests) {
    if (!isAvailable() || !canSeat(guests)) {
        throw TableNotAvailableException("Table cannot accommodate this reservation.");
    }
    status = TableStatus::Reserved;
}

void DiningTable::occupy() {
    if (status != TableStatus::Reserved) {
        throw TableNotAvailableException("Only reserved tables can be occupied.");
    }
    status = TableStatus::Occupied;
}

void DiningTable::release() {
    if (status != TableStatus::Occupied && status != TableStatus::Reserved) {
        throw TableNotAvailableException("Table cannot be released in its current state.");
    }
    status = TableStatus::Available;
}

void DiningTable::markForMaintenance() {
    if (status != TableStatus::Available) {
        throw TableNotAvailableException("Only available tables can enter maintenance.");
    }
    status = TableStatus::Maintenance;
}

void DiningTable::restoreAvailability() {
    if (status != TableStatus::Maintenance) {
        throw TableNotAvailableException("Table is not under maintenance.");
    }
    status = TableStatus::Available;
}

bool DiningTable::canSeat(int guests) const {
    return guests > 0 && guests <= capacity;
}

bool DiningTable::isAvailable() const {
    return status == TableStatus::Available;
}

const std::string& DiningTable::getId() const {
    return id;
}

int DiningTable::getTableNumber() const {
    return tableNumber;
}

int DiningTable::getCapacity() const {
    return capacity;
}

const std::string& DiningTable::getLocation() const {
    return location;
}

TableStatus DiningTable::getStatus() const {
    return status;
}
