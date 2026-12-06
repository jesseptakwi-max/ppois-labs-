#pragma once

#include "entities/Address.h"
#include "entities/ContactInformation.h"

#include <string>

enum class BranchStatus {
    Active,
    TemporarilyClosed,
    PermanentlyClosed
};

class RestaurantBranch {
public:
    RestaurantBranch(const std::string& name, const Address& address,
                     const ContactInformation& contact, int capacity);
    RestaurantBranch(const std::string& id, const std::string& name,
                     const Address& address, const ContactInformation& contact,
                     int capacity, BranchStatus status);

    void rename(const std::string& name);
    void updateAddress(const Address& address);
    void updateContact(const ContactInformation& contact);
    void changeStatus(BranchStatus status);
    void setCapacity(int capacity);

    bool canAccommodate(int guests) const;
    bool isOperational() const;

    const std::string& getId() const;
    const std::string& getName() const;
    const Address& getAddress() const;
    const ContactInformation& getContact() const;
    int getCapacity() const;
    BranchStatus getStatus() const;

private:
    std::string id;
    std::string name;
    Address address;
    ContactInformation contact;
    int capacity;
    BranchStatus status;
};
