#include "AudioRecording.h"

#include "DateTimeUtility.h"

#include <algorithm>
#include <stdexcept>

bool AudioRecording::containsId(
    const std::vector<EntityId>& ids,
    const EntityId& id) {
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

void AudioRecording::addUniqueId(
    std::vector<EntityId>& ids,
    const EntityId& id) {
    if (id.empty()) {
        throw std::invalid_argument("Related object ID cannot be empty.");
    }

    if (!containsId(ids, id)) {
        ids.push_back(id);
    }
}

void AudioRecording::removeId(
    std::vector<EntityId>& ids,
    const EntityId& id) {
    ids.erase(
        std::remove(ids.begin(), ids.end(), id),
        ids.end()
    );
}

AudioRecording::AudioRecording(
    const EntityId& recordingId,
    const std::string& title,
    Duration duration,
    const Date& releaseDate,
    const std::string& description,
    const std::string& language,
    int trackNumber,
    const EntityId& fileId,
    const EntityId& metadataId,
    const EntityId& albumId)
    : recordingId(recordingId),
      title(title),
      description(description),
      duration(duration),
      releaseDate(releaseDate),
      language(language),
      trackNumber(trackNumber),
      favorite(false),
      archived(false),
      fileId(fileId),
      metadataId(metadataId),
      albumId(albumId) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid audio recording information.");
    }
}

const EntityId& AudioRecording::getRecordingId() const {
    return recordingId;
}

const std::string& AudioRecording::getTitle() const {
    return title;
}

const std::string& AudioRecording::getDescription() const {
    return description;
}

Duration AudioRecording::getDuration() const {
    return duration;
}

const Date& AudioRecording::getReleaseDate() const {
    return releaseDate;
}

const std::string& AudioRecording::getLanguage() const {
    return language;
}

int AudioRecording::getTrackNumber() const {
    return trackNumber;
}

bool AudioRecording::isFavorite() const {
    return favorite;
}

bool AudioRecording::isArchived() const {
    return archived;
}

const EntityId& AudioRecording::getFileId() const {
    return fileId;
}

const EntityId& AudioRecording::getMetadataId() const {
    return metadataId;
}

const EntityId& AudioRecording::getAlbumId() const {
    return albumId;
}

const std::vector<EntityId>& AudioRecording::getArtistIds() const {
    return artistIds;
}

const std::vector<EntityId>& AudioRecording::getGenreIds() const {
    return genreIds;
}

const std::vector<EntityId>& AudioRecording::getTagIds() const {
    return tagIds;
}

void AudioRecording::updateTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Recording title cannot be empty.");
    }

    title = newTitle;
}

void AudioRecording::updateDescription(
    const std::string& newDescription) {
    description = newDescription;
}

void AudioRecording::updateDuration(Duration newDuration) {
    if (newDuration <= 0) {
        throw std::invalid_argument("Recording duration must be positive.");
    }

    duration = newDuration;
}

void AudioRecording::updateReleaseDate(const Date& newReleaseDate) {
    if (!newReleaseDate.empty() &&
        !DateTimeUtility::validateDate(newReleaseDate)) {
        throw std::invalid_argument("Invalid recording release date.");
    }

    releaseDate = newReleaseDate;
}

void AudioRecording::updateLanguage(const std::string& newLanguage) {
    language = newLanguage;
}

void AudioRecording::updateTrackNumber(int newTrackNumber) {
    if (newTrackNumber < 0) {
        throw std::invalid_argument("Track number cannot be negative.");
    }

    trackNumber = newTrackNumber;
}

void AudioRecording::setFileId(const EntityId& newFileId) {
    if (newFileId.empty()) {
        throw std::invalid_argument("Audio file ID cannot be empty.");
    }

    fileId = newFileId;
}

void AudioRecording::setMetadataId(const EntityId& newMetadataId) {
    if (newMetadataId.empty()) {
        throw std::invalid_argument("Metadata ID cannot be empty.");
    }

    metadataId = newMetadataId;
}

void AudioRecording::setAlbumId(const EntityId& newAlbumId) {
    if (newAlbumId.empty()) {
        throw std::invalid_argument("Album ID cannot be empty.");
    }

    albumId = newAlbumId;
}

void AudioRecording::removeAlbum() {
    albumId.clear();
}

void AudioRecording::addArtist(const EntityId& artistId) {
    addUniqueId(artistIds, artistId);
}

void AudioRecording::removeArtist(const EntityId& artistId) {
    removeId(artistIds, artistId);
}

void AudioRecording::addGenre(const EntityId& genreId) {
    addUniqueId(genreIds, genreId);
}

void AudioRecording::removeGenre(const EntityId& genreId) {
    removeId(genreIds, genreId);
}

void AudioRecording::addTag(const EntityId& tagId) {
    addUniqueId(tagIds, tagId);
}

void AudioRecording::removeTag(const EntityId& tagId) {
    removeId(tagIds, tagId);
}

void AudioRecording::markFavorite() {
    favorite = true;
}

void AudioRecording::removeFavorite() {
    favorite = false;
}

void AudioRecording::archive() {
    archived = true;
}

void AudioRecording::restore() {
    archived = false;
}

bool AudioRecording::hasArtist(const EntityId& artistId) const {
    return containsId(artistIds, artistId);
}

bool AudioRecording::hasGenre(const EntityId& genreId) const {
    return containsId(genreIds, genreId);
}

bool AudioRecording::hasTag(const EntityId& tagId) const {
    return containsId(tagIds, tagId);
}

bool AudioRecording::hasFile() const {
    return !fileId.empty();
}

bool AudioRecording::hasMetadata() const {
    return !metadataId.empty();
}

bool AudioRecording::hasAlbum() const {
    return !albumId.empty();
}

bool AudioRecording::isValid() const {
    const bool validDate =
        releaseDate.empty() || DateTimeUtility::validateDate(releaseDate);

    return !recordingId.empty() &&
           !title.empty() &&
           duration > 0 &&
           validDate &&
           trackNumber >= 0;
}
