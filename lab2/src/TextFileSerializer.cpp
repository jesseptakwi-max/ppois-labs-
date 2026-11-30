#include "TextFileSerializer.h"

#include <initializer_list>
#include <sstream>
#include <string>

namespace {

std::string escapeField(const std::string& value) {
    std::string result;

    for (unsigned char character : value) {
        if (character == '%') {
            result += "%25";
        } else if (character == '\t') {
            result += "%09";
        } else if (character == '\n') {
            result += "%0A";
        } else if (character == '\r') {
            result += "%0D";
        } else {
            result += static_cast<char>(character);
        }
    }

    return result;
}

void writeRecord(
    std::ostringstream& output,
    const std::string& type,
    const std::initializer_list<std::string>& fields
) {
    output << type;

    for (const std::string& field : fields) {
        output << '\t' << escapeField(field);
    }

    output << '\n';
}

std::string number(int value) {
    return std::to_string(value);
}

std::string flag(bool value) {
    return value ? "1" : "0";
}

std::string formatValue(AudioFormat value) {
    return number(static_cast<int>(value));
}

std::string roleValue(ContributionRole value) {
    return number(static_cast<int>(value));
}

} // namespace

std::string TextFileSerializer::serialize(
    const AudioCollection& collection
) const {
    std::ostringstream output;

    writeRecord(output, "HEADER", {"AUDIO_COLLECTION", "1"});

    const LibrarySettings& settings = collection.getLibrarySettings();

    writeRecord(output, "SETTINGS", {
        settings.getLibraryName(),
        settings.getStorageFilePath(),
        flag(settings.isAutomaticBackupEnabled()),
        std::to_string(settings.getMaximumBackupCount()),
        flag(settings.shouldShowArchivedRecordings()),
        formatValue(settings.getDefaultAudioFormat())
    });

    for (const AudioFile& file : collection.getAudioFiles()) {
        writeRecord(output, "AUDIO_FILE", {
            file.getFileId(),
            file.getFilePath().string(),
            formatValue(file.getFormat()),
            std::to_string(file.getFileSize()),
            number(file.getBitrate()),
            number(file.getSampleRate()),
            number(file.getChannels())
        });
    }

    for (const AudioMetadata& item : collection.getMetadata()) {
        writeRecord(output, "METADATA", {
            item.getMetadataId(),
            item.getTitle(),
            item.getSubtitle(),
            item.getCopyright(),
            item.getPublisher(),
            item.getComposer(),
            number(item.getYear()),
            item.getComments()
        });
    }

    for (const Artist& artist : collection.getArtists()) {
        writeRecord(output, "ARTIST", {
            artist.getArtistId(),
            artist.getName(),
            artist.getBiography(),
            artist.getCountry(),
            artist.getBirthDate(),
            artist.getWebsite(),
            flag(artist.isActive())
        });
    }

    for (const Contributor& contributor : collection.getContributors()) {
        writeRecord(output, "CONTRIBUTOR", {
            contributor.getContributorId(),
            contributor.getName(),
            contributor.getBiography(),
            contributor.getContactInformation(),
            contributor.getCountry()
        });
    }

    for (const AudioRecording& recording : collection.getRecordings()) {
        writeRecord(output, "RECORDING", {
            recording.getRecordingId(),
            recording.getTitle(),
            recording.getDescription(),
            number(recording.getDuration()),
            recording.getReleaseDate(),
            recording.getLanguage(),
            number(recording.getTrackNumber()),
            flag(recording.isFavorite()),
            flag(recording.isArchived()),
            recording.getFileId(),
            recording.getMetadataId(),
            recording.getAlbumId()
        });

        for (const EntityId& id : recording.getArtistIds()) {
            writeRecord(output, "RECORDING_ARTIST", {
                recording.getRecordingId(), id
            });
        }

        for (const EntityId& id : recording.getGenreIds()) {
            writeRecord(output, "RECORDING_GENRE", {
                recording.getRecordingId(), id
            });
        }

        for (const EntityId& id : recording.getTagIds()) {
            writeRecord(output, "RECORDING_TAG", {
                recording.getRecordingId(), id
            });
        }
    }

    for (const Contribution& contribution : collection.getContributions()) {
        writeRecord(output, "CONTRIBUTION", {
            contribution.getContributionId(),
            contribution.getRecordingId(),
            contribution.getContributorId(),
            roleValue(contribution.getRole()),
            contribution.getDescription()
        });
    }

    for (const Album& album : collection.getAlbums()) {
        writeRecord(output, "ALBUM", {
            album.getAlbumId(),
            album.getTitle(),
            album.getReleaseDate(),
            album.getDescription(),
            album.getRecordLabel()
        });

        for (const EntityId& id : album.getArtistIds()) {
            writeRecord(output, "ALBUM_ARTIST", {
                album.getAlbumId(), id
            });
        }

        for (const AlbumTrack& track : album.getTracks()) {
            writeRecord(output, "ALBUM_TRACK", {
                album.getAlbumId(),
                track.getTrackId(),
                track.getRecordingId(),
                number(track.getTrackNumber()),
                number(track.getDiscNumber())
            });
        }
    }

    for (const Genre& genre : collection.getGenres()) {
        writeRecord(output, "GENRE", {
            genre.getGenreId(),
            genre.getName(),
            genre.getDescription(),
            genre.getParentGenreId(),
            flag(genre.isActive())
        });
    }

    for (const Tag& tag : collection.getTags()) {
        writeRecord(output, "TAG", {
            tag.getTagId(),
            tag.getName(),
            tag.getDescription(),
            tag.getCategory(),
            flag(tag.isActive())
        });
    }

    for (const CollectionGroup& group : collection.getCollectionGroups()) {
        writeRecord(output, "COLLECTION_GROUP", {
            group.getGroupId(),
            group.getName(),
            group.getDescription(),
            flag(group.isActive())
        });

        for (const EntityId& id : group.getRecordingIds()) {
            writeRecord(output, "GROUP_RECORDING", {
                group.getGroupId(), id
            });
        }
    }

    for (const Playlist& playlist : collection.getPlaylists()) {
        writeRecord(output, "PLAYLIST", {
            playlist.getPlaylistId(),
            playlist.getName(),
            playlist.getDescription(),
            flag(playlist.isActive())
        });

        for (const PlaylistEntry& entry : playlist.getEntries()) {
            writeRecord(output, "PLAYLIST_ENTRY", {
                playlist.getPlaylistId(),
                entry.getEntryId(),
                entry.getRecordingId(),
                number(entry.getPosition()),
                entry.getNote()
            });
        }
    }

    for (const Rating& rating : collection.getRatings()) {
        writeRecord(output, "RATING", {
            rating.getRatingId(),
            rating.getRecordingId(),
            number(rating.getScore()),
            rating.getRatedAt(),
            rating.getComment()
        });
    }

    for (const Review& review : collection.getReviews()) {
        writeRecord(output, "REVIEW", {
            review.getReviewId(),
            review.getRecordingId(),
            review.getTitle(),
            review.getContent(),
            review.getCreatedAt(),
            review.getUpdatedAt(),
            flag(review.isActive())
        });
    }

    for (const ListeningSession& session :
         collection.getListeningHistory().getSessions()) {
        writeRecord(output, "LISTENING_SESSION", {
            session.getSessionId(),
            session.getRecordingId(),
            session.getListenedAt(),
            number(session.getDurationSeconds()),
            session.getNotes()
        });
    }

    return output.str();
}
