#ifndef ARTIST_H
#define ARTIST_H

#include "Types.h"

#include <string>

class Artist {
private:
    EntityId artistId;
    std::string name;
    std::string biography;
    std::string country;
    Date birthDate;
    std::string website;
    bool active;

public:
    Artist(const EntityId& artistId,
           const std::string& name,
           const std::string& biography = "",
           const std::string& country = "",
           const Date& birthDate = "",
           const std::string& website = "",
           bool active = true);

    const EntityId& getArtistId() const;
    const std::string& getName() const;
    const std::string& getBiography() const;
    const std::string& getCountry() const;
    const Date& getBirthDate() const;
    const std::string& getWebsite() const;
    bool isActive() const;

    void updateName(const std::string& newName);
    void updateBiography(const std::string& newBiography);
    void updateCountry(const std::string& newCountry);
    void updateBirthDate(const Date& newBirthDate);
    void updateWebsite(const std::string& newWebsite);

    void activate();
    void deactivate();

    bool hasWebsite() const;
    bool hasBirthDate() const;
    bool isValid() const;
};

#endif
