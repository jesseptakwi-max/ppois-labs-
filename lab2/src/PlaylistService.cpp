#include "PlaylistService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void PlaylistService::addPlaylist(
    AudioCollection& collection,
    const Playlist& playlist
) const {
    if (!playlist.isValid()) {
        throw std::invalid_argument("Cannot add an invalid playlist.");
    }

    if (collection.findPlaylist(playlist.getPlaylistId()) != nullptr) {
        throw AudioCollectionException(
            "A playlist with this ID already exists."
        );
    }

    for (const PlaylistEntry& entry : playlist.getEntries()) {
        if (collection.findRecording(entry.getRecordingId()) == nullptr) {
            throw RecordingNotFoundException(
                "Playlist entry references a recording that does not exist."
            );
        }
    }

    collection.addPlaylist(playlist);
}

void PlaylistService::removePlaylist(
    AudioCollection& collection,
    const EntityId& playlistId
) const {
    if (collection.findPlaylist(playlistId) == nullptr) {
        throw PlaylistNotFoundException("Playlist was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.removePlaylist(playlistId);

    const ValidationResult result =
        ValidationService().validate(updatedCollection);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Playlist cannot be removed because the collection is invalid."
        );
    }

    collection.removePlaylist(playlistId);
}

const Playlist* PlaylistService::findPlaylist(
    const AudioCollection& collection,
    const EntityId& playlistId
) const {
    return collection.findPlaylist(playlistId);
}

const std::vector<Playlist>& PlaylistService::getAllPlaylists(
    const AudioCollection& collection
) const {
    return collection.getPlaylists();
}

std::size_t PlaylistService::getPlaylistCount(
    const AudioCollection& collection
) const {
    return collection.getPlaylists().size();
}

Playlist& PlaylistService::requirePlaylist(
    AudioCollection& collection,
    const EntityId& playlistId
) const {
    Playlist* playlist = collection.findPlaylist(playlistId);

    if (playlist == nullptr) {
        throw PlaylistNotFoundException("Playlist was not found.");
    }

    return *playlist;
}

void PlaylistService::updateName(
    AudioCollection& collection,
    const EntityId& playlistId,
    const std::string& name
) const {
    requirePlaylist(collection, playlistId).updateName(name);
}

void PlaylistService::updateDescription(
    AudioCollection& collection,
    const EntityId& playlistId,
    const std::string& description
) const {
    requirePlaylist(collection, playlistId).updateDescription(description);
}

void PlaylistService::addEntry(
    AudioCollection& collection,
    const EntityId& playlistId,
    const PlaylistEntry& entry
) const {
    if (collection.findRecording(entry.getRecordingId()) == nullptr) {
        throw RecordingNotFoundException("Recording was not found.");
    }

    requirePlaylist(collection, playlistId).addEntry(entry);
}

void PlaylistService::removeEntry(
    AudioCollection& collection,
    const EntityId& playlistId,
    const EntityId& entryId
) const {
    requirePlaylist(collection, playlistId).removeEntry(entryId);
}

void PlaylistService::moveEntry(
    AudioCollection& collection,
    const EntityId& playlistId,
    const EntityId& entryId,
    int newPosition
) const {
    requirePlaylist(collection, playlistId).moveEntry(entryId, newPosition);
}

const PlaylistEntry* PlaylistService::findEntry(
    const AudioCollection& collection,
    const EntityId& playlistId,
    const EntityId& entryId
) const {
    const Playlist* playlist = collection.findPlaylist(playlistId);

    if (playlist == nullptr) {
        throw PlaylistNotFoundException("Playlist was not found.");
    }

    return playlist->findEntry(entryId);
}

void PlaylistService::activatePlaylist(
    AudioCollection& collection,
    const EntityId& playlistId
) const {
    requirePlaylist(collection, playlistId).activate();
}

void PlaylistService::deactivatePlaylist(
    AudioCollection& collection,
    const EntityId& playlistId
) const {
    requirePlaylist(collection, playlistId).deactivate();
}
