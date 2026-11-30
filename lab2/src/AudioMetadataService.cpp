#include "AudioMetadataService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void AudioMetadataService::addMetadata(
    AudioCollection& collection,
    const AudioMetadata& metadata
) const {
    if (!metadata.isValid()) {
        throw AudioCollectionException("Cannot add invalid audio metadata.");
    }

    if (collection.findMetadata(metadata.getMetadataId())) {
        throw AudioCollectionException(
            "Metadata " + metadata.getMetadataId() + " already exists."
        );
    }

    collection.addMetadata(metadata);
}

void AudioMetadataService::removeMetadata(
    AudioCollection& collection,
    const EntityId& metadataId
) const {
    if (!collection.findMetadata(metadataId)) {
        throw AudioCollectionException(
            "Metadata " + metadataId + " not found."
        );
    }

    AudioCollection candidate = collection;
    candidate.removeMetadata(metadataId);

    ValidationService validator;
    const ValidationResult result = validator.validate(candidate);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Cannot remove metadata because it is still referenced."
        );
    }

    collection.removeMetadata(metadataId);
}

const AudioMetadata* AudioMetadataService::findMetadata(
    const AudioCollection& collection,
    const EntityId& metadataId
) const {
    return collection.findMetadata(metadataId);
}

const std::vector<AudioMetadata>& AudioMetadataService::getAllMetadata(
    const AudioCollection& collection
) const {
    return collection.getMetadata();
}

std::size_t AudioMetadataService::getMetadataCount(
    const AudioCollection& collection
) const {
    return collection.getMetadata().size();
}

AudioMetadata& AudioMetadataService::requireMetadata(
    AudioCollection& collection,
    const EntityId& metadataId
) const {
    AudioMetadata* metadata = collection.findMetadata(metadataId);

    if (!metadata) {
        throw AudioCollectionException(
            "Metadata " + metadataId + " not found."
        );
    }

    return *metadata;
}

void AudioMetadataService::replaceMetadata(
    AudioCollection& collection,
    const AudioMetadata& metadata
) const {
    collection.removeMetadata(metadata.getMetadataId());
    collection.addMetadata(metadata);
}

void AudioMetadataService::updateTitle(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& title
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);

    try {
        updated.updateTitle(title);
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceMetadata(collection, updated);
}

void AudioMetadataService::updateSubtitle(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& subtitle
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);
    updated.updateSubtitle(subtitle);
    replaceMetadata(collection, updated);
}

void AudioMetadataService::updateCopyright(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& copyright
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);
    updated.updateCopyright(copyright);
    replaceMetadata(collection, updated);
}

void AudioMetadataService::updatePublisher(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& publisher
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);
    updated.updatePublisher(publisher);
    replaceMetadata(collection, updated);
}

void AudioMetadataService::updateComposer(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& composer
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);
    updated.updateComposer(composer);
    replaceMetadata(collection, updated);
}

void AudioMetadataService::updateYear(
    AudioCollection& collection,
    const EntityId& metadataId,
    int year
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);

    try {
        updated.updateYear(year);
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceMetadata(collection, updated);
}

void AudioMetadataService::updateComments(
    AudioCollection& collection,
    const EntityId& metadataId,
    const std::string& comments
) const {
    AudioMetadata updated = requireMetadata(collection, metadataId);
    updated.updateComments(comments);
    replaceMetadata(collection, updated);
}
