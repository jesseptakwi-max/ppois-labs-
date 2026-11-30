#ifndef DUPLICATE_MATCH_H
#define DUPLICATE_MATCH_H

#include "Types.h"

#include <string>
#include <vector>

class DuplicateMatch {
private:
    EntityId firstRecordingId;
    EntityId secondRecordingId;
    int similarityScore;
    std::vector<std::string> reasons;

public:
    DuplicateMatch(const EntityId& firstRecordingId,
                   const EntityId& secondRecordingId,
                   int similarityScore,
                   const std::vector<std::string>& reasons);

    const EntityId& getFirstRecordingId() const;
    const EntityId& getSecondRecordingId() const;
    int getSimilarityScore() const;
    const std::vector<std::string>& getReasons() const;

    bool isHighConfidence() const;
    bool isValid() const;
};

#endif
