#pragma once

#include <string>

enum class TableStatus {
    Available,
    Reserved,
    Occupied,
    Maintenance
};

class DiningTable {
public:
    DiningTable(int tableNumber, int capacity, const std::string& location);

    void updateCapacity(int capacity);
    void updateLocation(const std::string& location);
    void reserve(int guests);
    void occupy();
    void release();
    void markForMaintenance();
    void restoreAvailability();

    bool canSeat(int guests) const;
    bool isAvailable() const;

    const std::string& getId() const;
    int getTableNumber() const;
    int getCapacity() const;
    const std::string& getLocation() const;
    TableStatus getStatus() const;

private:
    std::string id;
    int tableNumber;
    int capacity;
    std::string location;
    TableStatus status;
};
