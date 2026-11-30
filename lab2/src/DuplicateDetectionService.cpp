#include "DuplicateDetectionService.h"

#include <cctype>

std::string DuplicateDetectionService::normalizeTitle(
    const std::string& title
) {
    std::string normalized;

    for (unsigned char character : title) {
        if (std::isalnum(character)) {
            normalized += static_cast<char>(std::tolower(character));
        } else if (!normalized.empty() && normalized.back() != ' ') {
            normalized += ' ';
        }
    }

    if (!normalized.empty() && normalized.back() == ' ') {
        normalized.pop_back();
    }

    return normalized;
}

bool DuplicateDetectionService::shareArtist(
    const AudioRecording& first,
    const AudioRecording& second,
    const AudioCollection& collection
) {
    for (const EntityId& firstId : first.getArtistIds()) {
        const Artist* firstArtist = collection.findArtist(firstId);

        if (firstArtist == nullptr) {
            continue;
        }

        const std::string firstName = normalizeTitle(firstArtist->getName());

        for (const EntityId& secondId : second.getArtistIds()) {
            const Artist* secondArtist = collection.findArtist(secondId);

            if (secondArtist == nullptr) {
                continue;
            }

            if (firstName == normalizeTitle(secondArtist->getName())) {
                return true;
            }
        }
    }

    return false;
}

std::vector<DuplicateMatch> DuplicateDetectionService::findDuplicates(
    const AudioCollection& collection
) const {
    std::vector<DuplicateMatch> matches;
    const auto& recordings = collection.getRecordings();

    for (std::size_t firstIndex = 0;
         firstIndex < recordings.size();
         ++firstIndex) {
        for (std::size_t secondIndex = firstIndex + 1;
             secondIndex < recordings.size();
             ++secondIndex) {
            const AudioRecording& first = recordings[firstIndex];
            const AudioRecording& second = recordings[secondIndex];

            if (normalizeTitle(first.getTitle())
                != normalizeTitle(second.getTitle())) {
                continue;
            }

            const bool matchingArtist = shareArtist(
                first,
                second,
                collection
            );

            const int score = matchingArtist ? 100 : 75;
            const std::string reason = matchingArtist
                ? "Matching title and artist."
                : "Matching title; artist match not found.";

            matches.emplace_back(
                first.getRecordingId(),
                second.getRecordingId(),
                score,
                std::vector<std::string>{reason}
            );
        }
    }

    return matches;
}

std::vector<DuplicateMatch> DuplicateDetectionService::findDuplicatesFor(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    const AudioRecording* target = collection.findRecording(recordingId);

    if (target == nullptr) {
        return {};
    }

    std::vector<DuplicateMatch> matches;
    const std::string targetTitle = normalizeTitle(target->getTitle());

    for (const AudioRecording& candidate : collection.getRecordings()) {
        if (candidate.getRecordingId() == recordingId) {
            continue;
        }

        if (normalizeTitle(candidate.getTitle()) != targetTitle) {
            continue;
        }

        const bool matchingArtist = shareArtist(
            *target,
            candidate,
            collection
        );

        const int score = matchingArtist ? 100 : 75;
        const std::string reason = matchingArtist
            ? "Matching title and artist."
            : "Matching title; artist match not found.";

        matches.emplace_back(
            target->getRecordingId(),
            candidate.getRecordingId(),
            score,
            std::vector<std::string>{reason}
        );
    }

    return matches;
}
