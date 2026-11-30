#include "CollectionGroupService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void CollectionGroupService::addGroup(
    AudioCollection& collection,
    const CollectionGroup& group
) const {
    if (!group.isValid()) {
        throw AudioCollectionException("Invalid collection group.");
    }

    if (collection.findCollectionGroup(group.getGroupId()) != nullptr) {
        throw AudioCollectionException("Collection group already exists.");
    }

    AudioCollection candidate = collection;
    candidate.addCollectionGroup(group);

    const ValidationResult result = ValidationService().validate(candidate);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Collection group contains invalid references."
        );
    }

    collection.addCollectionGroup(group);
}

void CollectionGroupService::removeGroup(
    AudioCollection& collection,
    const EntityId& groupId
) const {
    requireGroup(collection, groupId);
    collection.removeCollectionGroup(groupId);
}

const CollectionGroup* CollectionGroupService::findGroup(
    const AudioCollection& collection,
    const EntityId& groupId
) const {
    return collection.findCollectionGroup(groupId);
}

const std::vector<CollectionGroup>& CollectionGroupService::getAllGroups(
    const AudioCollection& collection
) const {
    return collection.getCollectionGroups();
}

std::size_t CollectionGroupService::getGroupCount(
    const AudioCollection& collection
) const {
    return collection.getCollectionGroups().size();
}

void CollectionGroupService::updateName(
    AudioCollection& collection,
    const EntityId& groupId,
    const std::string& name
) const {
    requireGroup(collection, groupId).updateName(name);
}

void CollectionGroupService::updateDescription(
    AudioCollection& collection,
    const EntityId& groupId,
    const std::string& description
) const {
    requireGroup(collection, groupId).updateDescription(description);
}

void CollectionGroupService::addRecording(
    AudioCollection& collection,
    const EntityId& groupId,
    const EntityId& recordingId
) const {
    if (collection.findRecording(recordingId) == nullptr) {
        throw RecordingNotFoundException("Recording not found.");
    }

    CollectionGroup candidate = requireGroup(collection, groupId);
    candidate.addRecording(recordingId);

    AudioCollection testCollection = collection;
    testCollection.removeCollectionGroup(groupId);
    testCollection.addCollectionGroup(candidate);

    const ValidationResult result =
        ValidationService().validate(testCollection);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Adding the recording would make the group invalid."
        );
    }

    requireGroup(collection, groupId).addRecording(recordingId);
}

void CollectionGroupService::removeRecording(
    AudioCollection& collection,
    const EntityId& groupId,
    const EntityId& recordingId
) const {
    requireGroup(collection, groupId).removeRecording(recordingId);
}

void CollectionGroupService::activateGroup(
    AudioCollection& collection,
    const EntityId& groupId
) const {
    requireGroup(collection, groupId).activate();
}

void CollectionGroupService::deactivateGroup(
    AudioCollection& collection,
    const EntityId& groupId
) const {
    requireGroup(collection, groupId).deactivate();
}

CollectionGroup& CollectionGroupService::requireGroup(
    AudioCollection& collection,
    const EntityId& groupId
) const {
    CollectionGroup* group = collection.findCollectionGroup(groupId);

    if (group == nullptr) {
        throw AudioCollectionException("Collection group not found.");
    }

    return *group;
}
