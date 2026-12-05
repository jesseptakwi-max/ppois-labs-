#ifndef CONTRIBUTOR_SERVICE_H
#define CONTRIBUTOR_SERVICE_H

#include "AudioCollection.h"

#include <cstddef>
#include <string>
#include <vector>

class ContributorService {
public:
    void addContributor(AudioCollection& collection,
                       const Contributor& contributor) const;
    void removeContributor(AudioCollection& collection,
                           const EntityId& contributorId) const;

    const Contributor* findContributor(
        const AudioCollection& collection,
        const EntityId& contributorId
    ) const;

    const std::vector<Contributor>& getAllContributors(
        const AudioCollection& collection
    ) const;

    std::size_t getContributorCount(
        const AudioCollection& collection
    ) const;

    void updateName(AudioCollection& collection, const EntityId& id,
                    const std::string& name) const;
    void updateBiography(AudioCollection& collection, const EntityId& id,
                         const std::string& biography) const;
    void updateContactInformation(AudioCollection& collection,
                                  const EntityId& id,
                                  const std::string& contact) const;
    void updateCountry(AudioCollection& collection, const EntityId& id,
                       const std::string& country) const;

private:
    Contributor& requireContributor(
        AudioCollection& collection,
        const EntityId& contributorId
    ) const;

    void replaceContributor(
        AudioCollection& collection,
        const Contributor& contributor
    ) const;
};

#endif
