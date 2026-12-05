#include "AudioCollection.h"
#include "AudioFile.h"
#include "AudioFileService.h"
#include "AudioMetadata.h"
#include "AudioMetadataService.h"
#include "ArtistService.h"
#include "AlbumService.h"
#include "GenreService.h"
#include "TagService.h"
#include "ContributorService.h"
#include "ContributionService.h"
#include "CollectionGroupService.h"
#include "PlaylistService.h"
#include "ListeningHistoryService.h"
#include "ListeningSession.h"
#include "Playlist.h"
#include "PlaylistEntry.h"
#include "CollectionService.h"
#include "Exceptions.h"
#include "TextFileStorage.h"
#include "ValidationService.h"
#include "DateTimeUtility.h"
#include "ReviewService.h"
#include "RatingService.h"
#include "Review.h"
#include "Rating.h"
#include "BackupService.h"
#include "ExportService.h"
#include "ImportService.h"
#include "DuplicateMatch.h"
#include "DuplicateDetectionService.h"
#include "SearchService.h"
#include "SearchCriteria.h"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

namespace {
constexpr char STORAGE_FILE[] = "audio_collection.acdb";

std::string readText(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

int readNumber(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string input = readText(prompt);

        int value = 0;
        const char* const begin = input.data();
        const char* const end = begin + input.size();
        const auto result = std::from_chars(begin, end, value);

        if (result.ec == std::errc{} && result.ptr == end
            && value >= minimum && value <= maximum) {
            return value;
        }

        std::cout << "Invalid input. Enter a number from "
                  << minimum << " to " << maximum << ".\n";
    }
}

void printRecording(const AudioRecording& recording) {
    std::cout << "\nID: " << recording.getRecordingId()
              << "\nTitle: " << recording.getTitle()
              << "\nDuration: " << recording.getDuration() << " seconds"
              << "\nRelease date: "
              << (recording.getReleaseDate().empty()
                      ? "Not specified" : recording.getReleaseDate())
              << "\nLanguage: "
              << (recording.getLanguage().empty()
                      ? "Not specified" : recording.getLanguage())
              << "\nFavorite: " << (recording.isFavorite() ? "Yes" : "No")
              << "\nArchived: " << (recording.isArchived() ? "Yes" : "No")
              << "\n";
}

void listRecordings(const AudioCollection& collection) {
    if (collection.getRecordings().empty()) {
        std::cout << "\nYour collection is empty.\n";
        return;
    }

    for (const AudioRecording& recording : collection.getRecordings()) {
        printRecording(recording);
    }
}

void addRecording(AudioCollection& collection, CollectionService& service) {
    const std::string id = readText("Recording ID: ");
    const std::string title = readText("Title: ");
    const int duration = readNumber("Duration in seconds: ", 1,
                                    std::numeric_limits<int>::max());

    const std::string releaseDate = readText(
        "Release date (YYYY-MM-DD, or leave blank): "
    );
    const std::string description = readText("Description: ");
    const std::string language = readText("Language: ");

    AudioRecording recording(
        id, title, duration, releaseDate, description, language
    );

    service.addRecording(collection, recording);
    std::cout << "\nRecording added successfully.\n";
}

void searchRecordings(
    const AudioCollection& collection,
    SearchService& service
) {
    SearchCriteria criteria;

    std::cout << "\n========== ADVANCED RECORDING SEARCH ==========\n";

    const std::string query = readText(
        "Title or text to search for (blank to skip): "
    );
    if (!query.empty()) {
        criteria.setTextQuery(query);
    }

    const std::string artistId = readText(
        "Artist ID (blank to skip): "
    );
    if (!artistId.empty()) {
        criteria.setArtistId(artistId);
    }

    const std::string genreId = readText(
        "Genre ID (blank to skip): "
    );
    if (!genreId.empty()) {
        criteria.setGenreId(genreId);
    }

    const std::string tagId = readText(
        "Tag ID (blank to skip): "
    );
    if (!tagId.empty()) {
        criteria.setTagId(tagId);
    }

    std::cout << "\nAudio format filter:\n"
              << "0. Any format\n"
              << "1. MP3\n"
              << "2. WAV\n"
              << "3. FLAC\n"
              << "4. AAC\n"
              << "5. OGG\n"
              << "6. M4A\n"
              << "7. WMA\n";

    const int formatChoice = readNumber("Choose format: ", 0, 7);
    if (formatChoice > 0) {
        criteria.setFormat(
            static_cast<AudioFormat>(formatChoice - 1)
        );
    }

    const int favoriteChoice = readNumber(
        "\nFavorites only? (1 Yes, 2 No): ", 1, 2
    );
    criteria.setFavoritesOnly(favoriteChoice == 1);

    const int archivedChoice = readNumber(
        "Include archived recordings? (1 Yes, 2 No): ", 1, 2
    );
    criteria.setIncludeArchived(archivedChoice == 1);

    const Duration minimum = readNumber(
        "Minimum duration in seconds (0 to skip): ",
        0, std::numeric_limits<int>::max()
    );

    const Duration maximum = readNumber(
        "Maximum duration in seconds (0 to skip): ",
        0, std::numeric_limits<int>::max()
    );

    criteria.setDurationRange(minimum, maximum);

    if (!criteria.isValid()) {
        std::cout << "\nInvalid search criteria.\n";
        return;
    }

    const SearchResult result = service.search(collection, criteria);

    std::cout << "\n========== SEARCH RESULTS ==========\n";

    if (result.isEmpty()) {
        std::cout << "No matching recordings found.\n";
        return;
    }

    for (const EntityId& id : result.getRecordingIds()) {
        const AudioRecording* recording = collection.findRecording(id);

        if (recording != nullptr) {
            printRecording(*recording);
        }
    }

    std::cout << "\nMatching recordings: "
              << result.getResultCount() << "\n";
}

void detectDuplicates(
    const AudioCollection& collection,
    DuplicateDetectionService& service
) {
    std::cout << "\n========== DUPLICATE DETECTION ==========\n";

    const std::vector<DuplicateMatch> matches =
        service.findDuplicates(collection);

    if (matches.empty()) {
        std::cout << "No possible duplicate recordings found.\n";
        return;
    }

    for (const DuplicateMatch& match : matches) {
        const AudioRecording* first =
            collection.findRecording(match.getFirstRecordingId());

        const AudioRecording* second =
            collection.findRecording(match.getSecondRecordingId());

        std::cout << "\n----------------------------------------\n"
                  << "First recording: "
                  << match.getFirstRecordingId();

        if (first != nullptr) {
            std::cout << " (" << first->getTitle() << ")";
        }

        std::cout << "\nSecond recording: "
                  << match.getSecondRecordingId();

        if (second != nullptr) {
            std::cout << " (" << second->getTitle() << ")";
        }

        std::cout << "\nSimilarity: "
                  << match.getSimilarityScore() << "%"
                  << "\nConfidence: "
                  << (match.isHighConfidence()
                          ? "High" : "Possible")
                  << "\nReasons:\n";

        for (const std::string& reason : match.getReasons()) {
            std::cout << "- " << reason << "\n";
        }
    }

    std::cout << "\nPossible duplicate pairs: "
              << matches.size() << "\n";
}

void manageRecording(AudioCollection& collection,
                     CollectionService& service) {
    const std::string id = readText("Recording ID: ");

    if (!service.findRecording(collection, id)) {
        std::cout << "Recording not found.\n";
        return;
    }

    std::cout << "\n1. Mark as favorite\n"
              << "2. Remove favorite\n"
              << "3. Archive recording\n"
              << "4. Restore recording\n"
              << "5. View recording\n";

    const int choice = readNumber("Choose an action: ", 1, 5);

    switch (choice) {
        case 1:
            service.markFavorite(collection, id);
            std::cout << "Recording marked as favorite.\n";
            break;
        case 2:
            service.removeFavorite(collection, id);
            std::cout << "Favorite removed.\n";
            break;
        case 3:
            service.archiveRecording(collection, id);
            std::cout << "Recording archived.\n";
            break;
        case 4:
            service.restoreRecording(collection, id);
            std::cout << "Recording restored.\n";
            break;
        case 5:
            printRecording(*service.findRecording(collection, id));
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}
}

void showStatistics(const AudioCollection& collection) {
    long long totalDuration = 0;
    std::size_t favoriteCount = 0;
    std::size_t archivedCount = 0;

    for (const AudioRecording& recording : collection.getRecordings()) {
        totalDuration += recording.getDuration();

        if (recording.isFavorite()) {
            ++favoriteCount;
        }

        if (recording.isArchived()) {
            ++archivedCount;
        }
    }

    std::cout << "\n========== COLLECTION STATISTICS ==========\n"
              << "Total recordings: " << collection.getRecordingCount()
              << "\nArtists: " << collection.getArtistCount()
              << "\nAlbums: " << collection.getAlbumCount()
              << "\nFavorites: " << favoriteCount
              << "\nArchived recordings: " << archivedCount
              << "\nTotal duration: " << totalDuration << " seconds\n";
}

void validateCollection(const AudioCollection& collection) {
    ValidationService service;
    const ValidationResult result = service.validate(collection);

    std::cout << "\n========== VALIDATION ==========\n";

    if (result.isValid()) {
        std::cout << "Collection is valid. No errors found.\n";
    } else {
        std::cout << "Collection contains validation errors.\n";
    }

    std::cout << "Errors: " << result.getErrorCount()
              << "\nWarnings: " << result.getWarningCount() << "\n";
}

void saveCollection(const AudioCollection& collection,
                    const TextFileStorage& storage) {
    storage.save(collection, STORAGE_FILE);
    std::cout << "Collection saved to " << STORAGE_FILE << ".\n";
}

void loadCollection(AudioCollection& collection,
                    const TextFileStorage& storage) {
    if (!std::filesystem::exists(STORAGE_FILE)) {
        std::cout << "No saved collection file exists yet.\n";
        return;
    }

    storage.load(collection, STORAGE_FILE);
    std::cout << "Collection loaded successfully.\n";
}


void printArtist(const Artist& artist) {
    std::cout << "\nArtist ID: " << artist.getArtistId()
              << "\nName: " << artist.getName()
              << "\nBiography: "
              << (artist.getBiography().empty()
                      ? "Not specified" : artist.getBiography())
              << "\nCountry: "
              << (artist.getCountry().empty()
                      ? "Not specified" : artist.getCountry())
              << "\nBirth date: "
              << (artist.getBirthDate().empty()
                      ? "Not specified" : artist.getBirthDate())
              << "\nWebsite: "
              << (artist.getWebsite().empty()
                      ? "Not specified" : artist.getWebsite())
              << "\nStatus: " << (artist.isActive() ? "Active" : "Inactive")
              << "\n";
}

void listArtists(const AudioCollection& collection,
                 const ArtistService& service) {
    const auto& artists = service.getAllArtists(collection);

    if (artists.empty()) {
        std::cout << "\nNo artists have been added yet.\n";
        return;
    }

    for (const Artist& artist : artists) {
        printArtist(artist);
    }
}

void addArtist(AudioCollection& collection, const ArtistService& service) {
    const std::string id = readText("Artist ID: ");
    const std::string name = readText("Artist name: ");
    const std::string biography = readText("Biography: ");
    const std::string country = readText("Country: ");
    const std::string birthDate = readText(
        "Birth date (YYYY-MM-DD, or leave blank): "
    );
    const std::string website = readText("Website: ");

    Artist artist(id, name, biography, country, birthDate, website);
    service.addArtist(collection, artist);

    std::cout << "\nArtist added successfully.\n";
}

void viewArtist(const AudioCollection& collection,
                const ArtistService& service) {
    const std::string id = readText("Artist ID: ");
    const Artist* artist = service.findArtist(collection, id);

    if (artist == nullptr) {
        std::cout << "Artist not found.\n";
        return;
    }

    printArtist(*artist);
}

void updateArtist(AudioCollection& collection,
                  const ArtistService& service) {
    const std::string id = readText("Artist ID to update: ");

    if (service.findArtist(collection, id) == nullptr) {
        std::cout << "Artist not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update biography\n"
              << "3. Update country\n"
              << "4. Update birth date\n"
              << "5. Update website\n";

    const int choice = readNumber("Choose a field: ", 1, 5);

    switch (choice) {
        case 1:
            service.updateName(collection, id, readText("New name: "));
            break;
        case 2:
            service.updateBiography(
                collection, id, readText("New biography: ")
            );
            break;
        case 3:
            service.updateCountry(collection, id, readText("New country: "));
            break;
        case 4:
            service.updateBirthDate(
                collection,
                id,
                readText("New birth date (YYYY-MM-DD): ")
            );
            break;
        case 5:
            service.updateWebsite(collection, id, readText("New website: "));
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "Artist updated successfully.\n";
}

void manageArtistStatus(AudioCollection& collection,
                        const ArtistService& service) {
    const std::string id = readText("Artist ID: ");
    const Artist* artist = service.findArtist(collection, id);

    if (artist == nullptr) {
        std::cout << "Artist not found.\n";
        return;
    }

    if (artist->isActive()) {
        service.deactivateArtist(collection, id);
        std::cout << "Artist deactivated.\n";
    } else {
        service.activateArtist(collection, id);
        std::cout << "Artist activated.\n";
    }
}

void removeArtist(AudioCollection& collection,
                  const ArtistService& service) {
    const std::string id = readText("Artist ID to remove: ");

    if (service.findArtist(collection, id) == nullptr) {
        std::cout << "Artist not found.\n";
        return;
    }

    service.removeArtist(collection, id);
    std::cout << "Artist removed successfully.\n";
}

void artistMenu(AudioCollection& collection, const ArtistService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== ARTIST MANAGEMENT ==========\n"
                  << "1. Add artist\n"
                  << "2. List all artists\n"
                  << "3. View artist details\n"
                  << "4. Update artist\n"
                  << "5. Activate/deactivate artist\n"
                  << "6. Remove artist\n"
                  << "7. Show artist count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 7);

        try {
            switch (choice) {
                case 1:
                    addArtist(collection, service);
                    break;
                case 2:
                    listArtists(collection, service);
                    break;
                case 3:
                    viewArtist(collection, service);
                    break;
                case 4:
                    updateArtist(collection, service);
                    break;
                case 5:
                    manageArtistStatus(collection, service);
                    break;
                case 6:
                    removeArtist(collection, service);
                    break;
                case 7:
                    std::cout << "Total artists: "
                              << service.getArtistCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nArtist operation failed: "
                      << error.what() << "\n";
        }
    }
}


void printAlbum(const AudioCollection& collection, const Album& album) {
    std::cout << "\nAlbum ID: " << album.getAlbumId()
              << "\nTitle: " << album.getTitle()
              << "\nRelease date: "
              << (album.getReleaseDate().empty()
                      ? "Not specified" : album.getReleaseDate())
              << "\nDescription: "
              << (album.getDescription().empty()
                      ? "Not specified" : album.getDescription())
              << "\nRecord label: "
              << (album.getRecordLabel().empty()
                      ? "Not specified" : album.getRecordLabel())
              << "\nArtists:\n";

    if (album.getArtistIds().empty()) {
        std::cout << "  No artists linked.\n";
    }

    for (const EntityId& artistId : album.getArtistIds()) {
        const Artist* artist = collection.findArtist(artistId);
        std::cout << "  " << artistId;

        if (artist != nullptr) {
            std::cout << " - " << artist->getName();
        }

        std::cout << "\n";
    }

    std::cout << "Tracks (" << album.getTrackCount() << "):\n";

    if (album.getTracks().empty()) {
        std::cout << "  No tracks added.\n";
    }

    for (const AlbumTrack& track : album.getTracks()) {
        const AudioRecording* recording =
            collection.findRecording(track.getRecordingId());

        std::cout << "  Disc " << track.getDiscNumber()
                  << ", Track " << track.getTrackNumber()
                  << " | Track ID: " << track.getTrackId()
                  << " | Recording ID: " << track.getRecordingId();

        if (recording != nullptr) {
            std::cout << " | " << recording->getTitle();
        }

        std::cout << "\n";
    }
}

void listAlbums(const AudioCollection& collection,
                const AlbumService& service) {
    const auto& albums = service.getAllAlbums(collection);

    if (albums.empty()) {
        std::cout << "\nNo albums have been added yet.\n";
        return;
    }

    for (const Album& album : albums) {
        printAlbum(collection, album);
    }
}

void addAlbum(AudioCollection& collection, const AlbumService& service) {
    const std::string id = readText("Album ID: ");
    const std::string title = readText("Album title: ");
    const std::string releaseDate = readText(
        "Release date (YYYY-MM-DD, or leave blank): "
    );
    const std::string description = readText("Description: ");
    const std::string recordLabel = readText("Record label: ");

    Album album(id, title, releaseDate, description, recordLabel);
    service.addAlbum(collection, album);

    std::cout << "\nAlbum added successfully.\n";
}

void viewAlbum(const AudioCollection& collection,
               const AlbumService& service) {
    const std::string id = readText("Album ID: ");
    const Album* album = service.findAlbum(collection, id);

    if (album == nullptr) {
        std::cout << "Album not found.\n";
        return;
    }

    printAlbum(collection, *album);
}

void updateAlbum(AudioCollection& collection,
                 const AlbumService& service) {
    const std::string id = readText("Album ID to update: ");

    if (service.findAlbum(collection, id) == nullptr) {
        std::cout << "Album not found.\n";
        return;
    }

    std::cout << "\n1. Update title\n"
              << "2. Update release date\n"
              << "3. Update description\n"
              << "4. Update record label\n";

    const int choice = readNumber("Choose a field: ", 1, 4);

    switch (choice) {
        case 1:
            service.updateTitle(collection, id, readText("New title: "));
            break;
        case 2:
            service.updateReleaseDate(
                collection,
                id,
                readText("New release date (YYYY-MM-DD): ")
            );
            break;
        case 3:
            service.updateDescription(
                collection, id, readText("New description: ")
            );
            break;
        case 4:
            service.updateRecordLabel(
                collection, id, readText("New record label: ")
            );
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "Album updated successfully.\n";
}

void manageAlbumArtists(AudioCollection& collection,
                        const AlbumService& service) {
    const std::string albumId = readText("Album ID: ");
    const Album* album = service.findAlbum(collection, albumId);

    if (album == nullptr) {
        std::cout << "Album not found.\n";
        return;
    }

    std::cout << "\n1. Link artist to album\n"
              << "2. Remove artist from album\n"
              << "3. List linked artists\n";

    const int choice = readNumber("Choose an action: ", 1, 3);

    if (choice == 1) {
        const std::string artistId = readText("Artist ID to link: ");
        service.addArtist(collection, albumId, artistId);
        std::cout << "Artist linked to album successfully.\n";
    } else if (choice == 2) {
        const std::string artistId = readText("Artist ID to remove: ");
        service.removeArtist(collection, albumId, artistId);
        std::cout << "Artist removed from album.\n";
    } else {
        const Album* updatedAlbum = service.findAlbum(collection, albumId);

        if (updatedAlbum->getArtistIds().empty()) {
            std::cout << "No artists linked to this album.\n";
        }

        for (const EntityId& artistId : updatedAlbum->getArtistIds()) {
            const Artist* artist = collection.findArtist(artistId);
            std::cout << artistId;

            if (artist != nullptr) {
                std::cout << " - " << artist->getName();
            }

            std::cout << "\n";
        }
    }
}

void manageAlbumTracks(AudioCollection& collection,
                       const AlbumService& service) {
    const std::string albumId = readText("Album ID: ");

    if (service.findAlbum(collection, albumId) == nullptr) {
        std::cout << "Album not found.\n";
        return;
    }

    std::cout << "\n1. Add recording as a track\n"
              << "2. Remove track\n"
              << "3. Update track position\n"
              << "4. List album tracks\n";

    const int choice = readNumber("Choose an action: ", 1, 4);

    if (choice == 1) {
        const std::string trackId = readText("New track ID: ");
        const std::string recordingId = readText("Recording ID: ");
        const int trackNumber = readNumber("Track number: ", 1, 999);
        const int discNumber = readNumber("Disc number: ", 1, 999);

        AlbumTrack track(trackId, recordingId, trackNumber, discNumber);
        service.addTrack(collection, albumId, track);
        std::cout << "Track added to album successfully.\n";
    } else if (choice == 2) {
        const std::string trackId = readText("Track ID to remove: ");
        service.removeTrack(collection, albumId, trackId);
        std::cout << "Track removed successfully.\n";
    } else if (choice == 3) {
        const std::string trackId = readText("Track ID to update: ");
        const int trackNumber = readNumber("New track number: ", 1, 999);
        const int discNumber = readNumber("New disc number: ", 1, 999);

        service.updateTrackPosition(
            collection, albumId, trackId, discNumber, trackNumber
        );

        std::cout << "Track position updated successfully.\n";
    } else {
        const Album* album = service.findAlbum(collection, albumId);

        if (album->getTracks().empty()) {
            std::cout << "This album has no tracks.\n";
        }

        for (const AlbumTrack& track : album->getTracks()) {
            const AudioRecording* recording =
                collection.findRecording(track.getRecordingId());

            std::cout << "Disc " << track.getDiscNumber()
                      << ", Track " << track.getTrackNumber()
                      << " | " << track.getTrackId()
                      << " | " << track.getRecordingId();

            if (recording != nullptr) {
                std::cout << " | " << recording->getTitle();
            }

            std::cout << "\n";
        }
    }
}

void removeAlbum(AudioCollection& collection,
                 const AlbumService& service) {
    const std::string id = readText("Album ID to remove: ");

    if (service.findAlbum(collection, id) == nullptr) {
        std::cout << "Album not found.\n";
        return;
    }

    service.removeAlbum(collection, id);
    std::cout << "Album removed successfully.\n";
}

void albumMenu(AudioCollection& collection, const AlbumService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== ALBUM MANAGEMENT ==========\n"
                  << "1. Add album\n"
                  << "2. List all albums\n"
                  << "3. View album details\n"
                  << "4. Update album\n"
                  << "5. Manage album artists\n"
                  << "6. Manage album tracks\n"
                  << "7. Remove album\n"
                  << "8. Show album count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addAlbum(collection, service);
                    break;
                case 2:
                    listAlbums(collection, service);
                    break;
                case 3:
                    viewAlbum(collection, service);
                    break;
                case 4:
                    updateAlbum(collection, service);
                    break;
                case 5:
                    manageAlbumArtists(collection, service);
                    break;
                case 6:
                    manageAlbumTracks(collection, service);
                    break;
                case 7:
                    removeAlbum(collection, service);
                    break;
                case 8:
                    std::cout << "Total albums: "
                              << service.getAlbumCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nAlbum operation failed: "
                      << error.what() << "\n";
        }
    }
}


void printGenre(const Genre& genre) {
    std::cout << "\nGenre ID: " << genre.getGenreId()
              << "\nName: " << genre.getName()
              << "\nDescription: "
              << (genre.getDescription().empty()
                      ? "Not specified" : genre.getDescription())
              << "\nParent genre: "
              << (genre.hasParentGenre()
                      ? genre.getParentGenreId() : "None")
              << "\nStatus: " << (genre.isActive() ? "Active" : "Inactive")
              << "\n";
}

void listGenres(const AudioCollection& collection,
                const GenreService& service) {
    const auto& genres = service.getAllGenres(collection);

    if (genres.empty()) {
        std::cout << "\nNo genres have been added yet.\n";
        return;
    }

    for (const Genre& genre : genres) {
        printGenre(genre);
    }
}

void addGenre(AudioCollection& collection, const GenreService& service) {
    const std::string id = readText("Genre ID: ");
    const std::string name = readText("Genre name: ");
    const std::string description = readText("Description: ");
    const std::string parentId = readText(
        "Parent genre ID (leave blank for none): "
    );

    Genre genre(id, name, description, parentId);
    service.addGenre(collection, genre);
    std::cout << "\nGenre added successfully.\n";
}

void viewGenre(const AudioCollection& collection,
               const GenreService& service) {
    const std::string id = readText("Genre ID: ");
    const Genre* genre = service.findGenre(collection, id);

    if (genre == nullptr) {
        std::cout << "Genre not found.\n";
        return;
    }

    printGenre(*genre);
}

void updateGenre(AudioCollection& collection,
                 const GenreService& service) {
    const std::string id = readText("Genre ID to update: ");

    if (service.findGenre(collection, id) == nullptr) {
        std::cout << "Genre not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update description\n"
              << "3. Set parent genre\n"
              << "4. Remove parent genre\n";

    const int choice = readNumber("Choose an action: ", 1, 4);

    switch (choice) {
        case 1:
            service.updateName(collection, id, readText("New name: "));
            break;
        case 2:
            service.updateDescription(
                collection, id, readText("New description: ")
            );
            break;
        case 3:
            service.setParentGenre(
                collection, id, readText("Parent genre ID: ")
            );
            break;
        case 4:
            service.removeParentGenre(collection, id);
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "Genre updated successfully.\n";
}

void manageGenreStatus(AudioCollection& collection,
                       const GenreService& service) {
    const std::string id = readText("Genre ID: ");
    const Genre* genre = service.findGenre(collection, id);

    if (genre == nullptr) {
        std::cout << "Genre not found.\n";
        return;
    }

    if (genre->isActive()) {
        service.deactivateGenre(collection, id);
        std::cout << "Genre deactivated.\n";
    } else {
        service.activateGenre(collection, id);
        std::cout << "Genre activated.\n";
    }
}

void removeGenre(AudioCollection& collection,
                 const GenreService& service) {
    const std::string id = readText("Genre ID to remove: ");

    if (service.findGenre(collection, id) == nullptr) {
        std::cout << "Genre not found.\n";
        return;
    }

    service.removeGenre(collection, id);
    std::cout << "Genre removed successfully.\n";
}

void manageRecordingGenres(AudioCollection& collection,
                           const GenreService& service) {
    const std::string recordingId = readText("Recording ID: ");
    AudioRecording* recording = collection.findRecording(recordingId);

    if (recording == nullptr) {
        std::cout << "Recording not found.\n";
        return;
    }

    std::cout << "\n1. Link genre to recording\n"
              << "2. Remove genre from recording\n"
              << "3. List recording genres\n";

    const int choice = readNumber("Choose an action: ", 1, 3);

    if (choice == 1) {
        const std::string genreId = readText("Genre ID to link: ");

        if (service.findGenre(collection, genreId) == nullptr) {
            std::cout << "Genre not found.\n";
            return;
        }

        recording->addGenre(genreId);
        std::cout << "Genre linked to recording successfully.\n";
    } else if (choice == 2) {
        const std::string genreId = readText("Genre ID to remove: ");

        if (!recording->hasGenre(genreId)) {
            std::cout << "This genre is not linked to the recording.\n";
            return;
        }

        recording->removeGenre(genreId);
        std::cout << "Genre removed from recording.\n";
    } else {
        if (recording->getGenreIds().empty()) {
            std::cout << "No genres linked to this recording.\n";
        }

        for (const EntityId& genreId : recording->getGenreIds()) {
            const Genre* genre = service.findGenre(collection, genreId);
            std::cout << genreId;

            if (genre != nullptr) {
                std::cout << " - " << genre->getName();
            }

            std::cout << "\n";
        }
    }
}

void genreMenu(AudioCollection& collection, const GenreService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== GENRE MANAGEMENT ==========\n"
                  << "1. Add genre\n"
                  << "2. List all genres\n"
                  << "3. View genre details\n"
                  << "4. Update genre\n"
                  << "5. Activate/deactivate genre\n"
                  << "6. Remove genre\n"
                  << "7. Manage recording genres\n"
                  << "8. Show genre count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addGenre(collection, service);
                    break;
                case 2:
                    listGenres(collection, service);
                    break;
                case 3:
                    viewGenre(collection, service);
                    break;
                case 4:
                    updateGenre(collection, service);
                    break;
                case 5:
                    manageGenreStatus(collection, service);
                    break;
                case 6:
                    removeGenre(collection, service);
                    break;
                case 7:
                    manageRecordingGenres(collection, service);
                    break;
                case 8:
                    std::cout << "Total genres: "
                              << service.getGenreCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nGenre operation failed: "
                      << error.what() << "\n";
        }
    }
}

void printTag(const Tag& tag) {
    std::cout << "\nTag ID: " << tag.getTagId()
              << "\nName: " << tag.getName()
              << "\nDescription: "
              << (tag.getDescription().empty()
                      ? "Not specified" : tag.getDescription())
              << "\nCategory: "
              << (tag.getCategory().empty()
                      ? "Not specified" : tag.getCategory())
              << "\nStatus: " << (tag.isActive() ? "Active" : "Inactive")
              << "\n";
}

void listTags(const AudioCollection& collection, const TagService& service) {
    const auto& tags = service.getAllTags(collection);

    if (tags.empty()) {
        std::cout << "\nNo tags have been added yet.\n";
        return;
    }

    for (const Tag& tag : tags) {
        printTag(tag);
    }
}

void addTag(AudioCollection& collection, const TagService& service) {
    const std::string id = readText("Tag ID: ");
    const std::string name = readText("Tag name: ");
    const std::string description = readText("Description: ");
    const std::string category = readText("Category: ");

    Tag tag(id, name, description, category);
    service.addTag(collection, tag);
    std::cout << "\nTag added successfully.\n";
}

void viewTag(const AudioCollection& collection, const TagService& service) {
    const std::string id = readText("Tag ID: ");
    const Tag* tag = service.findTag(collection, id);

    if (tag == nullptr) {
        std::cout << "Tag not found.\n";
        return;
    }

    printTag(*tag);
}

void updateTag(AudioCollection& collection, const TagService& service) {
    const std::string id = readText("Tag ID to update: ");

    if (service.findTag(collection, id) == nullptr) {
        std::cout << "Tag not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update description\n"
              << "3. Update category\n";

    const int choice = readNumber("Choose a field: ", 1, 3);

    switch (choice) {
        case 1:
            service.updateName(collection, id, readText("New name: "));
            break;
        case 2:
            service.updateDescription(
                collection, id, readText("New description: ")
            );
            break;
        case 3:
            service.updateCategory(
                collection, id, readText("New category: ")
            );
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "Tag updated successfully.\n";
}

void manageTagStatus(AudioCollection& collection, const TagService& service) {
    const std::string id = readText("Tag ID: ");
    const Tag* tag = service.findTag(collection, id);

    if (tag == nullptr) {
        std::cout << "Tag not found.\n";
        return;
    }

    if (tag->isActive()) {
        service.deactivateTag(collection, id);
        std::cout << "Tag deactivated.\n";
    } else {
        service.activateTag(collection, id);
        std::cout << "Tag activated.\n";
    }
}

void removeTag(AudioCollection& collection, const TagService& service) {
    const std::string id = readText("Tag ID to remove: ");

    if (service.findTag(collection, id) == nullptr) {
        std::cout << "Tag not found.\n";
        return;
    }

    service.removeTag(collection, id);
    std::cout << "Tag removed successfully.\n";
}

void manageRecordingTags(AudioCollection& collection,
                         const TagService& service) {
    const std::string recordingId = readText("Recording ID: ");
    AudioRecording* recording = collection.findRecording(recordingId);

    if (recording == nullptr) {
        std::cout << "Recording not found.\n";
        return;
    }

    std::cout << "\n1. Link tag to recording\n"
              << "2. Remove tag from recording\n"
              << "3. List recording tags\n";

    const int choice = readNumber("Choose an action: ", 1, 3);

    if (choice == 1) {
        const std::string tagId = readText("Tag ID to link: ");

        if (service.findTag(collection, tagId) == nullptr) {
            std::cout << "Tag not found.\n";
            return;
        }

        recording->addTag(tagId);
        std::cout << "Tag linked to recording successfully.\n";
    } else if (choice == 2) {
        const std::string tagId = readText("Tag ID to remove: ");

        if (!recording->hasTag(tagId)) {
            std::cout << "This tag is not linked to the recording.\n";
            return;
        }

        recording->removeTag(tagId);
        std::cout << "Tag removed from recording.\n";
    } else {
        if (recording->getTagIds().empty()) {
            std::cout << "No tags linked to this recording.\n";
        }

        for (const EntityId& tagId : recording->getTagIds()) {
            const Tag* tag = service.findTag(collection, tagId);
            std::cout << tagId;

            if (tag != nullptr) {
                std::cout << " - " << tag->getName();
            }

            std::cout << "\n";
        }
    }
}

void tagMenu(AudioCollection& collection, const TagService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== TAG MANAGEMENT ==========\n"
                  << "1. Add tag\n"
                  << "2. List all tags\n"
                  << "3. View tag details\n"
                  << "4. Update tag\n"
                  << "5. Activate/deactivate tag\n"
                  << "6. Remove tag\n"
                  << "7. Manage recording tags\n"
                  << "8. Show tag count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addTag(collection, service);
                    break;
                case 2:
                    listTags(collection, service);
                    break;
                case 3:
                    viewTag(collection, service);
                    break;
                case 4:
                    updateTag(collection, service);
                    break;
                case 5:
                    manageTagStatus(collection, service);
                    break;
                case 6:
                    removeTag(collection, service);
                    break;
                case 7:
                    manageRecordingTags(collection, service);
                    break;
                case 8:
                    std::cout << "Total tags: "
                              << service.getTagCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nTag operation failed: "
                      << error.what() << "\n";
        }
    }
}


std::string roleToString(ContributionRole role) {
    switch (role) {
        case ContributionRole::Singer: return "Singer";
        case ContributionRole::Composer: return "Composer";
        case ContributionRole::Songwriter: return "Songwriter";
        case ContributionRole::Producer: return "Producer";
        case ContributionRole::Instrumentalist: return "Instrumentalist";
        case ContributionRole::Arranger: return "Arranger";
        case ContributionRole::Other: return "Other";

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    return "Unknown";
}

ContributionRole readContributionRole() {
    std::cout << "\n1. Singer\n"
              << "2. Composer\n"
              << "3. Songwriter\n"
              << "4. Producer\n"
              << "5. Instrumentalist\n"
              << "6. Arranger\n"
              << "7. Other\n";

    const int choice = readNumber("Choose contribution role: ", 1, 7);

    switch (choice) {
        case 1: return ContributionRole::Singer;
        case 2: return ContributionRole::Composer;
        case 3: return ContributionRole::Songwriter;
        case 4: return ContributionRole::Producer;
        case 5: return ContributionRole::Instrumentalist;
        case 6: return ContributionRole::Arranger;
        default: return ContributionRole::Other;
    }
}

void printContributor(const Contributor& contributor) {
    std::cout << "\nContributor ID: " << contributor.getContributorId()
              << "\nName: " << contributor.getName()
              << "\nBiography: "
              << (contributor.getBiography().empty()
                      ? "Not specified" : contributor.getBiography())
              << "\nContact: "
              << (contributor.getContactInformation().empty()
                      ? "Not specified" : contributor.getContactInformation())
              << "\nCountry: "
              << (contributor.getCountry().empty()
                      ? "Not specified" : contributor.getCountry())
              << "\n";
}

void listContributors(const AudioCollection& collection,
                      const ContributorService& service) {
    const auto& contributors = service.getAllContributors(collection);

    if (contributors.empty()) {
        std::cout << "\nNo contributors have been added yet.\n";
        return;
    }

    for (const Contributor& contributor : contributors) {
        printContributor(contributor);
    }
}

void addContributor(AudioCollection& collection,
                    const ContributorService& service) {
    const std::string id = readText("Contributor ID: ");
    const std::string name = readText("Contributor name: ");
    const std::string biography = readText("Biography: ");
    const std::string contact = readText("Contact information: ");
    const std::string country = readText("Country: ");

    Contributor contributor(id, name, biography, contact, country);
    service.addContributor(collection, contributor);

    std::cout << "\nContributor added successfully.\n";
}

void viewContributor(const AudioCollection& collection,
                     const ContributorService& service) {
    const std::string id = readText("Contributor ID: ");
    const Contributor* contributor = service.findContributor(collection, id);

    if (contributor == nullptr) {
        std::cout << "Contributor not found.\n";
        return;
    }

    printContributor(*contributor);
}

void updateContributor(AudioCollection& collection,
                       const ContributorService& service) {
    const std::string id = readText("Contributor ID to update: ");

    if (service.findContributor(collection, id) == nullptr) {
        std::cout << "Contributor not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update biography\n"
              << "3. Update contact information\n"
              << "4. Update country\n";

    const int choice = readNumber("Choose a field: ", 1, 4);

    switch (choice) {
        case 1:
            service.updateName(collection, id, readText("New name: "));
            break;
        case 2:
            service.updateBiography(
                collection, id, readText("New biography: ")
            );
            break;
        case 3:
            service.updateContactInformation(
                collection, id, readText("New contact information: ")
            );
            break;
        case 4:
            service.updateCountry(collection, id, readText("New country: "));
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "Contributor updated successfully.\n";
}

void removeContributor(AudioCollection& collection,
                       const ContributorService& service) {
    const std::string id = readText("Contributor ID to remove: ");

    if (service.findContributor(collection, id) == nullptr) {
        std::cout << "Contributor not found.\n";
        return;
    }

    service.removeContributor(collection, id);
    std::cout << "Contributor removed successfully.\n";
}

void contributorMenu(AudioCollection& collection,
                     const ContributorService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== CONTRIBUTOR MANAGEMENT ==========\n"
                  << "1. Add contributor\n"
                  << "2. List all contributors\n"
                  << "3. View contributor details\n"
                  << "4. Update contributor\n"
                  << "5. Remove contributor\n"
                  << "6. Show contributor count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 6);

        try {
            switch (choice) {
                case 1:
                    addContributor(collection, service);
                    break;
                case 2:
                    listContributors(collection, service);
                    break;
                case 3:
                    viewContributor(collection, service);
                    break;
                case 4:
                    updateContributor(collection, service);
                    break;
                case 5:
                    removeContributor(collection, service);
                    break;
                case 6:
                    std::cout << "Total contributors: "
                              << service.getContributorCount(collection)
                              << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nContributor operation failed: "
                      << error.what() << "\n";
        }
    }
}

void printContribution(const AudioCollection& collection,
                       const Contribution& contribution) {
    const Contributor* contributor =
        collection.findContributor(contribution.getContributorId());

    const AudioRecording* recording =
        collection.findRecording(contribution.getRecordingId());

    std::cout << "\nContribution ID: " << contribution.getContributionId()
              << "\nRecording: " << contribution.getRecordingId();

    if (recording != nullptr) {
        std::cout << " - " << recording->getTitle();
    }

    std::cout << "\nContributor: " << contribution.getContributorId();

    if (contributor != nullptr) {
        std::cout << " - " << contributor->getName();
    }

    std::cout << "\nRole: " << roleToString(contribution.getRole())
              << "\nDescription: "
              << (contribution.getDescription().empty()
                      ? "Not specified" : contribution.getDescription())
              << "\n";
}

void listContributions(const AudioCollection& collection,
                       const ContributionService& service) {
    const auto& contributions = service.getAllContributions(collection);

    if (contributions.empty()) {
        std::cout << "\nNo contributions have been recorded yet.\n";
        return;
    }

    for (const Contribution& contribution : contributions) {
        printContribution(collection, contribution);
    }
}

void addContribution(AudioCollection& collection,
                     const ContributionService& service) {
    const std::string id = readText("Contribution ID: ");
    const std::string recordingId = readText("Recording ID: ");
    const std::string contributorId = readText("Contributor ID: ");
    const ContributionRole role = readContributionRole();
    const std::string description = readText("Description: ");

    Contribution contribution(
        id, recordingId, contributorId, role, description
    );

    service.addContribution(collection, contribution);
    std::cout << "\nContribution added successfully.\n";
}

void viewContribution(const AudioCollection& collection,
                      const ContributionService& service) {
    const std::string id = readText("Contribution ID: ");
    const Contribution* contribution = service.findContribution(collection, id);

    if (contribution == nullptr) {
        std::cout << "Contribution not found.\n";
        return;
    }

    printContribution(collection, *contribution);
}

void updateContribution(AudioCollection& collection,
                        const ContributionService& service) {
    const std::string id = readText("Contribution ID to update: ");

    if (service.findContribution(collection, id) == nullptr) {
        std::cout << "Contribution not found.\n";
        return;
    }

    std::cout << "\n1. Update role\n"
              << "2. Update description\n";

    const int choice = readNumber("Choose a field: ", 1, 2);

    if (choice == 1) {
        service.updateRole(collection, id, readContributionRole());
    } else {
        service.updateDescription(
            collection, id, readText("New description: ")
        );
    }

    std::cout << "Contribution updated successfully.\n";
}

void removeContribution(AudioCollection& collection,
                        const ContributionService& service) {
    const std::string id = readText("Contribution ID to remove: ");

    if (service.findContribution(collection, id) == nullptr) {
        std::cout << "Contribution not found.\n";
        return;
    }

    service.removeContribution(collection, id);
    std::cout << "Contribution removed successfully.\n";
}

void findContributionsByRecording(
    const AudioCollection& collection,
    const ContributionService& service) {
    const std::string recordingId = readText("Recording ID: ");
    const auto contributions = service.findByRecording(collection, recordingId);

    if (contributions.empty()) {
        std::cout << "No contributions found for this recording.\n";
        return;
    }

    for (const Contribution& contribution : contributions) {
        printContribution(collection, contribution);
    }
}

void findContributionsByContributor(
    const AudioCollection& collection,
    const ContributionService& service) {
    const std::string contributorId = readText("Contributor ID: ");
    const auto contributions =
        service.findByContributor(collection, contributorId);

    if (contributions.empty()) {
        std::cout << "No contributions found for this contributor.\n";
        return;
    }

    for (const Contribution& contribution : contributions) {
        printContribution(collection, contribution);
    }
}

void contributionMenu(AudioCollection& collection,
                      const ContributionService& service) {
    bool running = true;

    while (running) {
        std::cout << "\n========== CONTRIBUTION MANAGEMENT ==========\n"
                  << "1. Add contribution\n"
                  << "2. List all contributions\n"
                  << "3. View contribution details\n"
                  << "4. Update contribution\n"
                  << "5. Remove contribution\n"
                  << "6. Find contributions by recording\n"
                  << "7. Find contributions by contributor\n"
                  << "8. Show contribution count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addContribution(collection, service);
                    break;
                case 2:
                    listContributions(collection, service);
                    break;
                case 3:
                    viewContribution(collection, service);
                    break;
                case 4:
                    updateContribution(collection, service);
                    break;
                case 5:
                    removeContribution(collection, service);
                    break;
                case 6:
                    findContributionsByRecording(collection, service);
                    break;
                case 7:
                    findContributionsByContributor(collection, service);
                    break;
                case 8:
                    std::cout << "Total contributions: "
                              << service.getContributionCount(collection)
                              << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nContribution operation failed: "
                      << error.what() << "\n";
        }
    }
}


void printCollectionGroup(
    const AudioCollection& collection,
    const CollectionGroup& group
) {
    std::cout << "\nGroup ID: " << group.getGroupId()
              << "\nName: " << group.getName()
              << "\nDescription: "
              << (group.getDescription().empty()
                      ? "Not specified" : group.getDescription())
              << "\nStatus: " << (group.isActive() ? "Active" : "Inactive")
              << "\nRecording count: " << group.getRecordingCount()
              << "\nRecordings:\n";

    if (!group.hasRecordings()) {
        std::cout << "  No recordings in this group.\n";
        return;
    }

    for (const EntityId& recordingId : group.getRecordingIds()) {
        const AudioRecording* recording =
            collection.findRecording(recordingId);

        if (recording != nullptr) {
            std::cout << "  " << recordingId << " - "
                      << recording->getTitle() << "\n";
        }
    }
}

void listCollectionGroups(
    const AudioCollection& collection,
    const CollectionGroupService& service
) {
    const auto& groups = service.getAllGroups(collection);

    if (groups.empty()) {
        std::cout << "\nNo collection groups have been created yet.\n";
        return;
    }

    for (const CollectionGroup& group : groups) {
        printCollectionGroup(collection, group);
    }
}

void addCollectionGroup(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string id = readText("Group ID: ");
    const std::string name = readText("Group name: ");
    const std::string description = readText("Description: ");

    CollectionGroup group(id, name, description);
    service.addGroup(collection, group);

    std::cout << "\nCollection group added successfully.\n";
}

void viewCollectionGroup(
    const AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string id = readText("Group ID: ");
    const CollectionGroup* group = service.findGroup(collection, id);

    if (group == nullptr) {
        std::cout << "Collection group not found.\n";
        return;
    }

    printCollectionGroup(collection, *group);
}

void updateCollectionGroup(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string id = readText("Group ID to update: ");

    if (service.findGroup(collection, id) == nullptr) {
        std::cout << "Collection group not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update description\n";

    const int choice = readNumber("Choose a field: ", 1, 2);

    if (choice == 1) {
        service.updateName(collection, id, readText("New name: "));
    } else {
        service.updateDescription(
            collection, id, readText("New description: ")
        );
    }

    std::cout << "Collection group updated successfully.\n";
}

void manageGroupRecordings(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string groupId = readText("Group ID: ");

    if (service.findGroup(collection, groupId) == nullptr) {
        std::cout << "Collection group not found.\n";
        return;
    }

    std::cout << "\n1. Add recording to group\n"
              << "2. Remove recording from group\n"
              << "3. List group recordings\n";

    const int choice = readNumber("Choose an action: ", 1, 3);

    if (choice == 1) {
        const std::string recordingId = readText("Recording ID to add: ");
        service.addRecording(collection, groupId, recordingId);
        std::cout << "Recording added to group successfully.\n";
    } else if (choice == 2) {
        const std::string recordingId =
            readText("Recording ID to remove: ");
        service.removeRecording(collection, groupId, recordingId);
        std::cout << "Recording removed from group successfully.\n";
    } else {
        const CollectionGroup* group = service.findGroup(collection, groupId);
        printCollectionGroup(collection, *group);
    }
}

void manageCollectionGroupStatus(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string id = readText("Group ID: ");
    const CollectionGroup* group = service.findGroup(collection, id);

    if (group == nullptr) {
        std::cout << "Collection group not found.\n";
        return;
    }

    if (group->isActive()) {
        service.deactivateGroup(collection, id);
        std::cout << "Collection group deactivated.\n";
    } else {
        service.activateGroup(collection, id);
        std::cout << "Collection group activated.\n";
    }
}

void removeCollectionGroup(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    const std::string id = readText("Group ID to remove: ");

    if (service.findGroup(collection, id) == nullptr) {
        std::cout << "Collection group not found.\n";
        return;
    }

    service.removeGroup(collection, id);
    std::cout << "Collection group removed successfully.\n";
}

void collectionGroupMenu(
    AudioCollection& collection,
    const CollectionGroupService& service
) {
    bool running = true;

    while (running) {
        std::cout << "\n========== COLLECTION GROUP MANAGEMENT ==========\n"
                  << "1. Add collection group\n"
                  << "2. List all groups\n"
                  << "3. View group details\n"
                  << "4. Update group\n"
                  << "5. Manage group recordings\n"
                  << "6. Activate/deactivate group\n"
                  << "7. Remove group\n"
                  << "8. Show group count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addCollectionGroup(collection, service);
                    break;
                case 2:
                    listCollectionGroups(collection, service);
                    break;
                case 3:
                    viewCollectionGroup(collection, service);
                    break;
                case 4:
                    updateCollectionGroup(collection, service);
                    break;
                case 5:
                    manageGroupRecordings(collection, service);
                    break;
                case 6:
                    manageCollectionGroupStatus(collection, service);
                    break;
                case 7:
                    removeCollectionGroup(collection, service);
                    break;
                case 8:
                    std::cout << "Collection group count: "
                              << service.getGroupCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nCollection group operation failed: "
                      << error.what() << "\n";
        }
    }
}


void printPlaylist(
    const AudioCollection& collection,
    const Playlist& playlist
) {
    std::cout << "\nPlaylist ID: " << playlist.getPlaylistId()
              << "\nName: " << playlist.getName()
              << "\nDescription: "
              << (playlist.getDescription().empty()
                      ? "Not specified" : playlist.getDescription())
              << "\nStatus: " << (playlist.isActive() ? "Active" : "Inactive")
              << "\nTrack count: " << playlist.getEntryCount()
              << "\nTracks:\n";

    if (!playlist.hasEntries()) {
        std::cout << "  No recordings in this playlist.\n";
        return;
    }

    for (const PlaylistEntry& entry : playlist.getEntries()) {
        const AudioRecording* recording =
            collection.findRecording(entry.getRecordingId());

        std::cout << "  Position " << entry.getPosition()
                  << " | Entry: " << entry.getEntryId()
                  << " | Recording: " << entry.getRecordingId();

        if (recording != nullptr) {
            std::cout << " - " << recording->getTitle();
        }

        if (!entry.getNote().empty()) {
            std::cout << " | Note: " << entry.getNote();
        }

        std::cout << "\n";
    }
}

void listPlaylists(
    const AudioCollection& collection,
    const PlaylistService& service
) {
    if (service.getPlaylistCount(collection) == 0) {
        std::cout << "\nNo playlists have been created.\n";
        return;
    }

    for (const Playlist& playlist : service.getAllPlaylists(collection)) {
        printPlaylist(collection, playlist);
    }
}

void addPlaylist(
    AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID: ");
    const std::string name = readText("Playlist name: ");
    const std::string description = readText("Description: ");

    service.addPlaylist(collection, Playlist(id, name, description));
    std::cout << "\nPlaylist created successfully.\n";
}

void viewPlaylist(
    const AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID: ");
    const Playlist* playlist = service.findPlaylist(collection, id);

    if (playlist == nullptr) {
        std::cout << "\nPlaylist was not found.\n";
        return;
    }

    printPlaylist(collection, *playlist);
}

void updatePlaylist(
    AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID to update: ");

    if (service.findPlaylist(collection, id) == nullptr) {
        std::cout << "\nPlaylist was not found.\n";
        return;
    }

    std::cout << "\n1. Update name\n"
              << "2. Update description\n";

    const int choice = readNumber("Choose a field: ", 1, 2);

    if (choice == 1) {
        service.updateName(collection, id, readText("New name: "));
    } else {
        service.updateDescription(
            collection, id, readText("New description: ")
        );
    }

    std::cout << "Playlist updated successfully.\n";
}

void managePlaylistEntries(
    AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID: ");
    const Playlist* playlist = service.findPlaylist(collection, id);

    if (playlist == nullptr) {
        std::cout << "\nPlaylist was not found.\n";
        return;
    }

    std::cout << "\n1. Add recording\n"
              << "2. Remove recording\n"
              << "3. Move recording to another position\n"
              << "4. List playlist recordings\n";

    const int choice = readNumber("Choose an action: ", 1, 4);

    if (choice == 1) {
        const std::string entryId = readText("Playlist entry ID: ");
        const std::string recordingId = readText("Recording ID: ");
        const int position = readNumber(
            "Position: ", 1,
            static_cast<int>(playlist->getEntryCount()) + 1
        );
        const std::string note = readText("Note (optional): ");

        service.addEntry(
            collection,
            id,
            PlaylistEntry(entryId, recordingId, position, note)
        );

        std::cout << "Recording added to playlist successfully.\n";
    } else if (choice == 2) {
        const std::string entryId = readText("Playlist entry ID: ");
        service.removeEntry(collection, id, entryId);
        std::cout << "Recording removed from playlist successfully.\n";
    } else if (choice == 3) {
        if (playlist->getEntryCount() == 0) {
            std::cout << "This playlist has no recordings to move.\n";
            return;
        }

        const std::string entryId = readText("Playlist entry ID: ");
        const int position = readNumber(
            "New position: ", 1,
            static_cast<int>(playlist->getEntryCount())
        );

        service.moveEntry(collection, id, entryId, position);
        std::cout << "Playlist order updated successfully.\n";
    } else {
        printPlaylist(collection, *playlist);
    }
}

void managePlaylistStatus(
    AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID: ");
    const Playlist* playlist = service.findPlaylist(collection, id);

    if (playlist == nullptr) {
        std::cout << "\nPlaylist was not found.\n";
        return;
    }

    if (playlist->isActive()) {
        service.deactivatePlaylist(collection, id);
        std::cout << "Playlist deactivated successfully.\n";
    } else {
        service.activatePlaylist(collection, id);
        std::cout << "Playlist activated successfully.\n";
    }
}

void removePlaylist(
    AudioCollection& collection,
    const PlaylistService& service
) {
    const std::string id = readText("Playlist ID to remove: ");
    service.removePlaylist(collection, id);
    std::cout << "Playlist removed successfully.\n";
}

void playlistMenu(
    AudioCollection& collection,
    const PlaylistService& service
) {
    bool running = true;

    while (running) {
        std::cout << "\n========== PLAYLIST MANAGEMENT ==========\n"
                  << "1. Create playlist\n"
                  << "2. List all playlists\n"
                  << "3. View playlist details\n"
                  << "4. Update playlist\n"
                  << "5. Manage playlist recordings\n"
                  << "6. Activate/deactivate playlist\n"
                  << "7. Remove playlist\n"
                  << "8. Show playlist count\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addPlaylist(collection, service);
                    break;
                case 2:
                    listPlaylists(collection, service);
                    break;
                case 3:
                    viewPlaylist(collection, service);
                    break;
                case 4:
                    updatePlaylist(collection, service);
                    break;
                case 5:
                    managePlaylistEntries(collection, service);
                    break;
                case 6:
                    managePlaylistStatus(collection, service);
                    break;
                case 7:
                    removePlaylist(collection, service);
                    break;
                case 8:
                    std::cout << "Playlist count: "
                              << service.getPlaylistCount(collection) << "\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nPlaylist operation failed: "
                      << error.what() << "\n";
        }
    }
}


void printListeningSession(
    const AudioCollection& collection,
    const ListeningSession& session
) {
    const AudioRecording* recording =
        collection.findRecording(session.getRecordingId());

    std::cout << "\nSession ID: " << session.getSessionId()
              << "\nRecording: " << session.getRecordingId();

    if (recording != nullptr) {
        std::cout << " - " << recording->getTitle();
    }

    std::cout << "\nListened at: " << session.getListenedAt()
              << "\nDuration: " << session.getDurationSeconds()
              << " seconds"
              << "\nNotes: "
              << (session.hasNotes() ? session.getNotes() : "None")
              << "\n";
}

void listListeningSessions(
    const AudioCollection& collection,
    const ListeningHistoryService& service
) {
    const auto& sessions = service.getAllSessions(collection);

    if (sessions.empty()) {
        std::cout << "\nNo listening sessions recorded.\n";
        return;
    }

    for (const ListeningSession& session : sessions) {
        printListeningSession(collection, session);
    }
}

void addListeningSession(
    AudioCollection& collection,
    const ListeningHistoryService& service
) {
    const std::string sessionId = readText("Session ID: ");
    const std::string recordingId = readText("Recording ID: ");
    const std::string listenedAt = readText(
        "Date and time (YYYY-MM-DDTHH:MM:SS): "
    );
    const int duration = readNumber(
        "Listening duration in seconds: ", 1,
        std::numeric_limits<int>::max()
    );
    const std::string notes = readText("Notes (optional): ");

    const ListeningSession session(
        sessionId, recordingId, listenedAt, duration, notes
    );

    service.addSession(collection, session);
    std::cout << "\nListening session added successfully.\n";
}

void viewSessionsForRecording(
    const AudioCollection& collection,
    const ListeningHistoryService& service
) {
    const std::string recordingId = readText("Recording ID: ");
    const auto sessions = service.findByRecording(collection, recordingId);

    if (sessions.empty()) {
        std::cout << "\nNo listening sessions found for this recording.\n";
        return;
    }

    for (const ListeningSession* session : sessions) {
        printListeningSession(collection, *session);
    }

    std::cout << "Total listening time for this recording: "
              << service.getListeningSecondsForRecording(
                     collection, recordingId
                 )
              << " seconds\n";
}

void updateListeningSession(
    AudioCollection& collection,
    const ListeningHistoryService& service
) {
    const std::string sessionId = readText("Session ID to update: ");
    const ListeningSession* session =
        service.findSession(collection, sessionId);

    if (session == nullptr) {
        std::cout << "\nListening session was not found.\n";
        return;
    }

    printListeningSession(collection, *session);

    std::cout << "\n1. Update date and time\n"
              << "2. Update duration\n"
              << "3. Update notes\n";

    const int choice = readNumber("Choose a field: ", 1, 3);

    if (choice == 1) {
        service.updateListenedAt(
            collection,
            sessionId,
            readText("New date and time (YYYY-MM-DDTHH:MM:SS): ")
        );
    } else if (choice == 2) {
        service.updateDuration(
            collection,
            sessionId,
            readNumber(
                "New duration in seconds: ", 1,
                std::numeric_limits<int>::max()
            )
        );
    } else {
        service.updateNotes(
            collection, sessionId, readText("New notes: ")
        );
    }

    std::cout << "\nListening session updated successfully.\n";
}

void removeListeningSession(
    AudioCollection& collection,
    const ListeningHistoryService& service
) {
    const std::string sessionId = readText("Session ID to remove: ");
    service.removeSession(collection, sessionId);
    std::cout << "\nListening session removed successfully.\n";
}


void printRatingDetails(
    const AudioCollection& collection,
    const Rating& rating
) {
    const AudioRecording* recording =
        collection.findRecording(rating.getRecordingId());

    std::cout << "\nRating ID: " << rating.getRatingId()
              << "\nRecording: " << rating.getRecordingId();

    if (recording != nullptr) {
        std::cout << " - " << recording->getTitle();
    }

    std::cout << "\nScore: " << rating.getScore() << "/5"
              << "\nRated at: " << rating.getRatedAt()
              << "\nComment: " << rating.getComment() << "\n";
}

void printReviewDetails(
    const AudioCollection& collection,
    const Review& review
) {
    const AudioRecording* recording =
        collection.findRecording(review.getRecordingId());

    std::cout << "\nReview ID: " << review.getReviewId()
              << "\nRecording: " << review.getRecordingId();

    if (recording != nullptr) {
        std::cout << " - " << recording->getTitle();
    }

    std::cout << "\nTitle: " << review.getTitle()
              << "\nContent: " << review.getContent()
              << "\nCreated at: " << review.getCreatedAt()
              << "\nUpdated at: " << review.getUpdatedAt()
              << "\nStatus: " << (review.isActive() ? "Active" : "Inactive")
              << "\n";
}

void addRating(
    AudioCollection& collection,
    const RatingService& service
) {
    const std::string ratingId = readText("Rating ID: ");
    const std::string recordingId = readText("Recording ID: ");
    const int score = readNumber("Score (1-5): ", 1, 5);
    const std::string comment = readText("Comment (optional): ");

    Rating rating(
        ratingId,
        recordingId,
        score,
        DateTimeUtility::currentDateTime(),
        comment
    );

    service.addRating(collection, rating);
    std::cout << "\nRating added successfully.\n";
}

void listRatings(
    const AudioCollection& collection,
    const RatingService& service
) {
    const auto& ratings = service.getAllRatings(collection);

    if (ratings.empty()) {
        std::cout << "\nNo ratings found.\n";
        return;
    }

    for (const Rating& rating : ratings) {
        printRatingDetails(collection, rating);
    }

    std::cout << "\nTotal ratings: " << service.getRatingCount(collection)
              << "\n";
}

void showRatingsForRecording(
    const AudioCollection& collection,
    const RatingService& service
) {
    const std::string recordingId = readText("Recording ID: ");
    const auto ratings = service.findByRecording(collection, recordingId);

    if (ratings.empty()) {
        std::cout << "\nNo ratings found for this recording.\n";
    } else {
        for (const Rating& rating : ratings) {
            printRatingDetails(collection, rating);
        }
    }

    std::cout << "\nAverage rating: "
              << service.getAverageRatingForRecording(collection, recordingId)
              << "/5\n";
}

void updateRating(
    AudioCollection& collection,
    const RatingService& service
) {
    const std::string ratingId = readText("Rating ID to update: ");

    if (service.findRating(collection, ratingId) == nullptr) {
        std::cout << "\nRating not found.\n";
        return;
    }

    std::cout << "1. Update score\n"
              << "2. Update comment\n"
              << "3. Update rated-at timestamp\n";

    const int choice = readNumber("Choose an option: ", 1, 3);

    if (choice == 1) {
        const int score = readNumber("New score (1-5): ", 1, 5);
        service.updateScore(collection, ratingId, score);
    } else if (choice == 2) {
        service.updateComment(
            collection,
            ratingId,
            readText("New comment: ")
        );
    } else {
        service.updateRatedAt(
            collection,
            ratingId,
            readText("New timestamp (YYYY-MM-DDTHH:MM:SS): ")
        );
    }

    std::cout << "\nRating updated successfully.\n";
}

void removeRating(
    AudioCollection& collection,
    const RatingService& service
) {
    const std::string ratingId = readText("Rating ID to remove: ");
    service.removeRating(collection, ratingId);
    std::cout << "\nRating removed successfully.\n";
}

void addReview(
    AudioCollection& collection,
    const ReviewService& service
) {
    const std::string reviewId = readText("Review ID: ");
    const std::string recordingId = readText("Recording ID: ");
    const std::string title = readText("Review title: ");
    const std::string content = readText("Review content: ");

    Review review(
        reviewId,
        recordingId,
        title,
        content,
        DateTimeUtility::currentDateTime()
    );

    service.addReview(collection, review);
    std::cout << "\nReview added successfully.\n";
}

void listReviews(
    const AudioCollection& collection,
    const ReviewService& service
) {
    const auto& reviews = service.getAllReviews(collection);

    if (reviews.empty()) {
        std::cout << "\nNo reviews found.\n";
        return;
    }

    for (const Review& review : reviews) {
        printReviewDetails(collection, review);
    }

    std::cout << "\nTotal reviews: " << service.getReviewCount(collection)
              << "\n";
}

void showReviewsForRecording(
    const AudioCollection& collection,
    const ReviewService& service
) {
    const std::string recordingId = readText("Recording ID: ");
    const auto reviews = service.findByRecording(collection, recordingId);

    if (reviews.empty()) {
        std::cout << "\nNo reviews found for this recording.\n";
        return;
    }

    for (const Review& review : reviews) {
        printReviewDetails(collection, review);
    }
}

void updateReview(
    AudioCollection& collection,
    const ReviewService& service
) {
    const std::string reviewId = readText("Review ID to update: ");

    if (service.findReview(collection, reviewId) == nullptr) {
        std::cout << "\nReview not found.\n";
        return;
    }

    std::cout << "1. Update title\n"
              << "2. Update content\n";

    const int choice = readNumber("Choose an option: ", 1, 2);

    if (choice == 1) {
        service.updateTitle(
            collection,
            reviewId,
            readText("New title: ")
        );
    } else {
        service.updateContent(
            collection,
            reviewId,
            readText("New content: ")
        );
    }

    service.updateEditedAt(
        collection,
        reviewId,
        DateTimeUtility::currentDateTime()
    );

    std::cout << "\nReview updated successfully.\n";
}

void changeReviewStatus(
    AudioCollection& collection,
    const ReviewService& service
) {
    const std::string reviewId = readText("Review ID: ");

    if (service.findReview(collection, reviewId) == nullptr) {
        std::cout << "\nReview not found.\n";
        return;
    }

    std::cout << "1. Activate review\n"
              << "2. Deactivate review\n";

    const int choice = readNumber("Choose an option: ", 1, 2);

    if (choice == 1) {
        service.activateReview(collection, reviewId);
        std::cout << "\nReview activated.\n";
    } else {
        service.deactivateReview(collection, reviewId);
        std::cout << "\nReview deactivated.\n";
    }
}

void removeReview(
    AudioCollection& collection,
    const ReviewService& service
) {
    const std::string reviewId = readText("Review ID to remove: ");
    service.removeReview(collection, reviewId);
    std::cout << "\nReview removed successfully.\n";
}

void ratingReviewMenu(
    AudioCollection& collection,
    const RatingService& ratingService,
    const ReviewService& reviewService
) {
    bool running = true;

    while (running) {
        std::cout << "\n========== RATINGS AND REVIEWS ==========\n"
                  << "1. Add rating\n"
                  << "2. List all ratings\n"
                  << "3. View ratings for a recording\n"
                  << "4. Update rating\n"
                  << "5. Remove rating\n"
                  << "6. Add review\n"
                  << "7. List all reviews\n"
                  << "8. View reviews for a recording\n"
                  << "9. Update review\n"
                  << "10. Activate/deactivate review\n"
                  << "11. Remove review\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 11);

        try {
            switch (choice) {
                case 1:
                    addRating(collection, ratingService);
                    break;
                case 2:
                    listRatings(collection, ratingService);
                    break;
                case 3:
                    showRatingsForRecording(collection, ratingService);
                    break;
                case 4:
                    updateRating(collection, ratingService);
                    break;
                case 5:
                    removeRating(collection, ratingService);
                    break;
                case 6:
                    addReview(collection, reviewService);
                    break;
                case 7:
                    listReviews(collection, reviewService);
                    break;
                case 8:
                    showReviewsForRecording(collection, reviewService);
                    break;
                case 9:
                    updateReview(collection, reviewService);
                    break;
                case 10:
                    changeReviewStatus(collection, reviewService);
                    break;
                case 11:
                    removeReview(collection, reviewService);
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nRating/review operation failed: "
                      << error.what() << "\n";
        }
    }
}

void listeningHistoryMenu(
    AudioCollection& collection,
    const ListeningHistoryService& service
) {
    bool running = true;

    while (running) {
        std::cout << "\n========== LISTENING HISTORY MANAGEMENT ==========\n"
                  << "1. Add listening session\n"
                  << "2. List all sessions\n"
                  << "3. View sessions for a recording\n"
                  << "4. Update listening session\n"
                  << "5. Remove listening session\n"
                  << "6. Show total listening time\n"
                  << "7. Show listening time for a recording\n"
                  << "8. Clear listening history\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addListeningSession(collection, service);
                    break;
                case 2:
                    listListeningSessions(collection, service);
                    break;
                case 3:
                    viewSessionsForRecording(collection, service);
                    break;
                case 4:
                    updateListeningSession(collection, service);
                    break;
                case 5:
                    removeListeningSession(collection, service);
                    break;
                case 6:
                    std::cout << "\nTotal listening time: "
                              << service.getTotalListeningSeconds(collection)
                              << " seconds\n";
                    break;
                case 7: {
                    const std::string recordingId =
                        readText("Recording ID: ");
                    std::cout << "\nListening time: "
                              << service.getListeningSecondsForRecording(
                                     collection, recordingId
                                 )
                              << " seconds\n";
                    break;
                }
                case 8:
                    service.clearHistory(collection);
                    std::cout << "\nListening history cleared.\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nListening history operation failed: "
                      << error.what() << "\n";
        }
    }
}


AudioFormat readAudioFormat() {
    std::cout << "Audio format:\n"
              << "1. MP3\n"
              << "2. WAV\n"
              << "3. FLAC\n"
              << "4. AAC\n"
              << "5. OGG\n"
              << "6. M4A\n"
              << "7. WMA\n";

    switch (readNumber("Choose format: ", 1, 7)) {
        case 1: return AudioFormat::MP3;
        case 2: return AudioFormat::WAV;
        case 3: return AudioFormat::FLAC;
        case 4: return AudioFormat::AAC;
        case 5: return AudioFormat::OGG;
        case 6: return AudioFormat::M4A;
        case 7: return AudioFormat::WMA;

        default: return AudioFormat::Unknown;
}

    return AudioFormat::Unknown;
}

std::string audioFormatName(AudioFormat format) {
    switch (format) {
        case AudioFormat::MP3: return "MP3";
        case AudioFormat::WAV: return "WAV";
        case AudioFormat::FLAC: return "FLAC";
        case AudioFormat::AAC: return "AAC";
        case AudioFormat::OGG: return "OGG";
        case AudioFormat::M4A: return "M4A";
        case AudioFormat::WMA: return "WMA";

        default: return "Unknown";
}

    return "Unknown";
}

void printAudioFile(const AudioFile& file) {
    std::cout << "\nFile ID: " << file.getFileId()
              << "\nFile name: " << file.getFileName()
              << "\nPath: " << file.getFilePath().string()
              << "\nFormat: " << audioFormatName(file.getFormat())
              << "\nSize: " << file.getFileSize() << " bytes"
              << "\nBitrate: " << file.getBitrate() << " kbps"
              << "\nSample rate: " << file.getSampleRate() << " Hz"
              << "\nChannels: " << file.getChannels()
              << "\nExists: " << (file.fileExists() ? "Yes" : "No")
              << "\nExtension matches format: "
              << (file.extensionMatchesFormat() ? "Yes" : "No")
              << "\n";
}

void addAudioFile(
    AudioCollection& collection,
    const AudioFileService& service
) {
    const std::string id = readText("File ID: ");
    const std::string filePath = readText("File path: ");
    const AudioFormat format = readAudioFormat();

    const int size = readNumber("File size in bytes (0 if unknown): ", 0, 2147483647);
    const int bitrate = readNumber("Bitrate in kbps (0 if unknown): ", 0, 1000000);
    const int sampleRate = readNumber("Sample rate in Hz (0 if unknown): ", 0, 1000000);
    const int channels = readNumber("Number of channels (0 if unknown): ", 0, 100);

    AudioFile file(
        id,
        filePath,
        format,
        static_cast<FileSize>(size),
        bitrate,
        sampleRate,
        channels
    );

    service.addAudioFile(collection, file);
    std::cout << "\nAudio file added successfully.\n";
}

void listAudioFiles(
    const AudioCollection& collection,
    const AudioFileService& service
) {
    const auto& files = service.getAllAudioFiles(collection);

    if (files.empty()) {
        std::cout << "\nNo audio files found.\n";
        return;
    }

    for (const auto& file : files) {
        printAudioFile(file);
    }

    std::cout << "\nTotal audio files: " << service.getAudioFileCount(collection)
              << "\n";
}

void updateAudioFilePath(
    AudioCollection& collection,
    const AudioFileService& service
) {
    const std::string id = readText("File ID: ");
    const std::string newPath = readText("New file path: ");

    service.updateFilePath(collection, id, newPath);
    std::cout << "\nAudio file path updated successfully.\n";
}

void updateAudioFileDetails(
    AudioCollection& collection,
    const AudioFileService& service
) {
    const std::string id = readText("File ID: ");
    const int size = readNumber("New size in bytes: ", 0, 2147483647);
    const int bitrate = readNumber("New bitrate in kbps: ", 0, 1000000);
    const int sampleRate = readNumber("New sample rate in Hz: ", 0, 1000000);
    const int channels = readNumber("New number of channels: ", 0, 100);

    service.updateTechnicalDetails(
        collection,
        id,
        static_cast<FileSize>(size),
        bitrate,
        sampleRate,
        channels
    );

    std::cout << "\nTechnical details updated successfully.\n";
}

void checkAudioFile(
    const AudioCollection& collection,
    const AudioFileService& service
) {
    const std::string id = readText("File ID: ");
    const AudioFile* file = service.findAudioFile(
        const_cast<AudioCollection&>(collection), id
    );

    if (file == nullptr) {
        std::cout << "\nAudio file not found.\n";
        return;
    }

    std::cout << "\nFile exists: "
              << (service.fileExists(collection, id) ? "Yes" : "No")
              << "\nExtension matches format: "
              << (service.extensionMatchesFormat(collection, id) ? "Yes" : "No")
              << "\n";
}

void addAudioMetadata(
    AudioCollection& collection,
    const AudioMetadataService& service
) {
    const std::string id = readText("Metadata ID: ");
    const std::string title = readText("Title: ");
    const std::string subtitle = readText("Subtitle (optional): ");
    const std::string copyright = readText("Copyright (optional): ");
    const std::string publisher = readText("Publisher (optional): ");
    const std::string composer = readText("Composer (optional): ");
    const int year = readNumber("Year (0 if unknown): ", 0, 9999);
    const std::string comments = readText("Comments (optional): ");

    AudioMetadata metadata(
        id, title, subtitle, copyright, publisher, composer, year, comments
    );

    service.addMetadata(collection, metadata);
    std::cout << "\nMetadata added successfully.\n";
}

void printAudioMetadata(const AudioMetadata& metadata) {
    std::cout << "\nMetadata ID: " << metadata.getMetadataId()
              << "\nTitle: " << metadata.getTitle()
              << "\nSubtitle: " << metadata.getSubtitle()
              << "\nCopyright: " << metadata.getCopyright()
              << "\nPublisher: " << metadata.getPublisher()
              << "\nComposer: " << metadata.getComposer()
              << "\nYear: ";

    if (metadata.getYear() == 0) {
        std::cout << "Unknown";
    } else {
        std::cout << metadata.getYear();
    }

    std::cout << "\nComments: " << metadata.getComments() << "\n";
}

void listAudioMetadata(
    const AudioCollection& collection,
    const AudioMetadataService& service
) {
    const auto& metadata = service.getAllMetadata(collection);

    if (metadata.empty()) {
        std::cout << "\nNo metadata records found.\n";
        return;
    }

    for (const auto& item : metadata) {
        printAudioMetadata(item);
    }

    std::cout << "\nTotal metadata records: "
              << service.getMetadataCount(collection) << "\n";
}

void updateAudioMetadata(
    AudioCollection& collection,
    const AudioMetadataService& service
) {
    const std::string id = readText("Metadata ID: ");

    std::cout << "1. Update title\n"
              << "2. Update subtitle\n"
              << "3. Update copyright\n"
              << "4. Update publisher\n"
              << "5. Update composer\n"
              << "6. Update year\n"
              << "7. Update comments\n";

    const int choice = readNumber("Choose an option: ", 1, 7);

    switch (choice) {
        case 1:
            service.updateTitle(collection, id, readText("New title: "));
            break;
        case 2:
            service.updateSubtitle(collection, id, readText("New subtitle: "));
            break;
        case 3:
            service.updateCopyright(collection, id, readText("New copyright: "));
            break;
        case 4:
            service.updatePublisher(collection, id, readText("New publisher: "));
            break;
        case 5:
            service.updateComposer(collection, id, readText("New composer: "));
            break;
        case 6:
            service.updateYear(
                collection, id, readNumber("New year (0 if unknown): ", 0, 9999)
            );
            break;
        case 7:
            service.updateComments(collection, id, readText("New comments: "));
            break;

        default:
            std::cout << "Invalid choice.\n";
            break;
}

    std::cout << "\nMetadata updated successfully.\n";
}

void audioFileAndMetadataMenu(
    AudioCollection& collection,
    const AudioFileService& fileService,
    const AudioMetadataService& metadataService
) {
    bool running = true;

    while (running) {
        std::cout << "\n========== AUDIO FILES AND METADATA ==========\n"
                  << "1. Add audio file\n"
                  << "2. List audio files\n"
                  << "3. Update audio file path\n"
                  << "4. Update technical details\n"
                  << "5. Check file existence and extension\n"
                  << "6. Remove audio file\n"
                  << "7. Add metadata\n"
                  << "8. List metadata\n"
                  << "9. Update metadata\n"
                  << "10. Remove metadata\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 10);

        try {
            switch (choice) {
                case 1:
                    addAudioFile(collection, fileService);
                    break;
                case 2:
                    listAudioFiles(collection, fileService);
                    break;
                case 3:
                    updateAudioFilePath(collection, fileService);
                    break;
                case 4:
                    updateAudioFileDetails(collection, fileService);
                    break;
                case 5:
                    checkAudioFile(collection, fileService);
                    break;
                case 6:
                    fileService.removeAudioFile(
                        collection, readText("File ID to remove: ")
                    );
                    std::cout << "\nAudio file removed.\n";
                    break;
                case 7:
                    addAudioMetadata(collection, metadataService);
                    break;
                case 8:
                    listAudioMetadata(collection, metadataService);
                    break;
                case 9:
                    updateAudioMetadata(collection, metadataService);
                    break;
                case 10:
                    metadataService.removeMetadata(
                        collection, readText("Metadata ID to remove: ")
                    );
                    std::cout << "\nMetadata removed.\n";
                    break;
                case 0:
                    running = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nAudio file or metadata operation failed: "
                      << error.what() << "\n";
        }
    }
}

void importExportBackupMenu(
    AudioCollection& collection,
    ImportService& importService,
    ExportService& exportService,
    BackupService& backupService
) {
    const std::filesystem::path backupDirectory = "backups";
    bool active = true;

    while (active) {
        std::cout << "\n========== IMPORT, EXPORT AND BACKUPS ==========\n"
                  << "1. Export collection\n"
                  << "2. Import collection\n"
                  << "3. Create backup\n"
                  << "4. List backups\n"
                  << "5. Restore backup\n"
                  << "0. Return to main menu\n";

        const int choice = readNumber("Choose an option: ", 0, 5);

        try {
            switch (choice) {
                case 1: {
                    const std::string destination =
                        readText("Export destination file (.acdb): ");

                    const ExportReport report =
                        exportService.exportToFile(collection, destination);

                    std::cout << "\nExport completed successfully.\n"
                              << "File: " << report.getDestinationFile()
                              << "\nExported entities: "
                              << report.getExportedEntityCount() << "\n";
                    break;
                }
                case 2: {
                    const std::string source =
                        readText("Import source file (.acdb): ");

                    const ImportReport report =
                        importService.importFromFile(collection, source);

                    std::cout << "\nImport completed successfully.\n"
                              << "Source: " << report.getSourceFile()
                              << "\nImported entities: "
                              << report.getImportedEntityCount() << "\n";
                    break;
                }
                case 3: {
                    const BackupRecord record =
                        backupService.createBackup(collection, backupDirectory);

                    std::cout << "\nBackup created successfully.\n"
                              << "Backup ID: " << record.getBackupId()
                              << "\nCreated: " << record.getCreatedAt()
                              << "\nPath: " << record.getBackupPath() << "\n";
                    break;
                }
                case 4: {
                    const auto backups =
                        backupService.listBackups(backupDirectory);

                    if (backups.empty()) {
                        std::cout << "\nNo backups found.\n";
                        break;
                    }

                    std::cout << "\n========== AVAILABLE BACKUPS ==========\n";

                    for (std::size_t index = 0;
                         index < backups.size(); ++index) {
                        std::cout << index + 1 << ". "
                                  << backups[index].filename().string()
                                  << "\n   " << backups[index] << "\n";
                    }

                    std::cout << "\nTotal backups: " << backups.size() << "\n";
                    break;
                }
                case 5: {
                    const auto backups =
                        backupService.listBackups(backupDirectory);

                    if (backups.empty()) {
                        std::cout << "\nNo backups available to restore.\n";
                        break;
                    }

                    std::cout << "\n========== SELECT BACKUP ==========\n";

                    for (std::size_t index = 0;
                         index < backups.size(); ++index) {
                        std::cout << index + 1 << ". "
                                  << backups[index].filename().string()
                                  << "\n";
                    }

                    const int selected = readNumber(
                        "Choose backup (0 to cancel): ",
                        0, static_cast<int>(backups.size())
                    );

                    if (selected == 0) {
                        std::cout << "Restore cancelled.\n";
                        break;
                    }

                    const BackupRecord record = backupService.restoreBackup(
                        collection, backups[
                            static_cast<std::size_t>(selected - 1)
                        ]
                    );

                    std::cout << "\nBackup restored successfully.\n"
                              << "Backup ID: " << record.getBackupId()
                              << "\n";
                    break;
                }
                case 0:
                    active = false;
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nImport/export/backup operation failed: "
                      << error.what() << "\n";
        }
    }
}

void printMenu() {
    std::cout << "\n========== AUDIO COLLECTION MANAGER ==========\n"
              << "1. Add recording\n"
              << "2. List recordings\n"
              << "3. Search recordings\n"
              << "4. Manage favorite/archive status\n"
              << "5. Collection statistics\n"
              << "6. Validate collection\n"
              << "7. Save collection\n"
              << "8. Load collection\n"
              << "9. Manage artists\n"
              << "10. Manage albums\n"
              << "11. Manage genres\n"
              << "12. Manage tags\n"
              << "13. Manage contributors\n"
              << "14. Manage contributions\n"
              << "15. Manage collection groups\n"
              << "16. Manage playlists\n"
              << "17. Manage listening history\n"
              << "18. Manage ratings and reviews\n"
              << "19. Manage audio files and metadata\n"
              << "20. Detect duplicate recordings\n"
              << "21. Import, export and backups\n"
              << "0. Save and exit\n";
}
}

int main() {
    try {
    AudioCollection collection;
    CollectionService collectionService;
    ArtistService artistService;
    AlbumService albumService;
    GenreService genreService;
    TagService tagService;
    ContributorService contributorService;
    ContributionService contributionService;
    CollectionGroupService collectionGroupService;
    PlaylistService playlistService;
    ListeningHistoryService listeningHistoryService;
    AudioFileService audioFileService;
    AudioMetadataService audioMetadataService;
    SearchService searchService;
    DuplicateDetectionService duplicateDetectionService;
    ImportService importService;
    ExportService exportService;
    BackupService backupService;
    RatingService ratingService;
    ReviewService reviewService;
    TextFileStorage storage;

    std::cout << "============================================\n"
              << "         AUDIO COLLECTION MANAGER\n"
              << "============================================\n";

    try {
        if (std::filesystem::exists(STORAGE_FILE)) {
            loadCollection(collection, storage);
        }
    } catch (const std::exception& error) {
        std::cout << "Could not load saved collection: "
                  << error.what() << "\n";
        std::cout << "Starting with an empty collection.\n";
    }

    bool running = true;

    while (running) {
        printMenu();
        const int choice = readNumber("Choose an option: ", 0, 21);

        try {
            switch (choice) {
                case 1:
                    addRecording(collection, collectionService);
                    break;
                case 2:
                    listRecordings(collection);
                    break;
                case 3:
                    searchRecordings(collection, searchService);
                    break;
                case 4:
                    manageRecording(collection, collectionService);
                    break;
                case 5:
                    showStatistics(collection);
                    break;
                case 6:
                    validateCollection(collection);
                    break;
                case 7:
                    saveCollection(collection, storage);
                    break;
                case 8:
                    loadCollection(collection, storage);
                    break;
                case 9:
                    artistMenu(collection, artistService);
                    break;
                case 10:
                    albumMenu(collection, albumService);
                    break;
                case 11:
                    genreMenu(collection, genreService);
                    break;
                case 12:
                    tagMenu(collection, tagService);
                    break;
                case 13:
                    contributorMenu(collection, contributorService);
                    break;
                case 14:
                    contributionMenu(collection, contributionService);
                    break;
                case 15:
                    collectionGroupMenu(collection, collectionGroupService);
                    break;
                case 16:
                    playlistMenu(collection, playlistService);
                    break;
                case 17:
                    listeningHistoryMenu(collection, listeningHistoryService);
                    break;
                case 18:
                    ratingReviewMenu(collection, ratingService, reviewService);
                    break;
                case 19:
                    audioFileAndMetadataMenu(
                        collection, audioFileService, audioMetadataService
                    );
                    break;
                case 20:
                    detectDuplicates(collection, duplicateDetectionService);
                    break;
                case 21:
                    importExportBackupMenu(
                        collection, importService, exportService, backupService
                    );
                    break;
                case 0:
                    saveCollection(collection, storage);
                    running = false;
                    std::cout << "Thank you for using Audio Collection Manager.\n";
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
}
        } catch (const std::exception& error) {
            std::cout << "\nOperation failed: " << error.what() << "\n";
        }
    }

    return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal application error: " << error.what() << "\\n";
        return 1;
    }
}
