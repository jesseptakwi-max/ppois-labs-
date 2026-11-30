#include "AlbumTrack.h"

#include <stdexcept>

AlbumTrack::AlbumTrack(
    const EntityId& trackId,
    const EntityId& recordingId,
    int trackNumber,
    int discNumber)
    : trackId(trackId),
      recordingId(recordingId),
      trackNumber(trackNumber),
      discNumber(discNumber) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid album track information.");
    }
}

const EntityId& AlbumTrack::getTrackId() const {
    return trackId;
}

const EntityId& AlbumTrack::getRecordingId() const {
    return recordingId;
}

int AlbumTrack::getTrackNumber() const {
    return trackNumber;
}

int AlbumTrack::getDiscNumber() const {
    return discNumber;
}

void AlbumTrack::updateTrackNumber(int newTrackNumber) {
    if (newTrackNumber <= 0) {
        throw std::invalid_argument("Track number must be positive.");
    }

    trackNumber = newTrackNumber;
}

void AlbumTrack::updateDiscNumber(int newDiscNumber) {
    if (newDiscNumber <= 0) {
        throw std::invalid_argument("Disc number must be positive.");
    }

    discNumber = newDiscNumber;
}

bool AlbumTrack::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool AlbumTrack::occupiesPosition(int disc, int track) const {
    return discNumber == disc && trackNumber == track;
}

bool AlbumTrack::isValid() const {
    return !trackId.empty() &&
           !recordingId.empty() &&
           trackNumber > 0 &&
           discNumber > 0;
}
