#include "entities/Address.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/ValidationService.h"

#include <sstream>

Address::Address(const std::string& streetValue,
                 const std::string& cityValue,
                 const std::string& regionValue,
                 const std::string& postalCodeValue,
                 const std::string& countryValue) {
    update(streetValue, cityValue, regionValue, postalCodeValue, countryValue);
}

bool Address::isComplete() const {
    return ValidationService::isNotEmpty(street) &&
           ValidationService::isNotEmpty(city) &&
           ValidationService::isNotEmpty(postalCode) &&
           ValidationService::isNotEmpty(country);
}

std::string Address::format() const {
    std::ostringstream result;
    result << street << ", " << city;

    if (!region.empty()) {
        result << ", " << region;
    }

    result << ", " << postalCode << ", " << country;
    return result.str();
}

void Address::update(const std::string& streetValue,
                     const std::string& cityValue,
                     const std::string& regionValue,
                     const std::string& postalCodeValue,
                     const std::string& countryValue) {
    if (!ValidationService::isNotEmpty(streetValue) ||
        !ValidationService::isNotEmpty(cityValue) ||
        !ValidationService::isNotEmpty(postalCodeValue) ||
        !ValidationService::isNotEmpty(countryValue)) {
        throw InvalidRestaurantDataException("Required address fields cannot be empty.");
    }

    street = streetValue;
    city = cityValue;
    region = regionValue;
    postalCode = postalCodeValue;
    country = countryValue;
}

const std::string& Address::getStreet() const { return street; }
const std::string& Address::getCity() const { return city; }
const std::string& Address::getRegion() const { return region; }
const std::string& Address::getPostalCode() const { return postalCode; }
const std::string& Address::getCountry() const { return country; }
