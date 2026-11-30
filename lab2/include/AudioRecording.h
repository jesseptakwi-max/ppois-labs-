#ifndef AUDIO_RECORDING_H
#define AUDIO_RECORDING_H

#include "Types.h"

#include <string>
#include <vector>

class AudioRecording {
private:
    EntityId recordingId;
    std::string title;
    std::string description;
    Duration duration;
    Date releaseDate;
    std::string language;
    int trackNumber;
    bool favorite;
    bool archived;
    EntityId fileId;
    EntityId metadataId;
    EntityId albumId;
    std::vector<EntityId> artistIds;
    std::vector<EntityId> genreIds;
    std::vector<EntityId> tagIds;

    static bool containsId(
        const std::vector<EntityId>& ids,
        const EntityId& id
    );

    static void addUniqueId(
        std::vector<EntityId>& ids,
        const EntityId& id
    );

    static void removeId(
        std::vector<EntityId>& ids,
        const EntityId& id
    );

public:
    AudioRecording(const EntityId& recordingId,
                   const std::string& title,
                   Duration duration,
                   const Date& releaseDate = "",
                   const std::string& description = "",
                   const std::string& language = "",
                   int trackNumber = 0,
                   const EntityId& fileId = "",
                   const EntityId& metadataId = "",
                   const EntityId& albumId = "");

    const EntityId& getRecordingId() const;
    const std::string& getTitle() const;
    const std::string& getDescription() const;
    Duration getDuration() const;
    const Date& getReleaseDate() const;
    const std::string& getLanguage() const;
    int getTrackNumber() const;
    bool isFavorite() const;
    bool isArchived() const;
    const EntityId& getFileId() const;
    const EntityId& getMetadataId() const;
    const EntityId& getAlbumId() const;

    const std::vector<EntityId>& getArtistIds() const;
    const std::vector<EntityId>& getGenreIds() const;
    const std::vector<EntityId>& getTagIds() const;

    void updateTitle(const std::string& newTitle);
    void updateDescription(const std::string& newDescription);
    void updateDuration(Duration newDuration);
    void updateReleaseDate(const Date& newReleaseDate);
    void updateLanguage(const std::string& newLanguage);
    void updateTrackNumber(int newTrackNumber);

    void setFileId(const EntityId& newFileId);
    void setMetadataId(const EntityId& newMetadataId);
    void setAlbumId(const EntityId& newAlbumId);
    void removeAlbum();

    void addArtist(const EntityId& artistId);
    void removeArtist(const EntityId& artistId);
    void addGenre(const EntityId& genreId);
    void removeGenre(const EntityId& genreId);
    void addTag(const EntityId& tagId);
    void removeTag(const EntityId& tagId);

    void markFavorite();
    void removeFavorite();
    void archive();
    void restore();

    bool hasArtist(const EntityId& artistId) const;
    bool hasGenre(const EntityId& genreId) const;
    bool hasTag(const EntityId& tagId) const;
    bool hasFile() const;
    bool hasMetadata() const;
    bool hasAlbum() const;
    bool isValid() const;
};

#endif
