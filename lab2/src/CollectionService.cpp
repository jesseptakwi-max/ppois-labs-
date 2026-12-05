#include "CollectionService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>
#include <string>

void CollectionService::addRecording(
    AudioCollection& collection,
    const AudioRecording& recording
) const {
    if (!recording.isValid()) {
        throw std::invalid_argument("Cannot add an invalid recording.");
    }

    if (collection.findRecording(recording.getRecordingId()) != nullptr) {
        throw DuplicateRecordingException(
            "Recording ID already exists: " + recording.getRecordingId()
        );
    }

    collection.addRecording(recording);
}

void CollectionService::removeRecording(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    if (collection.findRecording(recordingId) == nullptr) {
        throw RecordingNotFoundException(
            "Recording not found: " + recordingId
        );
    }

    AudioCollection candidate = collection;
    candidate.removeRecording(recordingId);

    const ValidationResult result =
        ValidationService().validate(candidate);

    if (result.hasErrors()) {
        throw AudioCollectionException(
            "Recording cannot be removed because other collection "
            "objects still depend on it."
        );
    }

    collection.removeRecording(recordingId);
}

const AudioRecording* CollectionService::findRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    return collection.findRecording(recordingId);
}

const std::vector<AudioRecording>& CollectionService::getAllRecordings(
    const AudioCollection& collection
) const {
    return collection.getRecordings();
}

std::size_t CollectionService::getRecordingCount(
    const AudioCollection& collection
) const {
    return collection.getRecordingCount();
}

AudioRecording& CollectionService::requireRecording(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    AudioRecording* recording = collection.findRecording(recordingId);

    if (recording == nullptr) {
        throw RecordingNotFoundException(
            "Recording not found: " + recordingId
        );
    }

    return *recording;
}

void CollectionService::markFavorite(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    requireRecording(collection, recordingId).markFavorite();
}

void CollectionService::removeFavorite(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    requireRecording(collection, recordingId).removeFavorite();
}

void CollectionService::archiveRecording(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    requireRecording(collection, recordingId).archive();
}

void CollectionService::restoreRecording(
    AudioCollection& collection,
    const EntityId& recordingId
) const {
    requireRecording(collection, recordingId).restore();
}

ValidationResult CollectionService::validateCollection(
    const AudioCollection& collection
) const {
    return ValidationService().validate(collection);
}
