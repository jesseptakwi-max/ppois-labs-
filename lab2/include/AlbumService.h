#ifndef ALBUM_SERVICE_H
#define ALBUM_SERVICE_H

#include "Album.h"
#include "AudioCollection.h"

#include <cstddef>
#include <string>
#include <vector>

class AlbumService {
public:
    void addAlbum(AudioCollection& collection, const Album& album) const;
    void removeAlbum(AudioCollection& collection, const EntityId& albumId) const;

    const Album* findAlbum(
        const AudioCollection& collection,
        const EntityId& albumId
    ) const;

    const std::vector<Album>& getAllAlbums(
        const AudioCollection& collection
    ) const;

    std::size_t getAlbumCount(const AudioCollection& collection) const;

    void updateTitle(
        AudioCollection& collection,
        const EntityId& albumId,
        const std::string& title
    ) const;

    void updateReleaseDate(
        AudioCollection& collection,
        const EntityId& albumId,
        const Date& releaseDate
    ) const;

    void updateDescription(
        AudioCollection& collection,
        const EntityId& albumId,
        const std::string& description
    ) const;

    void updateRecordLabel(
        AudioCollection& collection,
        const EntityId& albumId,
        const std::string& recordLabel
    ) const;

    void addArtist(
        AudioCollection& collection,
        const EntityId& albumId,
        const EntityId& artistId
    ) const;

    void removeArtist(
        AudioCollection& collection,
        const EntityId& albumId,
        const EntityId& artistId
    ) const;

    void addTrack(
        AudioCollection& collection,
        const EntityId& albumId,
        const AlbumTrack& track
    ) const;

    void removeTrack(
        AudioCollection& collection,
        const EntityId& albumId,
        const EntityId& trackId
    ) const;

    void updateTrackPosition(
        AudioCollection& collection,
        const EntityId& albumId,
        const EntityId& trackId,
        int discNumber,
        int trackNumber
    ) const;

    const AlbumTrack* findTrack(
        const AudioCollection& collection,
        const EntityId& albumId,
        const EntityId& trackId
    ) const;

private:
    Album& requireAlbum(
        AudioCollection& collection,
        const EntityId& albumId
    ) const;
};

#endif
