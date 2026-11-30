#ifndef CONTRIBUTION_H
#define CONTRIBUTION_H

#include "Types.h"

#include <string>

class Contribution {
private:
    EntityId contributionId;
    EntityId recordingId;
    EntityId contributorId;
    ContributionRole role;
    std::string contributionDescription;

public:
    Contribution(const EntityId& contributionId,
                 const EntityId& recordingId,
                 const EntityId& contributorId,
                 ContributionRole role,
                 const std::string& contributionDescription = "");

    const EntityId& getContributionId() const;
    const EntityId& getRecordingId() const;
    const EntityId& getContributorId() const;
    ContributionRole getRole() const;
    const std::string& getDescription() const;

    void updateRole(ContributionRole newRole);
    void updateDescription(const std::string& newDescription);

    bool matchesRecording(const EntityId& id) const;
    bool matchesContributor(const EntityId& id) const;
    bool hasDescription() const;
    bool isValid() const;
};

#endif
