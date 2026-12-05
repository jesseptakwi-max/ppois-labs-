#include "TextFileParser.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using Fields = std::vector<std::string>;

Fields splitLine(const std::string& line) {
    Fields fields;
    std::istringstream input(line);
    std::string field;

    while (std::getline(input, field, '\t')) {
        fields.push_back(field);
    }

    if (!line.empty() && line.back() == '\t') {
        fields.emplace_back();
    }

    return fields;
}

std::string decodeField(const std::string& value) {
    std::string result;

    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] != '%') {
            result += value[i];
            continue;
        }

        if (i + 2 >= value.size()) {
            throw StorageException("Invalid escape sequence in storage file.");
        }

        const std::string code = value.substr(i, 3);

        if (code == "%25") {
            result += '%';
        } else if (code == "%09") {
            result += '\t';
        } else if (code == "%0A") {
            result += '\n';
        } else if (code == "%0D") {
            result += '\r';
        } else {
            throw StorageException("Unknown escape sequence in storage file.");
        }

        i += 2;
    }

    return result;
}

Fields decodeFields(const std::string& line) {
    Fields fields = splitLine(line);

    for (std::string& field : fields) {
        field = decodeField(field);
    }

    return fields;
}

void requireFieldCount(
    const Fields& fields,
    std::size_t expected,
    const std::string& recordType
) {
    if (fields.size() != expected) {
        throw StorageException(
            "Incorrect number of fields in " + recordType + " record."
        );
    }
}

long long parseInteger(const std::string& value) {
    std::size_t position = 0;
    const long long result = std::stoll(value, &position);

    if (position != value.size()) {
        throw StorageException("Invalid integer in storage file.");
    }

    return result;
}

int parseInt(const std::string& value) {
    const long long result = parseInteger(value);

    if (result < std::numeric_limits<int>::min() ||
        result > std::numeric_limits<int>::max()) {
        throw StorageException("Integer is outside the supported range.");
    }

    return static_cast<int>(result);
}

std::size_t parseSize(const std::string& value) {
    const long long result = parseInteger(value);

    if (result < 0 ||
        static_cast<unsigned long long>(result) >
            std::numeric_limits<std::size_t>::max()) {
        throw StorageException("Invalid size value in storage file.");
    }

    return static_cast<std::size_t>(result);
}

FileSize parseFileSize(const std::string& value) {
    const long long result = parseInteger(value);

    if (result < 0) {
        throw StorageException("Invalid file size in storage file.");
    }

    return static_cast<FileSize>(result);
}

bool parseFlag(const std::string& value) {
    if (value == "1") {
        return true;
    }

    if (value == "0") {
        return false;
    }

    throw StorageException("Invalid Boolean value in storage file.");
}

AudioFormat parseFormat(const std::string& value) {
    const int format = parseInt(value);

    if (format < static_cast<int>(AudioFormat::MP3) ||
        format > static_cast<int>(AudioFormat::Unknown)) {
        throw StorageException("Unsupported audio format value.");
    }

    return static_cast<AudioFormat>(format);
}

ContributionRole parseRole(const std::string& value) {
    const int role = parseInt(value);

    if (role < static_cast<int>(ContributionRole::Singer) ||
        role > static_cast<int>(ContributionRole::Other)) {
        throw StorageException("Unsupported contribution role value.");
    }

    return static_cast<ContributionRole>(role);
}

void applySettings(AudioCollection& collection, const Fields& fields) {
    requireFieldCount(fields, 7, "SETTINGS");

    LibrarySettings& settings = collection.getLibrarySettings();

    settings.updateLibraryName(fields[1]);
    settings.updateStorageFilePath(fields[2]);

    if (parseFlag(fields[3])) {
        settings.enableAutomaticBackup();
    } else {
        settings.disableAutomaticBackup();
    }

    settings.updateMaximumBackupCount(parseSize(fields[4]));

    if (parseFlag(fields[5])) {
        settings.showArchivedRecordings();
    } else {
        settings.hideArchivedRecordings();
    }

    settings.updateDefaultAudioFormat(parseFormat(fields[6]));
}

void addPrimaryRecord(AudioCollection& collection, const Fields& fields) {
    const std::string& type = fields[0];

    if (type == "SETTINGS") {
        return;
    }

    if (type == "AUDIO_FILE") {
        requireFieldCount(fields, 8, type);
        collection.addAudioFile(AudioFile(
            fields[1], fields[2], parseFormat(fields[3]),
            parseFileSize(fields[4]), parseInt(fields[5]),
            parseInt(fields[6]), parseInt(fields[7])
        ));
    } else if (type == "METADATA") {
        requireFieldCount(fields, 9, type);
        collection.addMetadata(AudioMetadata(
            fields[1], fields[2], fields[3], fields[4],
            fields[5], fields[6], parseInt(fields[7]), fields[8]
        ));
    } else if (type == "ARTIST") {
        requireFieldCount(fields, 8, type);
        collection.addArtist(Artist(
            fields[1], fields[2], fields[3], fields[4],
            fields[5], fields[6], parseFlag(fields[7])
        ));
    } else if (type == "CONTRIBUTOR") {
        requireFieldCount(fields, 6, type);
        collection.addContributor(Contributor(
            fields[1], fields[2], fields[3], fields[4], fields[5]
        ));
    } else if (type == "RECORDING") {
        requireFieldCount(fields, 13, type);

        AudioRecording recording(
            fields[1], fields[2], parseInt(fields[4]), fields[5],
            fields[3], fields[6], parseInt(fields[7]),
            fields[10], fields[11], fields[12]
        );

        if (parseFlag(fields[8])) {
            recording.markFavorite();
        }

        if (parseFlag(fields[9])) {
            recording.archive();
        }

        collection.addRecording(recording);
    } else if (type == "CONTRIBUTION") {
        requireFieldCount(fields, 6, type);
        collection.addContribution(Contribution(
            fields[1], fields[2], fields[3],
            parseRole(fields[4]), fields[5]
        ));
    } else if (type == "ALBUM") {
        requireFieldCount(fields, 6, type);
        collection.addAlbum(Album(
            fields[1], fields[2], fields[3], fields[4], fields[5]
        ));
    } else if (type == "GENRE") {
        requireFieldCount(fields, 6, type);
        collection.addGenre(Genre(
            fields[1], fields[2], fields[3], fields[4],
            parseFlag(fields[5])
        ));
    } else if (type == "TAG") {
        requireFieldCount(fields, 6, type);
        collection.addTag(Tag(
            fields[1], fields[2], fields[3], fields[4],
            parseFlag(fields[5])
        ));
    } else if (type == "COLLECTION_GROUP") {
        requireFieldCount(fields, 5, type);
        collection.addCollectionGroup(CollectionGroup(
            fields[1], fields[2], fields[3], parseFlag(fields[4])
        ));
    } else if (type == "PLAYLIST") {
        requireFieldCount(fields, 5, type);
        collection.addPlaylist(Playlist(
            fields[1], fields[2], fields[3], parseFlag(fields[4])
        ));
    } else if (type == "RATING") {
        requireFieldCount(fields, 6, type);
        collection.addRating(Rating(
            fields[1], fields[2], parseInt(fields[3]),
            fields[4], fields[5]
        ));
    } else if (type == "REVIEW") {
        requireFieldCount(fields, 8, type);

        Review review(
            fields[1], fields[2], fields[3], fields[4],
            fields[5], parseFlag(fields[7])
        );

        review.updateEditedAt(fields[6]);
        collection.addReview(review);
    } else if (type == "LISTENING_SESSION") {
        requireFieldCount(fields, 6, type);
        collection.getListeningHistory().addSession(ListeningSession(
            fields[1], fields[2], fields[3],
            parseInt(fields[4]), fields[5]
        ));
    } else if (
        type != "RECORDING_ARTIST" &&
        type != "RECORDING_GENRE" &&
        type != "RECORDING_TAG" &&
        type != "ALBUM_ARTIST" &&
        type != "ALBUM_TRACK" &&
        type != "GROUP_RECORDING" &&
        type != "PLAYLIST_ENTRY"
    ) {
        throw StorageException("Unknown record type: " + type);
    }
}

void applyRelationship(AudioCollection& collection, const Fields& fields) {
    const std::string& type = fields[0];

    if (type == "RECORDING_ARTIST") {
        requireFieldCount(fields, 3, type);
        AudioRecording* recording = collection.findRecording(fields[1]);

        if (recording == nullptr) {
            throw StorageException("Recording relationship target was not found.");
        }

        recording->addArtist(fields[2]);
    } else if (type == "RECORDING_GENRE") {
        requireFieldCount(fields, 3, type);
        AudioRecording* recording = collection.findRecording(fields[1]);

        if (recording == nullptr) {
            throw StorageException("Recording relationship target was not found.");
        }

        recording->addGenre(fields[2]);
    } else if (type == "RECORDING_TAG") {
        requireFieldCount(fields, 3, type);
        AudioRecording* recording = collection.findRecording(fields[1]);

        if (recording == nullptr) {
            throw StorageException("Recording relationship target was not found.");
        }

        recording->addTag(fields[2]);
    } else if (type == "ALBUM_ARTIST") {
        requireFieldCount(fields, 3, type);
        Album* album = collection.findAlbum(fields[1]);

        if (album == nullptr) {
            throw StorageException("Album relationship target was not found.");
        }

        album->addArtist(fields[2]);
    } else if (type == "ALBUM_TRACK") {
        requireFieldCount(fields, 6, type);
        Album* album = collection.findAlbum(fields[1]);

        if (album == nullptr) {
            throw StorageException("Album track target was not found.");
        }

        album->addTrack(AlbumTrack(
            fields[2], fields[3], parseInt(fields[4]), parseInt(fields[5])
        ));
    } else if (type == "GROUP_RECORDING") {
        requireFieldCount(fields, 3, type);
        CollectionGroup* group = collection.findCollectionGroup(fields[1]);

        if (group == nullptr) {
            throw StorageException("Collection group target was not found.");
        }

        group->addRecording(fields[2]);
    } else if (type == "PLAYLIST_ENTRY") {
        requireFieldCount(fields, 6, type);
        Playlist* playlist = collection.findPlaylist(fields[1]);

        if (playlist == nullptr) {
            throw StorageException("Playlist target was not found.");
        }

        playlist->addEntry(PlaylistEntry(
            fields[2], fields[3], parseInt(fields[4]), fields[5]
        ));
    }
}

} // namespace

AudioCollection TextFileParser::parse(const std::string& content) const {
    try {
        std::istringstream input(content);
        std::string line;
        std::vector<Fields> records;
        bool headerFound = false;
        bool settingsFound = false;

        while (std::getline(input, line)) {
            if (line.empty()) {
                continue;
            }

            Fields fields = decodeFields(line);

            if (fields.empty()) {
                continue;
            }

            if (!headerFound) {
                requireFieldCount(fields, 3, "HEADER");

                if (fields[0] != "HEADER" ||
                    fields[1] != "AUDIO_COLLECTION" ||
                    fields[2] != "1") {
                    throw StorageException(
                        "Invalid or unsupported audio collection file version."
                    );
                }

                headerFound = true;
                continue;
            }

            if (fields[0] == "HEADER") {
                throw StorageException("Unexpected second header record.");
            }

            if (fields[0] == "SETTINGS") {
                if (settingsFound) {
                    throw StorageException("Duplicate SETTINGS record.");
                }

                settingsFound = true;
            }

            records.push_back(fields);
        }

        if (!headerFound) {
            throw StorageException("Storage file has no format header.");
        }

        if (!settingsFound) {
            throw StorageException("Storage file has no SETTINGS record.");
        }

        AudioCollection collection;

        for (const Fields& fields : records) {
            if (fields[0] == "SETTINGS") {
                applySettings(collection, fields);
            } else {
                addPrimaryRecord(collection, fields);
            }
        }

        for (const Fields& fields : records) {
            applyRelationship(collection, fields);
        }

        if (!collection.isValid()) {
            throw StorageException("Parsed collection contains invalid entities.");
        }

        const ValidationResult validation =
            ValidationService().validate(collection);

        if (validation.hasErrors()) {
            throw StorageException(
                "Parsed collection contains invalid relationships."
            );
        }

        return collection;
    } catch (const StorageException&) {
        throw;
    } catch (const std::exception& error) {
        throw StorageException(
            std::string("Could not parse audio collection: ") + error.what()
        );
    }
}
