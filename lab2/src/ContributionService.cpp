#include "ContributionService.h"

#include "Exceptions.h"
#include "ValidationService.h"

void ContributionService::addContribution(
    AudioCollection& collection,
    const Contribution& contribution
) const {
    if (!contribution.isValid()) {
        throw AudioCollectionException("Cannot add an invalid contribution.");
    }

    if (collection.findContribution(contribution.getContributionId())) {
        throw AudioCollectionException("Contribution ID already exists.");
    }

    AudioCollection candidate = collection;
    candidate.addContribution(contribution);

    ValidationService validator;
    if (!validator.validate(candidate).isValid()) {
        throw AudioCollectionException(
            "Contribution references a missing recording or contributor."
        );
    }

    collection.addContribution(contribution);
}

void ContributionService::removeContribution(
    AudioCollection& collection,
    const EntityId& contributionId
) const {
    if (!collection.findContribution(contributionId)) {
        throw AudioCollectionException("Contribution not found.");
    }

    collection.removeContribution(contributionId);
}

const Contribution* ContributionService::findContribution(
    const AudioCollection& collection,
    const EntityId& contributionId
) const {
    return collection.findContribution(contributionId);
}

const std::vector<Contribution>& ContributionService::getAllContributions(
    const AudioCollection& collection
) const {
    return collection.getContributions();
}

std::vector<Contribution> ContributionService::findByRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    std::vector<Contribution> matches;

    for (const Contribution& contribution : collection.getContributions()) {
        if (contribution.matchesRecording(recordingId)) {
            matches.push_back(contribution);
        }
    }

    return matches;
}

std::vector<Contribution> ContributionService::findByContributor(
    const AudioCollection& collection,
    const EntityId& contributorId
) const {
    std::vector<Contribution> matches;

    for (const Contribution& contribution : collection.getContributions()) {
        if (contribution.matchesContributor(contributorId)) {
            matches.push_back(contribution);
        }
    }

    return matches;
}

std::size_t ContributionService::getContributionCount(
    const AudioCollection& collection
) const {
    return collection.getContributions().size();
}

Contribution& ContributionService::requireContribution(
    AudioCollection& collection,
    const EntityId& contributionId
) const {
    Contribution* contribution = collection.findContribution(contributionId);

    if (!contribution) {
        throw AudioCollectionException("Contribution not found.");
    }

    return *contribution;
}

void ContributionService::replaceContribution(
    AudioCollection& collection,
    const Contribution& contribution
) const {
    collection.removeContribution(contribution.getContributionId());
    collection.addContribution(contribution);
}

void ContributionService::updateRole(
    AudioCollection& collection, const EntityId& id,
    ContributionRole role
) const {
    Contribution updated = requireContribution(collection, id);
    updated.updateRole(role);

    if (!updated.isValid()) {
        throw AudioCollectionException("Updated contribution is invalid.");
    }

    replaceContribution(collection, updated);
}

void ContributionService::updateDescription(
    AudioCollection& collection, const EntityId& id,
    const std::string& description
) const {
    Contribution updated = requireContribution(collection, id);
    updated.updateDescription(description);

    if (!updated.isValid()) {
        throw AudioCollectionException("Updated contribution is invalid.");
    }

    replaceContribution(collection, updated);
}
