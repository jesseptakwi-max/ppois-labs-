#include "DuplicateMatch.h"

#include <stdexcept>

DuplicateMatch::DuplicateMatch(
    const EntityId& firstRecordingId,
    const EntityId& secondRecordingId,
    int similarityScore,
    const std::vector<std::string>& reasons
)
    : firstRecordingId(firstRecordingId),
      secondRecordingId(secondRecordingId),
      similarityScore(similarityScore),
      reasons(reasons) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid duplicate match information.");
    }
}

const EntityId& DuplicateMatch::getFirstRecordingId() const {
    return firstRecordingId;
}

const EntityId& DuplicateMatch::getSecondRecordingId() const {
    return secondRecordingId;
}

int DuplicateMatch::getSimilarityScore() const {
    return similarityScore;
}

const std::vector<std::string>& DuplicateMatch::getReasons() const {
    return reasons;
}

bool DuplicateMatch::isHighConfidence() const {
    return similarityScore >= 90;
}

bool DuplicateMatch::isValid() const {
    return !firstRecordingId.empty()
        && !secondRecordingId.empty()
        && firstRecordingId != secondRecordingId
        && similarityScore >= 0
        && similarityScore <= 100
        && !reasons.empty();
}
