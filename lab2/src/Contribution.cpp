#include "Contribution.h"

#include <stdexcept>

namespace {
bool isValidRole(ContributionRole role) {
    switch (role) {
        case ContributionRole::Singer:
        case ContributionRole::Composer:
        case ContributionRole::Songwriter:
        case ContributionRole::Producer:
        case ContributionRole::Instrumentalist:
        case ContributionRole::Arranger:
        case ContributionRole::Other:
            return true;
    }

    return false;
}
}

Contribution::Contribution(
    const EntityId& contributionId,
    const EntityId& recordingId,
    const EntityId& contributorId,
    ContributionRole role,
    const std::string& contributionDescription)
    : contributionId(contributionId),
      recordingId(recordingId),
      contributorId(contributorId),
      role(role),
      contributionDescription(contributionDescription) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid contribution information.");
    }
}

const EntityId& Contribution::getContributionId() const {
    return contributionId;
}

const EntityId& Contribution::getRecordingId() const {
    return recordingId;
}

const EntityId& Contribution::getContributorId() const {
    return contributorId;
}

ContributionRole Contribution::getRole() const {
    return role;
}

const std::string& Contribution::getDescription() const {
    return contributionDescription;
}

void Contribution::updateRole(ContributionRole newRole) {
    if (!isValidRole(newRole)) {
        throw std::invalid_argument("Invalid contribution role.");
    }

    role = newRole;
}

void Contribution::updateDescription(
    const std::string& newDescription) {
    contributionDescription = newDescription;
}

bool Contribution::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool Contribution::matchesContributor(const EntityId& id) const {
    return contributorId == id;
}

bool Contribution::hasDescription() const {
    return !contributionDescription.empty();
}

bool Contribution::isValid() const {
    return !contributionId.empty() &&
           !recordingId.empty() &&
           !contributorId.empty() &&
           isValidRole(role);
}
