#ifndef ALBUM_H
#define ALBUM_H

#include "AlbumTrack.h"
#include "Types.h"

#include <string>
#include <vector>

class Album {
private:
    EntityId albumId;
    std::string title;
    Date releaseDate;
    std::string description;
    std::string recordLabel;
    std::vector<EntityId> artistIds;
    std::vector<AlbumTrack> tracks;

    static bool containsId(
        const std::vector<EntityId>& ids,
        const EntityId& id
    );

public:
    Album(const EntityId& albumId,
          const std::string& title,
          const Date& releaseDate = "",
          const std::string& description = "",
          const std::string& recordLabel = "");

    const EntityId& getAlbumId() const;
    const std::string& getTitle() const;
    const Date& getReleaseDate() const;
    const std::string& getDescription() const;
    const std::string& getRecordLabel() const;

    const std::vector<EntityId>& getArtistIds() const;
    const std::vector<AlbumTrack>& getTracks() const;

    void updateTitle(const std::string& newTitle);
    void updateReleaseDate(const Date& newReleaseDate);
    void updateDescription(const std::string& newDescription);
    void updateRecordLabel(const std::string& newRecordLabel);

    void addArtist(const EntityId& artistId);
    void removeArtist(const EntityId& artistId);

    void addTrack(const AlbumTrack& track);
    void removeTrack(const EntityId& trackId);
    void updateTrackPosition(
        const EntityId& trackId,
        int newDiscNumber,
        int newTrackNumber
    );

    const AlbumTrack* findTrack(const EntityId& trackId) const;
    bool containsRecording(const EntityId& recordingId) const;
    bool hasArtist(const EntityId& artistId) const;
    bool hasTracks() const;
    std::size_t getTrackCount() const;
    bool isValid() const;
};

#endif
