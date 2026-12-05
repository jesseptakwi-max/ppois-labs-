#include "PlaylistEntry.h"

#include <stdexcept>

PlaylistEntry::PlaylistEntry(
    const EntityId& entryId,
    const EntityId& recordingId,
    int position,
    const std::string& note)
    : entryId(entryId),
      recordingId(recordingId),
      position(position),
      note(note) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid playlist entry information.");
    }
}

const EntityId& PlaylistEntry::getEntryId() const {
    return entryId;
}

const EntityId& PlaylistEntry::getRecordingId() const {
    return recordingId;
}

int PlaylistEntry::getPosition() const {
    return position;
}

const std::string& PlaylistEntry::getNote() const {
    return note;
}

void PlaylistEntry::updatePosition(int newPosition) {
    if (newPosition <= 0) {
        throw std::invalid_argument("Playlist position must be positive.");
    }

    position = newPosition;
}

void PlaylistEntry::updateNote(const std::string& newNote) {
    note = newNote;
}

bool PlaylistEntry::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool PlaylistEntry::occupiesPosition(int value) const {
    return position == value;
}

bool PlaylistEntry::hasNote() const {
    return !note.empty();
}

bool PlaylistEntry::isValid() const {
    return !entryId.empty() &&
           !recordingId.empty() &&
           position > 0;
}
