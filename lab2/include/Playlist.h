#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "PlaylistEntry.h"

#include <string>
#include <vector>

class Playlist {
private:
    EntityId playlistId;
    std::string name;
    std::string description;
    std::vector<PlaylistEntry> entries;
    bool active;

    int findEntryIndex(const EntityId& entryId) const;
    bool containsRecording(const EntityId& recordingId) const;
    bool containsEntryId(const EntityId& entryId) const;
    void normalizePositions();

public:
    Playlist(
        const EntityId& playlistId,
        const std::string& name,
        const std::string& description = "",
        bool active = true
    );

    const EntityId& getPlaylistId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<PlaylistEntry>& getEntries() const;
    bool isActive() const;

    void updateName(const std::string& newName);
    void updateDescription(const std::string& newDescription);

    void addEntry(const PlaylistEntry& entry);
    void removeEntry(const EntityId& entryId);
    void moveEntry(const EntityId& entryId, int newPosition);
    void clearEntries();

    const PlaylistEntry* findEntry(const EntityId& entryId) const;
    bool hasEntries() const;
    std::size_t getEntryCount() const;
    bool containsRecordingId(const EntityId& recordingId) const;

    void activate();
    void deactivate();

    bool isValid() const;
};

#endif
