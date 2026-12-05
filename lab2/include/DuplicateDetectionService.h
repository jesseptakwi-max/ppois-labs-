#ifndef DUPLICATE_DETECTION_SERVICE_H
#define DUPLICATE_DETECTION_SERVICE_H

#include "AudioCollection.h"
#include "DuplicateMatch.h"

#include <string>
#include <vector>

class DuplicateDetectionService {
private:
    static std::string normalizeTitle(const std::string& title);
    static bool shareArtist(
        const AudioRecording& first,
        const AudioRecording& second,
        const AudioCollection& collection
    );

public:
    std::vector<DuplicateMatch> findDuplicates(
        const AudioCollection& collection
    ) const;

    std::vector<DuplicateMatch> findDuplicatesFor(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;
};

#endif
