#ifndef COLLECTION_GROUP_H
#define COLLECTION_GROUP_H

#include "Types.h"

#include <string>
#include <vector>

class CollectionGroup {
private:
    EntityId groupId;
    std::string name;
    std::string description;
    std::vector<EntityId> recordingIds;
    bool active;

    bool containsId(const EntityId& id) const;

public:
    CollectionGroup(
        const EntityId& groupId,
        const std::string& name,
        const std::string& description = "",
        bool active = true
    );

    const EntityId& getGroupId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<EntityId>& getRecordingIds() const;
    bool isActive() const;

    void updateName(const std::string& newName);
    void updateDescription(const std::string& newDescription);

    void addRecording(const EntityId& recordingId);
    void removeRecording(const EntityId& recordingId);
    void clearRecordings();

    void activate();
    void deactivate();

    bool containsRecording(const EntityId& recordingId) const;
    bool hasRecordings() const;
    std::size_t getRecordingCount() const;
    bool isValid() const;
};

#endif
