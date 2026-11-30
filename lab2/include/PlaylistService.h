#ifndef PLAYLIST_SERVICE_H
#define PLAYLIST_SERVICE_H

#include "AudioCollection.h"
#include "Playlist.h"

#include <cstddef>
#include <vector>

class PlaylistService {
public:
    void addPlaylist(AudioCollection& collection, const Playlist& playlist) const;
    void removePlaylist(AudioCollection& collection, const EntityId& playlistId) const;

    const Playlist* findPlaylist(
        const AudioCollection& collection,
        const EntityId& playlistId
    ) const;

    const std::vector<Playlist>& getAllPlaylists(
        const AudioCollection& collection
    ) const;

    std::size_t getPlaylistCount(const AudioCollection& collection) const;

    void updateName(
        AudioCollection& collection,
        const EntityId& playlistId,
        const std::string& name
    ) const;

    void updateDescription(
        AudioCollection& collection,
        const EntityId& playlistId,
        const std::string& description
    ) const;

    void addEntry(
        AudioCollection& collection,
        const EntityId& playlistId,
        const PlaylistEntry& entry
    ) const;

    void removeEntry(
        AudioCollection& collection,
        const EntityId& playlistId,
        const EntityId& entryId
    ) const;

    void moveEntry(
        AudioCollection& collection,
        const EntityId& playlistId,
        const EntityId& entryId,
        int newPosition
    ) const;

    const PlaylistEntry* findEntry(
        const AudioCollection& collection,
        const EntityId& playlistId,
        const EntityId& entryId
    ) const;

    void activatePlaylist(
        AudioCollection& collection,
        const EntityId& playlistId
    ) const;

    void deactivatePlaylist(
        AudioCollection& collection,
        const EntityId& playlistId
    ) const;

private:
    Playlist& requirePlaylist(
        AudioCollection& collection,
        const EntityId& playlistId
    ) const;
};

#endif
