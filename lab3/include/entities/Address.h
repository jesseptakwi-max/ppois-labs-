#pragma once

#include <string>

class Address {
public:
    Address() = default;
    Address(const std::string& street, const std::string& city,
            const std::string& region, const std::string& postalCode,
            const std::string& country);

    bool isComplete() const;
    std::string format() const;
    void update(const std::string& street, const std::string& city,
                const std::string& region, const std::string& postalCode,
                const std::string& country);

    const std::string& getStreet() const;
    const std::string& getCity() const;
    const std::string& getRegion() const;
    const std::string& getPostalCode() const;
    const std::string& getCountry() const;

private:
    std::string street;
    std::string city;
    std::string region;
    std::string postalCode;
    std::string country;
};
