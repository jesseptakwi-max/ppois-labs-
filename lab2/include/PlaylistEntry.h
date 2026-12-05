#ifndef PLAYLIST_ENTRY_H
#define PLAYLIST_ENTRY_H

#include "Types.h"

#include <string>

class PlaylistEntry {
private:
    EntityId entryId;
    EntityId recordingId;
    int position;
    std::string note;

public:
    PlaylistEntry(
        const EntityId& entryId,
        const EntityId& recordingId,
        int position,
        const std::string& note = ""
    );

    const EntityId& getEntryId() const;
    const EntityId& getRecordingId() const;
    int getPosition() const;
    const std::string& getNote() const;

    void updatePosition(int newPosition);
    void updateNote(const std::string& newNote);

    bool matchesRecording(const EntityId& id) const;
    bool occupiesPosition(int value) const;
    bool hasNote() const;
    bool isValid() const;
};

#endif
