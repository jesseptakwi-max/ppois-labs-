#include "SearchService.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>

namespace {

std::string toLower(const std::string& value) {
    std::string result = value;

    std::transform(
        result.begin(),
        result.end(),
        result.begin(),
        [](unsigned char character) {
            return static_cast<char>(std::tolower(character));
        }
    );

    return result;
}

bool containsText(
    const std::string& source,
    const std::string& query
) {
    return toLower(source).find(toLower(query)) != std::string::npos;
}

bool matchesText(
    const AudioRecording& recording,
    const SearchCriteria& criteria
) {
    if (!criteria.hasTextQuery()) {
        return true;
    }

    const std::string& query = criteria.getTextQuery();

    return containsText(recording.getTitle(), query)
        || containsText(recording.getDescription(), query)
        || containsText(recording.getLanguage(), query);
}

bool matchesRelationships(
    const AudioRecording& recording,
    const SearchCriteria& criteria
) {
    if (criteria.hasArtistFilter()
        && !recording.hasArtist(criteria.getArtistId())) {
        return false;
    }

    if (criteria.hasGenreFilter()
        && !recording.hasGenre(criteria.getGenreId())) {
        return false;
    }

    if (criteria.hasTagFilter()
        && !recording.hasTag(criteria.getTagId())) {
        return false;
    }

    return true;
}

bool matchesFormat(
    const AudioCollection& collection,
    const AudioRecording& recording,
    const SearchCriteria& criteria
) {
    if (!criteria.hasFormatFilter()) {
        return true;
    }

    if (!recording.hasFile()) {
        return false;
    }

    const AudioFile* file =
        collection.findAudioFile(recording.getFileId());

    return file != nullptr
        && file->getFormat() == criteria.getFormat();
}

bool matchesDuration(
    const AudioRecording& recording,
    const SearchCriteria& criteria
) {
    if (recording.getDuration() < criteria.getMinimumDuration()) {
        return false;
    }

    const Duration maximum = criteria.getMaximumDuration();

    return maximum == 0 || recording.getDuration() <= maximum;
}

bool matchesRecording(
    const AudioCollection& collection,
    const AudioRecording& recording,
    const SearchCriteria& criteria
) {
    if (!criteria.includesArchived() && recording.isArchived()) {
        return false;
    }

    if (criteria.isFavoritesOnly() && !recording.isFavorite()) {
        return false;
    }

    return matchesText(recording, criteria)
        && matchesRelationships(recording, criteria)
        && matchesFormat(collection, recording, criteria)
        && matchesDuration(recording, criteria);
}

} // namespace

SearchResult SearchService::search(
    const AudioCollection& collection,
    const SearchCriteria& criteria
) const {
    if (!criteria.isValid()) {
        throw std::invalid_argument("Search criteria are invalid.");
    }

    SearchResult result;

    for (const AudioRecording& recording : collection.getRecordings()) {
        if (matchesRecording(collection, recording, criteria)) {
            result.addRecordingId(recording.getRecordingId());
        }
    }

    return result;
}
