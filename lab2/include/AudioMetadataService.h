#ifndef AUDIO_METADATA_SERVICE_H
#define AUDIO_METADATA_SERVICE_H

#include "AudioCollection.h"
#include "AudioMetadata.h"

#include <cstddef>
#include <vector>

class AudioMetadataService {
public:
    void addMetadata(AudioCollection& collection,
                     const AudioMetadata& metadata) const;
    void removeMetadata(AudioCollection& collection,
                        const EntityId& metadataId) const;

    const AudioMetadata* findMetadata(
        const AudioCollection& collection,
        const EntityId& metadataId
    ) const;

    const std::vector<AudioMetadata>& getAllMetadata(
        const AudioCollection& collection
    ) const;

    std::size_t getMetadataCount(
        const AudioCollection& collection
    ) const;

    void updateTitle(AudioCollection& collection,
                     const EntityId& metadataId,
                     const std::string& title) const;
    void updateSubtitle(AudioCollection& collection,
                        const EntityId& metadataId,
                        const std::string& subtitle) const;
    void updateCopyright(AudioCollection& collection,
                         const EntityId& metadataId,
                         const std::string& copyright) const;
    void updatePublisher(AudioCollection& collection,
                         const EntityId& metadataId,
                         const std::string& publisher) const;
    void updateComposer(AudioCollection& collection,
                        const EntityId& metadataId,
                        const std::string& composer) const;
    void updateYear(AudioCollection& collection,
                    const EntityId& metadataId,
                    int year) const;
    void updateComments(AudioCollection& collection,
                        const EntityId& metadataId,
                        const std::string& comments) const;

private:
    AudioMetadata& requireMetadata(
        AudioCollection& collection,
        const EntityId& metadataId
    ) const;

    void replaceMetadata(
        AudioCollection& collection,
        const AudioMetadata& metadata
    ) const;
};

#endif
