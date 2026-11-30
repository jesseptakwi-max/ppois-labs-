#include "ContributorService.h"

#include "Exceptions.h"
#include "ValidationService.h"

void ContributorService::addContributor(
    AudioCollection& collection,
    const Contributor& contributor
) const {
    if (!contributor.isValid()) {
        throw AudioCollectionException("Cannot add an invalid contributor.");
    }

    if (collection.findContributor(contributor.getContributorId())) {
        throw AudioCollectionException("Contributor ID already exists.");
    }

    collection.addContributor(contributor);
}

void ContributorService::removeContributor(
    AudioCollection& collection,
    const EntityId& contributorId
) const {
    if (!collection.findContributor(contributorId)) {
        throw AudioCollectionException("Contributor not found.");
    }

    AudioCollection candidate = collection;
    candidate.removeContributor(contributorId);

    ValidationService validator;
    if (!validator.validate(candidate).isValid()) {
        throw AudioCollectionException(
            "Cannot remove a contributor who is still referenced."
        );
    }

    collection.removeContributor(contributorId);
}

const Contributor* ContributorService::findContributor(
    const AudioCollection& collection,
    const EntityId& contributorId
) const {
    return collection.findContributor(contributorId);
}

const std::vector<Contributor>& ContributorService::getAllContributors(
    const AudioCollection& collection
) const {
    return collection.getContributors();
}

std::size_t ContributorService::getContributorCount(
    const AudioCollection& collection
) const {
    return collection.getContributors().size();
}

Contributor& ContributorService::requireContributor(
    AudioCollection& collection,
    const EntityId& contributorId
) const {
    Contributor* contributor = collection.findContributor(contributorId);

    if (!contributor) {
        throw AudioCollectionException("Contributor not found.");
    }

    return *contributor;
}

void ContributorService::replaceContributor(
    AudioCollection& collection,
    const Contributor& contributor
) const {
    collection.removeContributor(contributor.getContributorId());
    collection.addContributor(contributor);
}

void ContributorService::updateName(
    AudioCollection& collection, const EntityId& id,
    const std::string& name
) const {
    Contributor updated = requireContributor(collection, id);
    updated.updateName(name);
    replaceContributor(collection, updated);
}

void ContributorService::updateBiography(
    AudioCollection& collection, const EntityId& id,
    const std::string& biography
) const {
    Contributor updated = requireContributor(collection, id);
    updated.updateBiography(biography);
    replaceContributor(collection, updated);
}

void ContributorService::updateContactInformation(
    AudioCollection& collection, const EntityId& id,
    const std::string& contact
) const {
    Contributor updated = requireContributor(collection, id);
    updated.updateContactInformation(contact);
    replaceContributor(collection, updated);
}

void ContributorService::updateCountry(
    AudioCollection& collection, const EntityId& id,
    const std::string& country
) const {
    Contributor updated = requireContributor(collection, id);
    updated.updateCountry(country);
    replaceContributor(collection, updated);
}
