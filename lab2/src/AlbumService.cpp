#include "AlbumService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void AlbumService::addAlbum(
    AudioCollection& collection,
    const Album& album
) const {
    if (!album.isValid()) {
        throw std::invalid_argument("Cannot add an invalid album.");
    }

    if (collection.findAlbum(album.getAlbumId()) != nullptr) {
        throw AudioCollectionException("An album with this ID already exists.");
    }

    for (const EntityId& artistId : album.getArtistIds()) {
        if (collection.findArtist(artistId) == nullptr) {
            throw AudioCollectionException(
                "Album references an artist that does not exist."
            );
        }
    }

    for (const AlbumTrack& track : album.getTracks()) {
        if (collection.findRecording(track.getRecordingId()) == nullptr) {
            throw AudioCollectionException(
                "Album track references a recording that does not exist."
            );
        }
    }

    collection.addAlbum(album);
}

void AlbumService::removeAlbum(
    AudioCollection& collection,
    const EntityId& albumId
) const {
    if (collection.findAlbum(albumId) == nullptr) {
        throw AlbumNotFoundException("Album was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.removeAlbum(albumId);

    const ValidationResult result =
        ValidationService().validate(updatedCollection);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Album cannot be removed because other entities reference it."
        );
    }

    collection.removeAlbum(albumId);
}

const Album* AlbumService::findAlbum(
    const AudioCollection& collection,
    const EntityId& albumId
) const {
    return collection.findAlbum(albumId);
}

const std::vector<Album>& AlbumService::getAllAlbums(
    const AudioCollection& collection
) const {
    return collection.getAlbums();
}

std::size_t AlbumService::getAlbumCount(
    const AudioCollection& collection
) const {
    return collection.getAlbumCount();
}

Album& AlbumService::requireAlbum(
    AudioCollection& collection,
    const EntityId& albumId
) const {
    Album* album = collection.findAlbum(albumId);

    if (album == nullptr) {
        throw AlbumNotFoundException("Album was not found.");
    }

    return *album;
}

void AlbumService::updateTitle(
    AudioCollection& collection,
    const EntityId& albumId,
    const std::string& title
) const {
    requireAlbum(collection, albumId).updateTitle(title);
}

void AlbumService::updateReleaseDate(
    AudioCollection& collection,
    const EntityId& albumId,
    const Date& releaseDate
) const {
    requireAlbum(collection, albumId).updateReleaseDate(releaseDate);
}

void AlbumService::updateDescription(
    AudioCollection& collection,
    const EntityId& albumId,
    const std::string& description
) const {
    requireAlbum(collection, albumId).updateDescription(description);
}

void AlbumService::updateRecordLabel(
    AudioCollection& collection,
    const EntityId& albumId,
    const std::string& recordLabel
) const {
    requireAlbum(collection, albumId).updateRecordLabel(recordLabel);
}

void AlbumService::addArtist(
    AudioCollection& collection,
    const EntityId& albumId,
    const EntityId& artistId
) const {
    if (collection.findArtist(artistId) == nullptr) {
        throw ArtistNotFoundException("Artist was not found.");
    }

    requireAlbum(collection, albumId).addArtist(artistId);
}

void AlbumService::removeArtist(
    AudioCollection& collection,
    const EntityId& albumId,
    const EntityId& artistId
) const {
    requireAlbum(collection, albumId).removeArtist(artistId);
}

void AlbumService::addTrack(
    AudioCollection& collection,
    const EntityId& albumId,
    const AlbumTrack& track
) const {
    if (collection.findRecording(track.getRecordingId()) == nullptr) {
        throw RecordingNotFoundException("Recording was not found.");
    }

    requireAlbum(collection, albumId).addTrack(track);
}

void AlbumService::removeTrack(
    AudioCollection& collection,
    const EntityId& albumId,
    const EntityId& trackId
) const {
    requireAlbum(collection, albumId).removeTrack(trackId);
}

void AlbumService::updateTrackPosition(
    AudioCollection& collection,
    const EntityId& albumId,
    const EntityId& trackId,
    int discNumber,
    int trackNumber
) const {
    requireAlbum(collection, albumId).updateTrackPosition(
        trackId, discNumber, trackNumber
    );
}

const AlbumTrack* AlbumService::findTrack(
    const AudioCollection& collection,
    const EntityId& albumId,
    const EntityId& trackId
) const {
    const Album* album = collection.findAlbum(albumId);

    if (album == nullptr) {
        throw AlbumNotFoundException("Album was not found.");
    }

    return album->findTrack(trackId);
}
