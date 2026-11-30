#include "Artist.h"

#include "DateTimeUtility.h"

#include <stdexcept>

Artist::Artist(const EntityId& artistId,
               const std::string& name,
               const std::string& biography,
               const std::string& country,
               const Date& birthDate,
               const std::string& website,
               bool active)
    : artistId(artistId),
      name(name),
      biography(biography),
      country(country),
      birthDate(birthDate),
      website(website),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid artist information.");
    }
}

const EntityId& Artist::getArtistId() const {
    return artistId;
}

const std::string& Artist::getName() const {
    return name;
}

const std::string& Artist::getBiography() const {
    return biography;
}

const std::string& Artist::getCountry() const {
    return country;
}

const Date& Artist::getBirthDate() const {
    return birthDate;
}

const std::string& Artist::getWebsite() const {
    return website;
}

bool Artist::isActive() const {
    return active;
}

void Artist::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Artist name cannot be empty.");
    }

    name = newName;
}

void Artist::updateBiography(const std::string& newBiography) {
    biography = newBiography;
}

void Artist::updateCountry(const std::string& newCountry) {
    country = newCountry;
}

void Artist::updateBirthDate(const Date& newBirthDate) {
    if (!newBirthDate.empty() &&
        !DateTimeUtility::validateDate(newBirthDate)) {
        throw std::invalid_argument("Invalid artist birth date.");
    }

    birthDate = newBirthDate;
}

void Artist::updateWebsite(const std::string& newWebsite) {
    website = newWebsite;
}

void Artist::activate() {
    active = true;
}

void Artist::deactivate() {
    active = false;
}

bool Artist::hasWebsite() const {
    return !website.empty();
}

bool Artist::hasBirthDate() const {
    return !birthDate.empty();
}

bool Artist::isValid() const {
    const bool validBirthDate =
        birthDate.empty() || DateTimeUtility::validateDate(birthDate);

    return !artistId.empty() && !name.empty() && validBirthDate;
}
