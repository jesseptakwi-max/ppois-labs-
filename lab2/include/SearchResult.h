#ifndef SEARCH_RESULT_H
#define SEARCH_RESULT_H

#include "Types.h"

#include <cstddef>
#include <vector>

class SearchResult {
public:
    void addRecordingId(const EntityId& recordingId);
    bool removeRecordingId(const EntityId& recordingId);
    bool containsRecording(const EntityId& recordingId) const;

    const std::vector<EntityId>& getRecordingIds() const;
    std::size_t getResultCount() const;

    bool isEmpty() const;
    bool isValid() const;
    void clear();

private:
    std::vector<EntityId> recordingIds;
};

#endif
