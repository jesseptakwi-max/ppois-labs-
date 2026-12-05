#include "SearchResult.h"

#include <algorithm>
#include <stdexcept>

void SearchResult::addRecordingId(const EntityId& recordingId) {
    if (recordingId.empty()) {
        throw std::invalid_argument("Recording ID cannot be empty.");
    }

    if (containsRecording(recordingId)) {
        throw std::invalid_argument("Recording is already in the search results.");
    }

    recordingIds.push_back(recordingId);
}

bool SearchResult::removeRecordingId(const EntityId& recordingId) {
    const auto found = std::find(
        recordingIds.begin(), recordingIds.end(), recordingId
    );

    if (found == recordingIds.end()) {
        return false;
    }

    recordingIds.erase(found);
    return true;
}

bool SearchResult::containsRecording(const EntityId& recordingId) const {
    return std::find(
        recordingIds.begin(), recordingIds.end(), recordingId
    ) != recordingIds.end();
}

const std::vector<EntityId>& SearchResult::getRecordingIds() const {
    return recordingIds;
}

std::size_t SearchResult::getResultCount() const {
    return recordingIds.size();
}

bool SearchResult::isEmpty() const {
    return recordingIds.empty();
}

bool SearchResult::isValid() const {
    for (std::size_t i = 0; i < recordingIds.size(); ++i) {
        if (recordingIds[i].empty()) {
            return false;
        }

        for (std::size_t j = i + 1; j < recordingIds.size(); ++j) {
            if (recordingIds[i] == recordingIds[j]) {
                return false;
            }
        }
    }

    return true;
}

void SearchResult::clear() {
    recordingIds.clear();
}
