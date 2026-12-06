#pragma once

#include "entities/DiningTable.h"

#include <string>
#include <vector>

class DiningArea {
public:
    DiningArea(const std::string& name, const std::string& description);

    void rename(const std::string& name);
    void updateDescription(const std::string& description);
    void addTable(const DiningTable& table);
    bool removeTable(const std::string& tableId);

    DiningTable& findTable(const std::string& tableId);
    const DiningTable& findTable(const std::string& tableId) const;

    std::vector<std::string> findAvailableTableIds(int guests) const;
    int getTotalCapacity() const;
    std::size_t getAvailableTableCount() const;
    bool hasTable(const std::string& tableId) const;

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<DiningTable>& getTables() const;

private:
    std::string id;
    std::string name;
    std::string description;
    std::vector<DiningTable> tables;
};
