#include "ValidationService.h"

#include <unordered_set>

ValidationResult ValidationService::validate(
    const AudioCollection& collection
) const {
    ValidationResult result;

    // Validate recording relationships.
    for (const AudioRecording& recording : collection.getRecordings()) {
        const EntityId& id = recording.getRecordingId();

        if (recording.hasFile() && !collection.findAudioFile(recording.getFileId())) {
            result.addError("AudioRecording", id, "Referenced audio file does not exist.");
        }
        if (recording.hasMetadata() && !collection.findMetadata(recording.getMetadataId())) {
            result.addError("AudioRecording", id, "Referenced metadata does not exist.");
        }
        if (recording.hasAlbum() && !collection.findAlbum(recording.getAlbumId())) {
            result.addError("AudioRecording", id, "Referenced album does not exist.");
        }
        for (const EntityId& artistId : recording.getArtistIds()) {
            if (!collection.findArtist(artistId)) {
                result.addError("AudioRecording", id, "Referenced artist does not exist: " + artistId);
            }
        }
        for (const EntityId& genreId : recording.getGenreIds()) {
            if (!collection.findGenre(genreId)) {
                result.addError("AudioRecording", id, "Referenced genre does not exist: " + genreId);
            }
        }
        for (const EntityId& tagId : recording.getTagIds()) {
            if (!collection.findTag(tagId)) {
                result.addError("AudioRecording", id, "Referenced tag does not exist: " + tagId);
            }
        }
    }

    // Validate album artists and tracks.
    for (const Album& album : collection.getAlbums()) {
        for (const EntityId& artistId : album.getArtistIds()) {
            if (!collection.findArtist(artistId)) {
                result.addError("Album", album.getAlbumId(),
                                "Referenced artist does not exist: " + artistId);
            }
        }
        for (const AlbumTrack& track : album.getTracks()) {
            if (!collection.findRecording(track.getRecordingId())) {
                result.addError("Album", album.getAlbumId(),
                                "Track references a missing recording: " + track.getRecordingId());
            }
        }
    }

    // Validate parent genres and detect hierarchy cycles.
    for (const Genre& genre : collection.getGenres()) {
        if (genre.hasParentGenre() && !collection.findGenre(genre.getParentGenreId())) {
            result.addError("Genre", genre.getGenreId(),
                            "Parent genre does not exist: " + genre.getParentGenreId());
            continue;
        }

        std::unordered_set<EntityId> visited;
        const Genre* current = &genre;

        while (current) {
            if (!visited.insert(current->getGenreId()).second) {
                result.addError("Genre", genre.getGenreId(),
                                "Genre hierarchy contains a cycle.");
                break;
            }
            if (!current->hasParentGenre()) {
                break;
            }
            current = collection.findGenre(current->getParentGenreId());
        }
    }

    // Validate contributions.
    for (const Contribution& contribution : collection.getContributions()) {
        if (!collection.findRecording(contribution.getRecordingId())) {
            result.addError("Contribution", contribution.getContributionId(),
                            "Referenced recording does not exist.");
        }
        if (!collection.findContributor(contribution.getContributorId())) {
            result.addError("Contribution", contribution.getContributionId(),
                            "Referenced contributor does not exist.");
        }
    }

    // Validate collection groups.
    for (const CollectionGroup& group : collection.getCollectionGroups()) {
        for (const EntityId& recordingId : group.getRecordingIds()) {
            if (!collection.findRecording(recordingId)) {
                result.addError("CollectionGroup", group.getGroupId(),
                                "Referenced recording does not exist: " + recordingId);
            }
        }
    }

    // Validate playlists.
    for (const Playlist& playlist : collection.getPlaylists()) {
        for (const PlaylistEntry& entry : playlist.getEntries()) {
            if (!collection.findRecording(entry.getRecordingId())) {
                result.addError("Playlist", playlist.getPlaylistId(),
                                "Entry references a missing recording: " + entry.getRecordingId());
            }
        }
    }

    // Validate ratings and reviews.
    for (const Rating& rating : collection.getRatings()) {
        if (!collection.findRecording(rating.getRecordingId())) {
            result.addError("Rating", rating.getRatingId(),
                            "Referenced recording does not exist.");
        }
    }
    for (const Review& review : collection.getReviews()) {
        if (!collection.findRecording(review.getRecordingId())) {
            result.addError("Review", review.getReviewId(),
                            "Referenced recording does not exist.");
        }
    }

    // Validate manually recorded listening sessions.
    for (const ListeningSession& session :
         collection.getListeningHistory().getSessions()) {
        if (!collection.findRecording(session.getRecordingId())) {
            result.addError("ListeningSession", session.getSessionId(),
                            "Referenced recording does not exist.");
        }
    }

    return result;
}
