#ifndef CONTRIBUTION_SERVICE_H
#define CONTRIBUTION_SERVICE_H

#include "AudioCollection.h"

#include <cstddef>
#include <vector>

class ContributionService {
public:
    void addContribution(AudioCollection& collection,
                         const Contribution& contribution) const;
    void removeContribution(AudioCollection& collection,
                            const EntityId& contributionId) const;

    const Contribution* findContribution(
        const AudioCollection& collection,
        const EntityId& contributionId
    ) const;

    const std::vector<Contribution>& getAllContributions(
        const AudioCollection& collection
    ) const;

    std::vector<Contribution> findByRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    std::vector<Contribution> findByContributor(
        const AudioCollection& collection,
        const EntityId& contributorId
    ) const;

    std::size_t getContributionCount(
        const AudioCollection& collection
    ) const;

    void updateRole(AudioCollection& collection, const EntityId& id,
                    ContributionRole role) const;
    void updateDescription(AudioCollection& collection, const EntityId& id,
                           const std::string& description) const;

private:
    Contribution& requireContribution(
        AudioCollection& collection,
        const EntityId& contributionId
    ) const;

    void replaceContribution(
        AudioCollection& collection,
        const Contribution& contribution
    ) const;
};

#endif
