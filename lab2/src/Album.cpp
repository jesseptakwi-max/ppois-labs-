#include "Album.h"

#include "DateTimeUtility.h"

#include <algorithm>
#include <stdexcept>

bool Album::containsId(
    const std::vector<EntityId>& ids,
    const EntityId& id) {
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

Album::Album(
    const EntityId& albumId,
    const std::string& title,
    const Date& releaseDate,
    const std::string& description,
    const std::string& recordLabel)
    : albumId(albumId),
      title(title),
      releaseDate(releaseDate),
      description(description),
      recordLabel(recordLabel) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid album information.");
    }
}

const EntityId& Album::getAlbumId() const {
    return albumId;
}

const std::string& Album::getTitle() const {
    return title;
}

const Date& Album::getReleaseDate() const {
    return releaseDate;
}

const std::string& Album::getDescription() const {
    return description;
}

const std::string& Album::getRecordLabel() const {
    return recordLabel;
}

const std::vector<EntityId>& Album::getArtistIds() const {
    return artistIds;
}

const std::vector<AlbumTrack>& Album::getTracks() const {
    return tracks;
}

void Album::updateTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Album title cannot be empty.");
    }

    title = newTitle;
}

void Album::updateReleaseDate(const Date& newReleaseDate) {
    if (!newReleaseDate.empty() &&
        !DateTimeUtility::validateDate(newReleaseDate)) {
        throw std::invalid_argument("Invalid album release date.");
    }

    releaseDate = newReleaseDate;
}

void Album::updateDescription(const std::string& newDescription) {
    description = newDescription;
}

void Album::updateRecordLabel(const std::string& newRecordLabel) {
    recordLabel = newRecordLabel;
}

void Album::addArtist(const EntityId& artistId) {
    if (artistId.empty()) {
        throw std::invalid_argument("Artist ID cannot be empty.");
    }

    if (!containsId(artistIds, artistId)) {
        artistIds.push_back(artistId);
    }
}

void Album::removeArtist(const EntityId& artistId) {
    artistIds.erase(
        std::remove(artistIds.begin(), artistIds.end(), artistId),
        artistIds.end()
    );
}

void Album::addTrack(const AlbumTrack& track) {
    if (!track.isValid()) {
        throw std::invalid_argument("Cannot add an invalid album track.");
    }

    if (findTrack(track.getTrackId()) != nullptr) {
        throw std::invalid_argument("Album track ID already exists.");
    }

    if (containsRecording(track.getRecordingId())) {
        throw std::invalid_argument(
            "Recording already belongs to this album."
        );
    }

    for (const AlbumTrack& existingTrack : tracks) {
        if (existingTrack.occupiesPosition(
                track.getDiscNumber(),
                track.getTrackNumber())) {
            throw std::invalid_argument(
                "Album track position is already occupied."
            );
        }
    }

    tracks.push_back(track);
}

void Album::removeTrack(const EntityId& trackId) {
    const auto trackIterator = std::find_if(
        tracks.begin(),
        tracks.end(),
        [&trackId](const AlbumTrack& track) {
            return track.getTrackId() == trackId;
        }
    );

    if (trackIterator == tracks.end()) {
        throw std::invalid_argument("Album track was not found.");
    }

    tracks.erase(trackIterator);
}

void Album::updateTrackPosition(
    const EntityId& trackId,
    int newDiscNumber,
    int newTrackNumber) {
    if (newDiscNumber <= 0 || newTrackNumber <= 0) {
        throw std::invalid_argument("Track position must be positive.");
    }

    AlbumTrack* targetTrack = nullptr;

    for (AlbumTrack& track : tracks) {
        if (track.getTrackId() == trackId) {
            targetTrack = &track;
            break;
        }
    }

    if (targetTrack == nullptr) {
        throw std::invalid_argument("Album track was not found.");
    }

    for (const AlbumTrack& track : tracks) {
        if (track.getTrackId() != trackId &&
            track.occupiesPosition(newDiscNumber, newTrackNumber)) {
            throw std::invalid_argument(
                "Album track position is already occupied."
            );
        }
    }

    targetTrack->updateDiscNumber(newDiscNumber);
    targetTrack->updateTrackNumber(newTrackNumber);
}

const AlbumTrack* Album::findTrack(const EntityId& trackId) const {
    const auto trackIterator = std::find_if(
        tracks.begin(),
        tracks.end(),
        [&trackId](const AlbumTrack& track) {
            return track.getTrackId() == trackId;
        }
    );

    return trackIterator == tracks.end() ? nullptr : &(*trackIterator);
}

bool Album::containsRecording(const EntityId& recordingId) const {
    return std::any_of(
        tracks.begin(),
        tracks.end(),
        [&recordingId](const AlbumTrack& track) {
            return track.matchesRecording(recordingId);
        }
    );
}

bool Album::hasArtist(const EntityId& artistId) const {
    return containsId(artistIds, artistId);
}

bool Album::hasTracks() const {
    return !tracks.empty();
}

std::size_t Album::getTrackCount() const {
    return tracks.size();
}

bool Album::isValid() const {
    const bool validDate =
        releaseDate.empty() || DateTimeUtility::validateDate(releaseDate);

    return !albumId.empty() && !title.empty() && validDate;
}
