#ifndef CONTRIBUTOR_H
#define CONTRIBUTOR_H

#include "Types.h"

#include <string>

class Contributor {
private:
    EntityId contributorId;
    std::string name;
    std::string biography;
    std::string contactInformation;
    std::string country;

public:
    Contributor(const EntityId& contributorId,
                const std::string& name,
                const std::string& biography = "",
                const std::string& contactInformation = "",
                const std::string& country = "");

    const EntityId& getContributorId() const;
    const std::string& getName() const;
    const std::string& getBiography() const;
    const std::string& getContactInformation() const;
    const std::string& getCountry() const;

    void updateName(const std::string& newName);
    void updateBiography(const std::string& newBiography);
    void updateContactInformation(const std::string& newContactInformation);
    void updateCountry(const std::string& newCountry);

    bool hasContactInformation() const;
    bool hasBiography() const;
    bool isValid() const;
};

#endif
