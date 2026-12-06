#include "entities/ContactInformation.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/ValidationService.h"

ContactInformation::ContactInformation(const std::string& phoneValue,
                                       const std::string& emailValue,
                                       const std::string& websiteValue) {
    updatePhone(phoneValue);
    updateEmail(emailValue);
    updateWebsite(websiteValue);
}

bool ContactInformation::isValid() const {
    return ValidationService::isValidPhone(phone) &&
           ValidationService::isValidEmail(email);
}

void ContactInformation::updatePhone(const std::string& phoneValue) {
    if (!ValidationService::isValidPhone(phoneValue)) {
        throw InvalidRestaurantDataException("Invalid contact phone number.");
    }
    phone = phoneValue;
}

void ContactInformation::updateEmail(const std::string& emailValue) {
    if (!ValidationService::isValidEmail(emailValue)) {
        throw InvalidRestaurantDataException("Invalid contact email address.");
    }
    email = emailValue;
}

void ContactInformation::updateWebsite(const std::string& websiteValue) {
    if (!websiteValue.empty() &&
        websiteValue.find('.') == std::string::npos) {
        throw InvalidRestaurantDataException("Invalid website address.");
    }
    website = websiteValue;
}

const std::string& ContactInformation::getPhone() const { return phone; }
const std::string& ContactInformation::getEmail() const { return email; }
const std::string& ContactInformation::getWebsite() const { return website; }
