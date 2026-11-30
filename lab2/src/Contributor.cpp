#include "Contributor.h"

#include <stdexcept>

Contributor::Contributor(const EntityId& contributorId,
                         const std::string& name,
                         const std::string& biography,
                         const std::string& contactInformation,
                         const std::string& country)
    : contributorId(contributorId),
      name(name),
      biography(biography),
      contactInformation(contactInformation),
      country(country) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid contributor information.");
    }
}

const EntityId& Contributor::getContributorId() const {
    return contributorId;
}

const std::string& Contributor::getName() const {
    return name;
}

const std::string& Contributor::getBiography() const {
    return biography;
}

const std::string& Contributor::getContactInformation() const {
    return contactInformation;
}

const std::string& Contributor::getCountry() const {
    return country;
}

void Contributor::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Contributor name cannot be empty.");
    }

    name = newName;
}

void Contributor::updateBiography(const std::string& newBiography) {
    biography = newBiography;
}

void Contributor::updateContactInformation(
    const std::string& newContactInformation) {
    contactInformation = newContactInformation;
}

void Contributor::updateCountry(const std::string& newCountry) {
    country = newCountry;
}

bool Contributor::hasContactInformation() const {
    return !contactInformation.empty();
}

bool Contributor::hasBiography() const {
    return !biography.empty();
}

bool Contributor::isValid() const {
    return !contributorId.empty() && !name.empty();
}
