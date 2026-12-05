#include "Playlist.h"

#include <algorithm>
#include <stdexcept>

Playlist::Playlist(
    const EntityId& playlistId,
    const std::string& name,
    const std::string& description,
    bool active)
    : playlistId(playlistId),
      name(name),
      description(description),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid playlist information.");
    }
}

const EntityId& Playlist::getPlaylistId() const {
    return playlistId;
}

const std::string& Playlist::getName() const {
    return name;
}

const std::string& Playlist::getDescription() const {
    return description;
}

const std::vector<PlaylistEntry>& Playlist::getEntries() const {
    return entries;
}

bool Playlist::isActive() const {
    return active;
}

void Playlist::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Playlist name cannot be empty.");
    }

    name = newName;
}

void Playlist::updateDescription(const std::string& newDescription) {
    description = newDescription;
}

void Playlist::addEntry(const PlaylistEntry& entry) {
    if (!entry.isValid()) {
        throw std::invalid_argument("Cannot add an invalid playlist entry.");
    }

    if (containsEntryId(entry.getEntryId())) {
        throw std::invalid_argument("Playlist entry ID already exists.");
    }

    if (containsRecording(entry.getRecordingId())) {
        throw std::invalid_argument("Recording is already in this playlist.");
    }

    if (entry.getPosition() > static_cast<int>(entries.size()) + 1) {
        throw std::invalid_argument("Playlist position is out of range.");
    }

    const auto position = entries.begin() + entry.getPosition() - 1;
    entries.insert(position, entry);
    normalizePositions();
}

void Playlist::removeEntry(const EntityId& entryId) {
    const int index = findEntryIndex(entryId);

    if (index < 0) {
        throw std::invalid_argument("Playlist entry was not found.");
    }

    entries.erase(entries.begin() + index);
    normalizePositions();
}

void Playlist::moveEntry(
    const EntityId& entryId,
    int newPosition) {
    const int oldIndex = findEntryIndex(entryId);

    if (oldIndex < 0) {
        throw std::invalid_argument("Playlist entry was not found.");
    }

    if (newPosition <= 0 ||
        newPosition > static_cast<int>(entries.size())) {
        throw std::invalid_argument("New playlist position is invalid.");
    }

    PlaylistEntry movedEntry = entries[oldIndex];
    entries.erase(entries.begin() + oldIndex);

    entries.insert(
        entries.begin() + newPosition - 1,
        movedEntry
    );

    normalizePositions();
}

void Playlist::clearEntries() {
    entries.clear();
}

const PlaylistEntry* Playlist::findEntry(
    const EntityId& entryId) const {
    const int index = findEntryIndex(entryId);

    if (index < 0) {
        return nullptr;
    }

    return &entries[index];
}

bool Playlist::hasEntries() const {
    return !entries.empty();
}

std::size_t Playlist::getEntryCount() const {
    return entries.size();
}

bool Playlist::containsRecordingId(
    const EntityId& recordingId) const {
    return containsRecording(recordingId);
}

void Playlist::activate() {
    active = true;
}

void Playlist::deactivate() {
    active = false;
}

bool Playlist::isValid() const {
    return !playlistId.empty() && !name.empty();
}

int Playlist::findEntryIndex(const EntityId& entryId) const {
    for (std::size_t index = 0; index < entries.size(); ++index) {
        if (entries[index].getEntryId() == entryId) {
            return static_cast<int>(index);
        }
    }

    return -1;
}

bool Playlist::containsRecording(
    const EntityId& recordingId) const {
    return std::any_of(
        entries.begin(),
        entries.end(),
        [&recordingId](const PlaylistEntry& entry) {
            return entry.matchesRecording(recordingId);
        }
    );
}

bool Playlist::containsEntryId(const EntityId& entryId) const {
    return findEntryIndex(entryId) >= 0;
}

void Playlist::normalizePositions() {
    for (std::size_t index = 0; index < entries.size(); ++index) {
        entries[index].updatePosition(static_cast<int>(index) + 1);
    }
}
