#ifndef COLLECTION_SERVICE_H
#define COLLECTION_SERVICE_H

#include "AudioCollection.h"
#include "ValidationResult.h"

#include <cstddef>
#include <vector>

class CollectionService {
public:
    void addRecording(
        AudioCollection& collection,
        const AudioRecording& recording
    ) const;

    void removeRecording(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    const AudioRecording* findRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    const std::vector<AudioRecording>& getAllRecordings(
        const AudioCollection& collection
    ) const;

    std::size_t getRecordingCount(
        const AudioCollection& collection
    ) const;

    void markFavorite(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    void removeFavorite(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    void archiveRecording(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    void restoreRecording(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    ValidationResult validateCollection(
        const AudioCollection& collection
    ) const;

private:
    AudioRecording& requireRecording(
        AudioCollection& collection,
        const EntityId& recordingId
    ) const;
};

#endif
