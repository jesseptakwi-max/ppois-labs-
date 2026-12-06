#include "entities/DiningArea.h"

#include "exceptions/RestaurantExceptions.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

#include <algorithm>

DiningArea::DiningArea(
    const std::string& nameValue,
    const std::string& descriptionValue
)
    : id(IDGenerator::generate("AREA")),
      name(nameValue),
      description(descriptionValue) {
    if (!ValidationService::isNotEmpty(name)) {
        throw InvalidRestaurantDataException("Dining area name is required.");
    }
}

void DiningArea::rename(const std::string& nameValue) {
    if (!ValidationService::isNotEmpty(nameValue)) {
        throw InvalidRestaurantDataException("Dining area name is required.");
    }
    name = nameValue;
}

void DiningArea::updateDescription(const std::string& descriptionValue) {
    description = descriptionValue;
}

void DiningArea::addTable(const DiningTable& table) {
    if (hasTable(table.getId())) {
        throw InvalidRestaurantDataException("Table is already registered.");
    }
    tables.push_back(table);
}

bool DiningArea::removeTable(const std::string& tableId) {
    const auto found = std::find_if(
        tables.begin(), tables.end(),
        [&tableId](const DiningTable& table) {
            return table.getId() == tableId;
        }
    );

    if (found == tables.end()) {
        return false;
    }

    tables.erase(found);
    return true;
}

DiningTable& DiningArea::findTable(const std::string& tableId) {
    for (auto& table : tables) {
        if (table.getId() == tableId) {
            return table;
        }
    }
    throw TableNotAvailableException("Dining table was not found.");
}

const DiningTable& DiningArea::findTable(const std::string& tableId) const {
    for (const auto& table : tables) {
        if (table.getId() == tableId) {
            return table;
        }
    }
    throw TableNotAvailableException("Dining table was not found.");
}

std::vector<std::string> DiningArea::findAvailableTableIds(int guests) const {
    std::vector<std::string> result;

    for (const auto& table : tables) {
        if (table.isAvailable() && table.canSeat(guests)) {
            result.push_back(table.getId());
        }
    }

    return result;
}

int DiningArea::getTotalCapacity() const {
    int total = 0;

    for (const auto& table : tables) {
        total += table.getCapacity();
    }

    return total;
}

std::size_t DiningArea::getAvailableTableCount() const {
    return static_cast<std::size_t>(std::count_if(
        tables.begin(), tables.end(),
        [](const DiningTable& table) {
            return table.isAvailable();
        }
    ));
}

bool DiningArea::hasTable(const std::string& tableId) const {
    return std::any_of(
        tables.begin(), tables.end(),
        [&tableId](const DiningTable& table) {
            return table.getId() == tableId;
        }
    );
}

const std::string& DiningArea::getId() const {
    return id;
}

const std::string& DiningArea::getName() const {
    return name;
}

const std::string& DiningArea::getDescription() const {
    return description;
}

const std::vector<DiningTable>& DiningArea::getTables() const {
    return tables;
}
