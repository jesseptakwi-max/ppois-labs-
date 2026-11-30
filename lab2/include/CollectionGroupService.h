#ifndef COLLECTION_GROUP_SERVICE_H
#define COLLECTION_GROUP_SERVICE_H

#include "AudioCollection.h"
#include "CollectionGroup.h"

#include <cstddef>
#include <vector>

class CollectionGroupService {
public:
    void addGroup(
        AudioCollection& collection,
        const CollectionGroup& group
    ) const;

    void removeGroup(
        AudioCollection& collection,
        const EntityId& groupId
    ) const;

    const CollectionGroup* findGroup(
        const AudioCollection& collection,
        const EntityId& groupId
    ) const;

    const std::vector<CollectionGroup>& getAllGroups(
        const AudioCollection& collection
    ) const;

    std::size_t getGroupCount(const AudioCollection& collection) const;

    void updateName(
        AudioCollection& collection,
        const EntityId& groupId,
        const std::string& name
    ) const;

    void updateDescription(
        AudioCollection& collection,
        const EntityId& groupId,
        const std::string& description
    ) const;

    void addRecording(
        AudioCollection& collection,
        const EntityId& groupId,
        const EntityId& recordingId
    ) const;

    void removeRecording(
        AudioCollection& collection,
        const EntityId& groupId,
        const EntityId& recordingId
    ) const;

    void activateGroup(
        AudioCollection& collection,
        const EntityId& groupId
    ) const;

    void deactivateGroup(
        AudioCollection& collection,
        const EntityId& groupId
    ) const;

private:
    CollectionGroup& requireGroup(
        AudioCollection& collection,
        const EntityId& groupId
    ) const;
};

#endif
