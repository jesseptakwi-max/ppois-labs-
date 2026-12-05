#include "CollectionGroup.h"

#include <algorithm>
#include <stdexcept>

CollectionGroup::CollectionGroup(
    const EntityId& groupId,
    const std::string& name,
    const std::string& description,
    bool active)
    : groupId(groupId),
      name(name),
      description(description),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid collection group information.");
    }
}

const EntityId& CollectionGroup::getGroupId() const {
    return groupId;
}

const std::string& CollectionGroup::getName() const {
    return name;
}

const std::string& CollectionGroup::getDescription() const {
    return description;
}

const std::vector<EntityId>& CollectionGroup::getRecordingIds() const {
    return recordingIds;
}

bool CollectionGroup::isActive() const {
    return active;
}

void CollectionGroup::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Collection group name cannot be empty.");
    }

    name = newName;
}

void CollectionGroup::updateDescription(
    const std::string& newDescription) {
    description = newDescription;
}

void CollectionGroup::addRecording(const EntityId& recordingId) {
    if (recordingId.empty()) {
        throw std::invalid_argument("Recording ID cannot be empty.");
    }

    if (containsId(recordingId)) {
        throw std::invalid_argument("Recording is already in this group.");
    }

    recordingIds.push_back(recordingId);
}

void CollectionGroup::removeRecording(const EntityId& recordingId) {
    const auto iterator = std::find(
        recordingIds.begin(),
        recordingIds.end(),
        recordingId
    );

    if (iterator == recordingIds.end()) {
        throw std::invalid_argument("Recording is not in this group.");
    }

    recordingIds.erase(iterator);
}

void CollectionGroup::clearRecordings() {
    recordingIds.clear();
}

void CollectionGroup::activate() {
    active = true;
}

void CollectionGroup::deactivate() {
    active = false;
}

bool CollectionGroup::containsRecording(
    const EntityId& recordingId) const {
    return containsId(recordingId);
}

bool CollectionGroup::hasRecordings() const {
    return !recordingIds.empty();
}

std::size_t CollectionGroup::getRecordingCount() const {
    return recordingIds.size();
}

bool CollectionGroup::isValid() const {
    return !groupId.empty() && !name.empty();
}

bool CollectionGroup::containsId(const EntityId& id) const {
    return std::find(
        recordingIds.begin(),
        recordingIds.end(),
        id
    ) != recordingIds.end();
}
