#include "AudioMetadataService.h"
#include "AudioFileService.h"
#include "ReviewService.h"
#include "RatingService.h"
#include "CollectionService.h"
#include "DuplicateDetectionService.h"
#include "DuplicateMatch.h"
#include "ExportService.h"
#include "ImportService.h"
#include "BackupService.h"
#include "BackupRecord.h"
#include "SearchService.h"
#include "LibrarySettings.h"
#include "ListeningHistory.h"
#include <catch2/catch_test_macros.hpp>

#include "DateTimeUtility.h"
#include "Exceptions.h"
#include "IDGenerator.h"
#include "Types.h"
#include "ValidationIssue.h"
#include "ValidationResult.h"
#include "ValidationService.h"
#include "SearchCriteria.h"
#include "SearchResult.h"
#include "AudioCollection.h"
#include "StatisticsService.h"
#include "TextFileSerializer.h"
#include "TextFileParser.h"
#include "TextFileStorage.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <type_traits>

TEST_CASE("Shared types use the expected definitions") {
    STATIC_REQUIRE(std::is_same_v<EntityId, std::string>);
    STATIC_REQUIRE(std::is_same_v<Date, std::string>);
    STATIC_REQUIRE(std::is_same_v<Duration, int>);
    STATIC_REQUIRE(std::is_same_v<RatingScore, int>);
}

TEST_CASE("Audio formats include supported formats") {
    REQUIRE(static_cast<int>(AudioFormat::MP3) == 0);
    REQUIRE(static_cast<int>(AudioFormat::FLAC) == 2);
    REQUIRE(static_cast<int>(AudioFormat::Unknown) == 7);
}

TEST_CASE("Base exception preserves its message") {
    const AudioCollectionException error("General collection error");

    REQUIRE(std::string(error.what()) == "General collection error");
}

TEST_CASE("Specialized exceptions inherit from base exception") {
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              RecordingNotFoundException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              ArtistNotFoundException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              AlbumNotFoundException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              PlaylistNotFoundException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              DuplicateRecordingException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              InvalidMetadataException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              InvalidRatingException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException,
                              InvalidListeningSessionException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException, StorageException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException, ImportException>);
    REQUIRE(std::is_base_of_v<AudioCollectionException, ExportException>);
}

TEST_CASE("Recording not found exception can be thrown and caught") {
    REQUIRE_THROWS_AS(
        throw RecordingNotFoundException("Recording REC001 not found"),
        RecordingNotFoundException
    );
}

TEST_CASE("Specialized exception can be caught as base exception") {
    REQUIRE_THROWS_AS(
        throw InvalidRatingException("Rating must be between 1 and 5"),
        AudioCollectionException
    );
}

TEST_CASE("ID generator creates sequential unique IDs") {
    IDGenerator generator("REC");

    REQUIRE(generator.generate() == "REC001");
    REQUIRE(generator.generate() == "REC002");
    REQUIRE(generator.generate() == "REC003");
    REQUIRE(generator.getNextNumber() == 4);
}

TEST_CASE("ID generator supports different starting numbers") {
    IDGenerator generator("ART", 25);

    REQUIRE(generator.generate() == "ART025");
    REQUIRE(generator.generate() == "ART026");
}

TEST_CASE("ID generator can resume from a specified number") {
    IDGenerator generator("ALB");

    generator.setNextNumber(12);

    REQUIRE(generator.generate() == "ALB012");
}

TEST_CASE("ID generator rejects invalid configuration") {
    REQUIRE_THROWS_AS(IDGenerator("", 1), std::invalid_argument);
    REQUIRE_THROWS_AS(IDGenerator("REC", 0), std::invalid_argument);
    REQUIRE_THROWS_AS(IDGenerator("REC-", 1), std::invalid_argument);
}

TEST_CASE("ID generator rejects zero as its next number") {
    IDGenerator generator("REC");

    REQUIRE_THROWS_AS(generator.setNextNumber(0), std::invalid_argument);
}

TEST_CASE("Date utility validates ordinary dates") {
    REQUIRE(DateTimeUtility::validateDate("2026-11-28"));
    REQUIRE(DateTimeUtility::validateDate("2000-01-01"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("2026-02-30"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("2026-13-01"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("28-11-2026"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("2026/11/28"));
}

TEST_CASE("Date utility correctly handles leap years") {
    REQUIRE(DateTimeUtility::validateDate("2024-02-29"));
    REQUIRE(DateTimeUtility::validateDate("2000-02-29"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("2025-02-29"));
    REQUIRE_FALSE(DateTimeUtility::validateDate("1900-02-29"));
}

TEST_CASE("Date-time utility validates timestamps") {
    REQUIRE(DateTimeUtility::validateDateTime("2026-11-28T09:30:00"));
    REQUIRE(DateTimeUtility::validateDateTime("2024-02-29T23:59:59"));

    REQUIRE_FALSE(
        DateTimeUtility::validateDateTime("2026-11-28 09:30:00")
    );
    REQUIRE_FALSE(
        DateTimeUtility::validateDateTime("2026-11-28T25:00:00")
    );
    REQUIRE_FALSE(
        DateTimeUtility::validateDateTime("2026-11-28T09:60:00")
    );
}

TEST_CASE("Date-time utility extracts the year") {
    REQUIRE(DateTimeUtility::extractYear("2026-11-28") == 2026);
    REQUIRE(DateTimeUtility::extractYear("1999-01-01") == 1999);

    REQUIRE_THROWS_AS(
        DateTimeUtility::extractYear("invalid"),
        std::invalid_argument
    );
}

TEST_CASE("Date-time utility calculates duration in seconds") {
    REQUIRE(
        DateTimeUtility::calculateDurationSeconds(
            "2026-11-28T10:00:00",
            "2026-11-28T10:05:00"
        ) == 300
    );

    REQUIRE(
        DateTimeUtility::calculateDurationSeconds(
            "2026-11-28T23:59:00",
            "2026-11-29T00:01:00"
        ) == 120
    );

    REQUIRE(
        DateTimeUtility::calculateDurationSeconds(
            "2026-11-28T10:00:00",
            "2026-11-29T10:00:00"
        ) == 86400
    );
}

TEST_CASE("Date-time utility rejects invalid duration calculations") {
    REQUIRE_THROWS_AS(
        DateTimeUtility::calculateDurationSeconds(
            "invalid",
            "2026-11-28T10:00:00"
        ),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        DateTimeUtility::calculateDurationSeconds(
            "2026-11-28T11:00:00",
            "2026-11-28T10:00:00"
        ),
        std::invalid_argument
    );
}

TEST_CASE("Date-time utility returns valid current date and time") {
    REQUIRE(DateTimeUtility::validateDate(DateTimeUtility::currentDate()));
    REQUIRE(
        DateTimeUtility::validateDateTime(
            DateTimeUtility::currentDateTime()
        )
    );
}

#include "AudioFile.h"
#include "AudioMetadata.h"

TEST_CASE("Audio file stores its basic information") {
    AudioFile file("FILE001", "music/song.mp3", AudioFormat::MP3,
                   5000000, 320, 44100, 2);

    REQUIRE(file.getFileId() == "FILE001");
    REQUIRE(file.getFilePath() == "music/song.mp3");
    REQUIRE(file.getFileName() == "song.mp3");
    REQUIRE(file.getFormat() == AudioFormat::MP3);
    REQUIRE(file.getFileSize() == 5000000);
    REQUIRE(file.getBitrate() == 320);
    REQUIRE(file.getSampleRate() == 44100);
    REQUIRE(file.getChannels() == 2);
}

TEST_CASE("Audio file detects supported formats") {
    AudioFile mp3("FILE001", "music/song.mp3", AudioFormat::MP3);
    AudioFile flac("FILE002", "music/song.flac", AudioFormat::FLAC);

    REQUIRE(mp3.hasSupportedFormat());
    REQUIRE(flac.hasSupportedFormat());
    REQUIRE(mp3.extensionMatchesFormat());
    REQUIRE(flac.extensionMatchesFormat());
}

TEST_CASE("Audio file extension comparison is case insensitive") {
    AudioFile file("FILE001", "music/song.MP3", AudioFormat::MP3);

    REQUIRE(file.extensionMatchesFormat());
}

TEST_CASE("Audio file detects mismatched extensions") {
    AudioFile file("FILE001", "music/song.wav", AudioFormat::MP3);

    REQUIRE(file.hasSupportedFormat());
    REQUIRE_FALSE(file.extensionMatchesFormat());
}

TEST_CASE("Audio file rejects invalid construction") {
    REQUIRE_THROWS_AS(
        AudioFile("", "music/song.mp3", AudioFormat::MP3),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioFile("FILE001", "music/song.mp3", AudioFormat::Unknown),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioFile("FILE001", "", AudioFormat::MP3),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioFile("FILE001", "music/song.mp3", AudioFormat::MP3,
                  0, -1, 44100, 2),
        std::invalid_argument
    );
}

TEST_CASE("Audio file path update changes its filename") {
    AudioFile file("FILE001", "music/old.mp3", AudioFormat::MP3);

    file.updateFilePath("archive/new.mp3");

    REQUIRE(file.getFilePath() == "archive/new.mp3");
    REQUIRE(file.getFileName() == "new.mp3");
}

TEST_CASE("Audio file rejects empty path updates") {
    AudioFile file("FILE001", "music/song.mp3", AudioFormat::MP3);

    REQUIRE_THROWS_AS(
        file.updateFilePath(""),
        std::invalid_argument
    );
}

TEST_CASE("Audio file technical details can be updated") {
    AudioFile file("FILE001", "music/song.mp3", AudioFormat::MP3);

    file.updateTechnicalDetails(8000000, 320, 48000, 2);

    REQUIRE(file.getFileSize() == 8000000);
    REQUIRE(file.getBitrate() == 320);
    REQUIRE(file.getSampleRate() == 48000);
    REQUIRE(file.getChannels() == 2);
}

TEST_CASE("Audio file rejects negative technical details") {
    AudioFile file("FILE001", "music/song.mp3", AudioFormat::MP3);

    REQUIRE_THROWS_AS(
        file.updateTechnicalDetails(1000, -1, 44100, 2),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        file.updateTechnicalDetails(1000, 320, -1, 2),
        std::invalid_argument
    );
}

TEST_CASE("Audio file checks filesystem existence dynamically") {
    AudioFile file("FILE001", "a-file-that-does-not-exist.mp3",
                   AudioFormat::MP3);

    REQUIRE_FALSE(file.fileExists());
}

TEST_CASE("Audio metadata stores descriptive information") {
    AudioMetadata metadata(
        "META001", "Example Song", "Live Version",
        "Copyright 2026", "Example Records",
        "Example Composer", 2025, "Recorded live"
    );

    REQUIRE(metadata.getMetadataId() == "META001");
    REQUIRE(metadata.getTitle() == "Example Song");
    REQUIRE(metadata.getSubtitle() == "Live Version");
    REQUIRE(metadata.getCopyright() == "Copyright 2026");
    REQUIRE(metadata.getPublisher() == "Example Records");
    REQUIRE(metadata.getComposer() == "Example Composer");
    REQUIRE(metadata.getYear() == 2025);
    REQUIRE(metadata.getComments() == "Recorded live");
}

TEST_CASE("Audio metadata allows optional information to be empty") {
    AudioMetadata metadata("META001", "Example Song");

    REQUIRE_FALSE(metadata.hasPublisher());
    REQUIRE_FALSE(metadata.hasComposer());
    REQUIRE_FALSE(metadata.hasCopyright());
    REQUIRE_FALSE(metadata.hasReleaseYear());
    REQUIRE(metadata.isValid());
}

TEST_CASE("Audio metadata identifies available information") {
    AudioMetadata metadata(
        "META001", "Example Song", "", "Copyright",
        "Publisher", "Composer", 2025
    );

    REQUIRE(metadata.hasPublisher());
    REQUIRE(metadata.hasComposer());
    REQUIRE(metadata.hasCopyright());
    REQUIRE(metadata.hasReleaseYear());
}

TEST_CASE("Audio metadata can update descriptive information") {
    AudioMetadata metadata("META001", "Old Title");

    metadata.updateTitle("New Title");
    metadata.updateSubtitle("Remastered");
    metadata.updateCopyright("New Copyright");
    metadata.updatePublisher("New Publisher");
    metadata.updateComposer("New Composer");
    metadata.updateYear(2024);
    metadata.updateComments("Updated comments");

    REQUIRE(metadata.getTitle() == "New Title");
    REQUIRE(metadata.getSubtitle() == "Remastered");
    REQUIRE(metadata.getCopyright() == "New Copyright");
    REQUIRE(metadata.getPublisher() == "New Publisher");
    REQUIRE(metadata.getComposer() == "New Composer");
    REQUIRE(metadata.getYear() == 2024);
    REQUIRE(metadata.getComments() == "Updated comments");
}

TEST_CASE("Audio metadata rejects invalid construction") {
    REQUIRE_THROWS_AS(
        AudioMetadata("", "Example Song"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioMetadata("META001", ""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioMetadata("META001", "Example Song", "", "", "", "", 500),
        std::invalid_argument
    );
}

TEST_CASE("Audio metadata rejects invalid title and year updates") {
    AudioMetadata metadata("META001", "Example Song");

    REQUIRE_THROWS_AS(
        metadata.updateTitle(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        metadata.updateYear(10000),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        metadata.updateYear(-1),
        std::invalid_argument
    );
}

#include "Artist.h"
#include "ArtistService.h"
#include "Contributor.h"
#include "Contribution.h"

TEST_CASE("Artist stores its information") {
    Artist artist(
        "ART001", "Example Artist", "A music performer",
        "United Kingdom", "1990-05-12", "https://example.com"
    );

    REQUIRE(artist.getArtistId() == "ART001");
    REQUIRE(artist.getName() == "Example Artist");
    REQUIRE(artist.getBiography() == "A music performer");
    REQUIRE(artist.getCountry() == "United Kingdom");
    REQUIRE(artist.getBirthDate() == "1990-05-12");
    REQUIRE(artist.getWebsite() == "https://example.com");
    REQUIRE(artist.isActive());
}

TEST_CASE("Artist allows optional information to be empty") {
    Artist artist("ART001", "Example Artist");

    REQUIRE_FALSE(artist.hasWebsite());
    REQUIRE_FALSE(artist.hasBirthDate());
    REQUIRE(artist.isValid());
}

TEST_CASE("Artist can update its information") {
    Artist artist("ART001", "Old Name");

    artist.updateName("New Name");
    artist.updateBiography("Updated biography");
    artist.updateCountry("Canada");
    artist.updateBirthDate("1985-03-20");
    artist.updateWebsite("https://artist.example");

    REQUIRE(artist.getName() == "New Name");
    REQUIRE(artist.getBiography() == "Updated biography");
    REQUIRE(artist.getCountry() == "Canada");
    REQUIRE(artist.getBirthDate() == "1985-03-20");
    REQUIRE(artist.getWebsite() == "https://artist.example");
    REQUIRE(artist.hasWebsite());
    REQUIRE(artist.hasBirthDate());
}

TEST_CASE("Artist can be activated and deactivated") {
    Artist artist("ART001", "Example Artist");

    artist.deactivate();
    REQUIRE_FALSE(artist.isActive());

    artist.activate();
    REQUIRE(artist.isActive());
}

TEST_CASE("Artist rejects invalid information") {
    REQUIRE_THROWS_AS(
        Artist("", "Example Artist"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Artist("ART001", ""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Artist("ART001", "Example Artist", "", "", "1990-02-30"),
        std::invalid_argument
    );
}

TEST_CASE("Artist rejects invalid name and birth date updates") {
    Artist artist("ART001", "Example Artist");

    REQUIRE_THROWS_AS(
        artist.updateName(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        artist.updateBirthDate("not-a-date"),
        std::invalid_argument
    );
}

TEST_CASE("Contributor stores its information") {
    Contributor contributor(
        "CONT001", "Example Contributor",
        "Music producer", "contact@example.com", "United Kingdom"
    );

    REQUIRE(contributor.getContributorId() == "CONT001");
    REQUIRE(contributor.getName() == "Example Contributor");
    REQUIRE(contributor.getBiography() == "Music producer");
    REQUIRE(contributor.getContactInformation() == "contact@example.com");
    REQUIRE(contributor.getCountry() == "United Kingdom");
}

TEST_CASE("Contributor supports optional information") {
    Contributor contributor("CONT001", "Example Contributor");

    REQUIRE_FALSE(contributor.hasBiography());
    REQUIRE_FALSE(contributor.hasContactInformation());
    REQUIRE(contributor.isValid());
}

TEST_CASE("Contributor can update its information") {
    Contributor contributor("CONT001", "Old Name");

    contributor.updateName("New Name");
    contributor.updateBiography("New biography");
    contributor.updateContactInformation("new@example.com");
    contributor.updateCountry("Ireland");

    REQUIRE(contributor.getName() == "New Name");
    REQUIRE(contributor.getBiography() == "New biography");
    REQUIRE(contributor.getContactInformation() == "new@example.com");
    REQUIRE(contributor.getCountry() == "Ireland");
    REQUIRE(contributor.hasBiography());
    REQUIRE(contributor.hasContactInformation());
}

TEST_CASE("Contributor rejects invalid information") {
    REQUIRE_THROWS_AS(
        Contributor("", "Example Contributor"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Contributor("CONT001", ""),
        std::invalid_argument
    );
}

TEST_CASE("Contributor rejects an empty updated name") {
    Contributor contributor("CONT001", "Example Contributor");

    REQUIRE_THROWS_AS(
        contributor.updateName(""),
        std::invalid_argument
    );
}

TEST_CASE("Contribution stores its relationships and role") {
    Contribution contribution(
        "CONTR001", "REC001", "CONT001",
        ContributionRole::Composer, "Wrote the melody"
    );

    REQUIRE(contribution.getContributionId() == "CONTR001");
    REQUIRE(contribution.getRecordingId() == "REC001");
    REQUIRE(contribution.getContributorId() == "CONT001");
    REQUIRE(contribution.getRole() == ContributionRole::Composer);
    REQUIRE(contribution.getDescription() == "Wrote the melody");
}

TEST_CASE("Contribution can identify related objects") {
    Contribution contribution(
        "CONTR001", "REC001", "CONT001",
        ContributionRole::Producer
    );

    REQUIRE(contribution.matchesRecording("REC001"));
    REQUIRE_FALSE(contribution.matchesRecording("REC002"));
    REQUIRE(contribution.matchesContributor("CONT001"));
    REQUIRE_FALSE(contribution.matchesContributor("CONT002"));
}

TEST_CASE("Contribution can update its role and description") {
    Contribution contribution(
        "CONTR001", "REC001", "CONT001",
        ContributionRole::Composer
    );

    contribution.updateRole(ContributionRole::Producer);
    contribution.updateDescription("Produced the recording");

    REQUIRE(contribution.getRole() == ContributionRole::Producer);
    REQUIRE(contribution.getDescription() == "Produced the recording");
    REQUIRE(contribution.hasDescription());
}

TEST_CASE("Contribution rejects invalid relationships") {
    REQUIRE_THROWS_AS(
        Contribution("", "REC001", "CONT001", ContributionRole::Singer),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Contribution("CONTR001", "", "CONT001", ContributionRole::Singer),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Contribution("CONTR001", "REC001", "", ContributionRole::Singer),
        std::invalid_argument
    );
}

TEST_CASE("Contribution rejects an invalid role") {
    REQUIRE_THROWS_AS(
        Contribution(
            "CONTR001", "REC001", "CONT001",
            static_cast<ContributionRole>(999)
        ),
        std::invalid_argument
    );

    Contribution contribution(
        "CONTR001", "REC001", "CONT001",
        ContributionRole::Singer
    );

    REQUIRE_THROWS_AS(
        contribution.updateRole(static_cast<ContributionRole>(999)),
        std::invalid_argument
    );
}

#include "AudioRecording.h"

TEST_CASE("Audio recording stores its basic information") {
    AudioRecording recording(
        "REC001", "Example Song", 215, "2025-06-15",
        "An example recording", "English", 3,
        "FILE001", "META001", "ALB001"
    );

    REQUIRE(recording.getRecordingId() == "REC001");
    REQUIRE(recording.getTitle() == "Example Song");
    REQUIRE(recording.getDuration() == 215);
    REQUIRE(recording.getReleaseDate() == "2025-06-15");
    REQUIRE(recording.getDescription() == "An example recording");
    REQUIRE(recording.getLanguage() == "English");
    REQUIRE(recording.getTrackNumber() == 3);
    REQUIRE(recording.getFileId() == "FILE001");
    REQUIRE(recording.getMetadataId() == "META001");
    REQUIRE(recording.getAlbumId() == "ALB001");
}

TEST_CASE("Audio recording supports optional relationships") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_FALSE(recording.hasFile());
    REQUIRE_FALSE(recording.hasMetadata());
    REQUIRE_FALSE(recording.hasAlbum());
    REQUIRE(recording.getArtistIds().empty());
    REQUIRE(recording.getGenreIds().empty());
    REQUIRE(recording.getTagIds().empty());
    REQUIRE(recording.isValid());
}

TEST_CASE("Audio recording starts with default statuses") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_FALSE(recording.isFavorite());
    REQUIRE_FALSE(recording.isArchived());
}

TEST_CASE("Audio recording can update descriptive information") {
    AudioRecording recording("REC001", "Old Title", 200);

    recording.updateTitle("New Title");
    recording.updateDescription("New description");
    recording.updateDuration(300);
    recording.updateReleaseDate("2024-08-20");
    recording.updateLanguage("French");
    recording.updateTrackNumber(5);

    REQUIRE(recording.getTitle() == "New Title");
    REQUIRE(recording.getDescription() == "New description");
    REQUIRE(recording.getDuration() == 300);
    REQUIRE(recording.getReleaseDate() == "2024-08-20");
    REQUIRE(recording.getLanguage() == "French");
    REQUIRE(recording.getTrackNumber() == 5);
}

TEST_CASE("Audio recording rejects invalid construction") {
    REQUIRE_THROWS_AS(
        AudioRecording("", "Example Song", 215),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioRecording("REC001", "", 215),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioRecording("REC001", "Example Song", 0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioRecording("REC001", "Example Song", -10),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioRecording("REC001", "Example Song", 215, "2025-02-30"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AudioRecording("REC001", "Example Song", 215, "", "", "", -1),
        std::invalid_argument
    );
}

TEST_CASE("Audio recording rejects invalid updates") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_THROWS_AS(
        recording.updateTitle(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        recording.updateDuration(0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        recording.updateDuration(-5),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        recording.updateReleaseDate("invalid"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        recording.updateTrackNumber(-1),
        std::invalid_argument
    );
}

TEST_CASE("Audio recording can update file and metadata references") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.setFileId("FILE001");
    recording.setMetadataId("META001");

    REQUIRE(recording.hasFile());
    REQUIRE(recording.hasMetadata());
    REQUIRE(recording.getFileId() == "FILE001");
    REQUIRE(recording.getMetadataId() == "META001");
}

TEST_CASE("Audio recording rejects empty file and metadata references") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_THROWS_AS(
        recording.setFileId(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        recording.setMetadataId(""),
        std::invalid_argument
    );
}

TEST_CASE("Audio recording can assign and remove an album") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.setAlbumId("ALB001");

    REQUIRE(recording.hasAlbum());
    REQUIRE(recording.getAlbumId() == "ALB001");

    recording.removeAlbum();

    REQUIRE_FALSE(recording.hasAlbum());
    REQUIRE(recording.getAlbumId().empty());
}

TEST_CASE("Audio recording rejects an empty album reference") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_THROWS_AS(
        recording.setAlbumId(""),
        std::invalid_argument
    );
}

TEST_CASE("Audio recording manages artist relationships") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.addArtist("ART001");
    recording.addArtist("ART002");
    recording.addArtist("ART001");

    REQUIRE(recording.getArtistIds().size() == 2);
    REQUIRE(recording.hasArtist("ART001"));
    REQUIRE(recording.hasArtist("ART002"));
    REQUIRE_FALSE(recording.hasArtist("ART003"));

    recording.removeArtist("ART001");

    REQUIRE_FALSE(recording.hasArtist("ART001"));
    REQUIRE(recording.getArtistIds().size() == 1);
}

TEST_CASE("Audio recording manages genre relationships") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.addGenre("GEN001");
    recording.addGenre("GEN002");
    recording.addGenre("GEN001");

    REQUIRE(recording.getGenreIds().size() == 2);
    REQUIRE(recording.hasGenre("GEN001"));
    REQUIRE(recording.hasGenre("GEN002"));

    recording.removeGenre("GEN001");

    REQUIRE_FALSE(recording.hasGenre("GEN001"));
    REQUIRE(recording.getGenreIds().size() == 1);
}

TEST_CASE("Audio recording manages tag relationships") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.addTag("TAG001");
    recording.addTag("TAG002");
    recording.addTag("TAG001");

    REQUIRE(recording.getTagIds().size() == 2);
    REQUIRE(recording.hasTag("TAG001"));
    REQUIRE(recording.hasTag("TAG002"));

    recording.removeTag("TAG002");

    REQUIRE_FALSE(recording.hasTag("TAG002"));
    REQUIRE(recording.getTagIds().size() == 1);
}

TEST_CASE("Audio recording rejects empty relationship IDs") {
    AudioRecording recording("REC001", "Example Song", 215);

    REQUIRE_THROWS_AS(recording.addArtist(""), std::invalid_argument);
    REQUIRE_THROWS_AS(recording.addGenre(""), std::invalid_argument);
    REQUIRE_THROWS_AS(recording.addTag(""), std::invalid_argument);
}

TEST_CASE("Audio recording can manage favorite status") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.markFavorite();
    REQUIRE(recording.isFavorite());

    recording.removeFavorite();
    REQUIRE_FALSE(recording.isFavorite());
}

TEST_CASE("Audio recording can be archived and restored") {
    AudioRecording recording("REC001", "Example Song", 215);

    recording.archive();
    REQUIRE(recording.isArchived());

    recording.restore();
    REQUIRE_FALSE(recording.isArchived());
}

#include "AlbumTrack.h"
#include "Album.h"
#include "AlbumService.h"

TEST_CASE("Album track stores its information") {
    AlbumTrack track("ATR001", "REC001", 2, 1);

    REQUIRE(track.getTrackId() == "ATR001");
    REQUIRE(track.getRecordingId() == "REC001");
    REQUIRE(track.getTrackNumber() == 2);
    REQUIRE(track.getDiscNumber() == 1);
    REQUIRE(track.isValid());
}

TEST_CASE("Album track rejects invalid information") {
    REQUIRE_THROWS_AS(
        AlbumTrack("", "REC001", 1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AlbumTrack("ATR001", "", 1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AlbumTrack("ATR001", "REC001", 0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        AlbumTrack("ATR001", "REC001", 1, 0),
        std::invalid_argument
    );
}

TEST_CASE("Album track can update its position") {
    AlbumTrack track("ATR001", "REC001", 1, 1);

    track.updateTrackNumber(4);
    track.updateDiscNumber(2);

    REQUIRE(track.getTrackNumber() == 4);
    REQUIRE(track.getDiscNumber() == 2);
}

TEST_CASE("Album track rejects invalid position updates") {
    AlbumTrack track("ATR001", "REC001", 1);

    REQUIRE_THROWS_AS(
        track.updateTrackNumber(0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        track.updateDiscNumber(-1),
        std::invalid_argument
    );
}

TEST_CASE("Album track identifies its recording and position") {
    AlbumTrack track("ATR001", "REC001", 3, 2);

    REQUIRE(track.matchesRecording("REC001"));
    REQUIRE_FALSE(track.matchesRecording("REC002"));
    REQUIRE(track.occupiesPosition(2, 3));
    REQUIRE_FALSE(track.occupiesPosition(1, 3));
}

TEST_CASE("Album stores its basic information") {
    Album album(
        "ALB001",
        "Example Album",
        "2025-04-10",
        "An example album",
        "Example Records"
    );

    REQUIRE(album.getAlbumId() == "ALB001");
    REQUIRE(album.getTitle() == "Example Album");
    REQUIRE(album.getReleaseDate() == "2025-04-10");
    REQUIRE(album.getDescription() == "An example album");
    REQUIRE(album.getRecordLabel() == "Example Records");
    REQUIRE(album.isValid());
}

TEST_CASE("Album supports optional information") {
    Album album("ALB001", "Example Album");

    REQUIRE(album.getReleaseDate().empty());
    REQUIRE(album.getDescription().empty());
    REQUIRE(album.getRecordLabel().empty());
    REQUIRE(album.getArtistIds().empty());
    REQUIRE(album.getTracks().empty());
    REQUIRE_FALSE(album.hasTracks());
    REQUIRE(album.getTrackCount() == 0);
}

TEST_CASE("Album rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Album("", "Example Album"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Album("ALB001", ""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Album("ALB001", "Example Album", "2025-02-30"),
        std::invalid_argument
    );
}

TEST_CASE("Album can update its information") {
    Album album("ALB001", "Old Album");

    album.updateTitle("New Album");
    album.updateReleaseDate("2024-09-15");
    album.updateDescription("Updated description");
    album.updateRecordLabel("New Records");

    REQUIRE(album.getTitle() == "New Album");
    REQUIRE(album.getReleaseDate() == "2024-09-15");
    REQUIRE(album.getDescription() == "Updated description");
    REQUIRE(album.getRecordLabel() == "New Records");
}

TEST_CASE("Album rejects invalid title and release date updates") {
    Album album("ALB001", "Example Album");

    REQUIRE_THROWS_AS(
        album.updateTitle(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        album.updateReleaseDate("not-a-date"),
        std::invalid_argument
    );
}

TEST_CASE("Album manages artist relationships") {
    Album album("ALB001", "Example Album");

    album.addArtist("ART001");
    album.addArtist("ART002");
    album.addArtist("ART001");

    REQUIRE(album.getArtistIds().size() == 2);
    REQUIRE(album.hasArtist("ART001"));
    REQUIRE(album.hasArtist("ART002"));
    REQUIRE_FALSE(album.hasArtist("ART003"));

    album.removeArtist("ART001");

    REQUIRE_FALSE(album.hasArtist("ART001"));
    REQUIRE(album.getArtistIds().size() == 1);
}

TEST_CASE("Album rejects empty artist IDs") {
    Album album("ALB001", "Example Album");

    REQUIRE_THROWS_AS(
        album.addArtist(""),
        std::invalid_argument
    );
}

TEST_CASE("Album can add and find tracks") {
    Album album("ALB001", "Example Album");
    AlbumTrack firstTrack("ATR001", "REC001", 1);
    AlbumTrack secondTrack("ATR002", "REC002", 2);

    album.addTrack(firstTrack);
    album.addTrack(secondTrack);

    REQUIRE(album.hasTracks());
    REQUIRE(album.getTrackCount() == 2);
    REQUIRE(album.findTrack("ATR001") != nullptr);
    REQUIRE(album.findTrack("ATR002") != nullptr);
    REQUIRE(album.findTrack("ATR003") == nullptr);
    REQUIRE(album.containsRecording("REC001"));
    REQUIRE(album.containsRecording("REC002"));
    REQUIRE_FALSE(album.containsRecording("REC003"));
}

TEST_CASE("Album rejects duplicate track IDs") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1));

    REQUIRE_THROWS_AS(
        album.addTrack(AlbumTrack("ATR001", "REC002", 2)),
        std::invalid_argument
    );
}

TEST_CASE("Album rejects duplicate recordings") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1));

    REQUIRE_THROWS_AS(
        album.addTrack(AlbumTrack("ATR002", "REC001", 2)),
        std::invalid_argument
    );
}

TEST_CASE("Album rejects occupied track positions on the same disc") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1, 1));

    REQUIRE_THROWS_AS(
        album.addTrack(AlbumTrack("ATR002", "REC002", 1, 1)),
        std::invalid_argument
    );

    REQUIRE_NOTHROW(
        album.addTrack(AlbumTrack("ATR003", "REC003", 1, 2))
    );
}

TEST_CASE("Album can remove a track") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1));
    album.removeTrack("ATR001");

    REQUIRE(album.getTrackCount() == 0);
    REQUIRE_FALSE(album.hasTracks());
    REQUIRE(album.findTrack("ATR001") == nullptr);
}

TEST_CASE("Album rejects removal of a missing track") {
    Album album("ALB001", "Example Album");

    REQUIRE_THROWS_AS(
        album.removeTrack("ATR999"),
        std::invalid_argument
    );
}

TEST_CASE("Album can update a track position") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1, 1));
    album.addTrack(AlbumTrack("ATR002", "REC002", 2, 1));

    album.updateTrackPosition("ATR001", 2, 3);

    const AlbumTrack* track = album.findTrack("ATR001");

    REQUIRE(track != nullptr);
    REQUIRE(track->getDiscNumber() == 2);
    REQUIRE(track->getTrackNumber() == 3);
}

TEST_CASE("Album rejects conflicting track position updates") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1, 1));
    album.addTrack(AlbumTrack("ATR002", "REC002", 2, 1));

    REQUIRE_THROWS_AS(
        album.updateTrackPosition("ATR001", 1, 2),
        std::invalid_argument
    );

    REQUIRE(album.findTrack("ATR001")->getTrackNumber() == 1);
}

TEST_CASE("Album rejects missing tracks and invalid positions") {
    Album album("ALB001", "Example Album");

    album.addTrack(AlbumTrack("ATR001", "REC001", 1));

    REQUIRE_THROWS_AS(
        album.updateTrackPosition("ATR999", 1, 2),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        album.updateTrackPosition("ATR001", 0, 2),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        album.updateTrackPosition("ATR001", 1, 0),
        std::invalid_argument
    );
}

#include "Genre.h"
#include "Tag.h"

TEST_CASE("Genre stores its information") {
    Genre genre(
        "GEN001",
        "Alternative Rock",
        "A subgenre of rock music",
        "GEN000"
    );

    REQUIRE(genre.getGenreId() == "GEN001");
    REQUIRE(genre.getName() == "Alternative Rock");
    REQUIRE(genre.getDescription() == "A subgenre of rock music");
    REQUIRE(genre.getParentGenreId() == "GEN000");
    REQUIRE(genre.isActive());
    REQUIRE(genre.isValid());
}

TEST_CASE("Genre supports optional information") {
    Genre genre("GEN001", "Jazz");

    REQUIRE(genre.getDescription().empty());
    REQUIRE_FALSE(genre.hasParentGenre());
    REQUIRE(genre.isActive());
    REQUIRE(genre.isValid());
}

TEST_CASE("Genre rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Genre("", "Jazz"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Genre("GEN001", ""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Genre("GEN001", "Jazz", "", "GEN001"),
        std::invalid_argument
    );
}

TEST_CASE("Genre can update its descriptive information") {
    Genre genre("GEN001", "Jazz");

    genre.updateName("Modern Jazz");
    genre.updateDescription("A modern style of jazz");

    REQUIRE(genre.getName() == "Modern Jazz");
    REQUIRE(genre.getDescription() == "A modern style of jazz");
}

TEST_CASE("Genre rejects an empty updated name") {
    Genre genre("GEN001", "Jazz");

    REQUIRE_THROWS_AS(
        genre.updateName(""),
        std::invalid_argument
    );
}

TEST_CASE("Genre can manage its parent relationship") {
    Genre genre("GEN002", "Alternative Rock");

    genre.setParentGenre("GEN001");

    REQUIRE(genre.hasParentGenre());
    REQUIRE(genre.getParentGenreId() == "GEN001");
    REQUIRE(genre.isChildOf("GEN001"));
    REQUIRE_FALSE(genre.isChildOf("GEN003"));

    genre.removeParentGenre();

    REQUIRE_FALSE(genre.hasParentGenre());
    REQUIRE(genre.getParentGenreId().empty());
}

TEST_CASE("Genre rejects invalid parent relationships") {
    Genre genre("GEN001", "Jazz");

    REQUIRE_THROWS_AS(
        genre.setParentGenre(""),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        genre.setParentGenre("GEN001"),
        std::invalid_argument
    );
}

TEST_CASE("Genre can be activated and deactivated") {
    Genre genre("GEN001", "Jazz");

    genre.deactivate();
    REQUIRE_FALSE(genre.isActive());

    genre.activate();
    REQUIRE(genre.isActive());
}

TEST_CASE("Tag stores its information") {
    Tag tag(
        "TAG001",
        "Relaxing",
        "Music suitable for relaxation",
        "Mood"
    );

    REQUIRE(tag.getTagId() == "TAG001");
    REQUIRE(tag.getName() == "Relaxing");
    REQUIRE(tag.getDescription() == "Music suitable for relaxation");
    REQUIRE(tag.getCategory() == "Mood");
    REQUIRE(tag.isActive());
    REQUIRE(tag.isValid());
}

TEST_CASE("Tag supports optional information") {
    Tag tag("TAG001", "Instrumental");

    REQUIRE(tag.getDescription().empty());
    REQUIRE(tag.getCategory().empty());
    REQUIRE_FALSE(tag.hasDescription());
    REQUIRE_FALSE(tag.hasCategory());
    REQUIRE(tag.isValid());
}

TEST_CASE("Tag rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Tag("", "Relaxing"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Tag("TAG001", ""),
        std::invalid_argument
    );
}

TEST_CASE("Tag can update its information") {
    Tag tag("TAG001", "Relaxing");

    tag.updateName("Calm");
    tag.updateDescription("Calm and peaceful music");
    tag.updateCategory("Mood");

    REQUIRE(tag.getName() == "Calm");
    REQUIRE(tag.getDescription() == "Calm and peaceful music");
    REQUIRE(tag.getCategory() == "Mood");
}

TEST_CASE("Tag rejects an empty updated name") {
    Tag tag("TAG001", "Relaxing");

    REQUIRE_THROWS_AS(
        tag.updateName(""),
        std::invalid_argument
    );
}

TEST_CASE("Tag identifies its category") {
    Tag tag("TAG001", "Workout", "", "Activity");

    REQUIRE(tag.hasCategory());
    REQUIRE(tag.belongsToCategory("Activity"));
    REQUIRE_FALSE(tag.belongsToCategory("Mood"));
}

TEST_CASE("Tag can identify optional information") {
    Tag tag("TAG001", "Live", "Recorded before an audience");

    REQUIRE(tag.hasDescription());
    REQUIRE_FALSE(tag.hasCategory());
}

TEST_CASE("Tag can be activated and deactivated") {
    Tag tag("TAG001", "Relaxing");

    tag.deactivate();
    REQUIRE_FALSE(tag.isActive());

    tag.activate();
    REQUIRE(tag.isActive());
}

#include "CollectionGroup.h"
#include "Playlist.h"
#include "PlaylistEntry.h"

TEST_CASE("Collection group stores its information") {
    CollectionGroup group("GRP001", "Classical Collection", "Classical music");

    REQUIRE(group.getGroupId() == "GRP001");
    REQUIRE(group.getName() == "Classical Collection");
    REQUIRE(group.getDescription() == "Classical music");
    REQUIRE(group.isActive());
    REQUIRE(group.isValid());
}

TEST_CASE("Collection group rejects invalid construction") {
    REQUIRE_THROWS_AS(
        CollectionGroup("", "Classical"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        CollectionGroup("GRP001", ""),
        std::invalid_argument
    );
}

TEST_CASE("Collection group can update its information") {
    CollectionGroup group("GRP001", "Classical");

    group.updateName("Film Soundtracks");
    group.updateDescription("Music from films");

    REQUIRE(group.getName() == "Film Soundtracks");
    REQUIRE(group.getDescription() == "Music from films");
}

TEST_CASE("Collection group rejects an empty updated name") {
    CollectionGroup group("GRP001", "Classical");

    REQUIRE_THROWS_AS(
        group.updateName(""),
        std::invalid_argument
    );
}

TEST_CASE("Collection group manages recording relationships") {
    CollectionGroup group("GRP001", "Classical");

    group.addRecording("REC001");
    group.addRecording("REC002");

    REQUIRE(group.containsRecording("REC001"));
    REQUIRE(group.containsRecording("REC002"));
    REQUIRE_FALSE(group.containsRecording("REC003"));
    REQUIRE(group.hasRecordings());
    REQUIRE(group.getRecordingCount() == 2);

    group.removeRecording("REC001");

    REQUIRE_FALSE(group.containsRecording("REC001"));
    REQUIRE(group.getRecordingCount() == 1);
}

TEST_CASE("Collection group rejects duplicate recording IDs") {
    CollectionGroup group("GRP001", "Classical");

    group.addRecording("REC001");

    REQUIRE_THROWS_AS(
        group.addRecording("REC001"),
        std::invalid_argument
    );
}

TEST_CASE("Collection group rejects empty recording IDs") {
    CollectionGroup group("GRP001", "Classical");

    REQUIRE_THROWS_AS(
        group.addRecording(""),
        std::invalid_argument
    );
}

TEST_CASE("Collection group rejects removal of missing recordings") {
    CollectionGroup group("GRP001", "Classical");

    REQUIRE_THROWS_AS(
        group.removeRecording("REC001"),
        std::invalid_argument
    );
}

TEST_CASE("Collection group can clear its recordings") {
    CollectionGroup group("GRP001", "Classical");

    group.addRecording("REC001");
    group.addRecording("REC002");
    group.clearRecordings();

    REQUIRE_FALSE(group.hasRecordings());
    REQUIRE(group.getRecordingCount() == 0);
}

TEST_CASE("Collection group can be activated and deactivated") {
    CollectionGroup group("GRP001", "Classical");

    group.deactivate();
    REQUIRE_FALSE(group.isActive());

    group.activate();
    REQUIRE(group.isActive());
}

TEST_CASE("Playlist entry stores its information") {
    PlaylistEntry entry("ENT001", "REC001", 1, "Opening track");

    REQUIRE(entry.getEntryId() == "ENT001");
    REQUIRE(entry.getRecordingId() == "REC001");
    REQUIRE(entry.getPosition() == 1);
    REQUIRE(entry.getNote() == "Opening track");
    REQUIRE(entry.hasNote());
    REQUIRE(entry.isValid());
}

TEST_CASE("Playlist entry rejects invalid information") {
    REQUIRE_THROWS_AS(
        PlaylistEntry("", "REC001", 1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        PlaylistEntry("ENT001", "", 1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        PlaylistEntry("ENT001", "REC001", 0),
        std::invalid_argument
    );
}

TEST_CASE("Playlist entry can update its position and note") {
    PlaylistEntry entry("ENT001", "REC001", 1);

    entry.updatePosition(3);
    entry.updateNote("Final track");

    REQUIRE(entry.getPosition() == 3);
    REQUIRE(entry.getNote() == "Final track");
    REQUIRE(entry.hasNote());
}

TEST_CASE("Playlist entry rejects invalid position updates") {
    PlaylistEntry entry("ENT001", "REC001", 1);

    REQUIRE_THROWS_AS(
        entry.updatePosition(0),
        std::invalid_argument
    );
}

TEST_CASE("Playlist entry identifies its recording and position") {
    PlaylistEntry entry("ENT001", "REC001", 2);

    REQUIRE(entry.matchesRecording("REC001"));
    REQUIRE_FALSE(entry.matchesRecording("REC002"));
    REQUIRE(entry.occupiesPosition(2));
    REQUIRE_FALSE(entry.occupiesPosition(1));
}

TEST_CASE("Playlist entry supports an optional note") {
    PlaylistEntry entry("ENT001", "REC001", 1);

    REQUIRE(entry.getNote().empty());
    REQUIRE_FALSE(entry.hasNote());
}

TEST_CASE("Playlist stores its information") {
    Playlist playlist("PLY001", "Morning Mix", "Music for the morning");

    REQUIRE(playlist.getPlaylistId() == "PLY001");
    REQUIRE(playlist.getName() == "Morning Mix");
    REQUIRE(playlist.getDescription() == "Music for the morning");
    REQUIRE(playlist.isActive());
    REQUIRE(playlist.isValid());
    REQUIRE_FALSE(playlist.hasEntries());
}

TEST_CASE("Playlist rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Playlist("", "Morning Mix"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Playlist("PLY001", ""),
        std::invalid_argument
    );
}

TEST_CASE("Playlist can update its information") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.updateName("Evening Mix");
    playlist.updateDescription("Music for the evening");

    REQUIRE(playlist.getName() == "Evening Mix");
    REQUIRE(playlist.getDescription() == "Music for the evening");
}

TEST_CASE("Playlist rejects an empty updated name") {
    Playlist playlist("PLY001", "Morning Mix");

    REQUIRE_THROWS_AS(
        playlist.updateName(""),
        std::invalid_argument
    );
}

TEST_CASE("Playlist can add and find entries") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));
    playlist.addEntry(PlaylistEntry("ENT002", "REC002", 2));

    REQUIRE(playlist.hasEntries());
    REQUIRE(playlist.getEntryCount() == 2);
    REQUIRE(playlist.containsRecordingId("REC001"));
    REQUIRE(playlist.containsRecordingId("REC002"));
    REQUIRE_FALSE(playlist.containsRecordingId("REC003"));

    const PlaylistEntry* entry = playlist.findEntry("ENT002");

    REQUIRE(entry != nullptr);
    REQUIRE(entry->getRecordingId() == "REC002");
    REQUIRE(entry->getPosition() == 2);
}

TEST_CASE("Playlist inserts entries at the requested position") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));
    playlist.addEntry(PlaylistEntry("ENT002", "REC002", 2));
    playlist.addEntry(PlaylistEntry("ENT003", "REC003", 2));

    const auto& entries = playlist.getEntries();

    REQUIRE(entries.size() == 3);
    REQUIRE(entries[0].getEntryId() == "ENT001");
    REQUIRE(entries[1].getEntryId() == "ENT003");
    REQUIRE(entries[2].getEntryId() == "ENT002");
    REQUIRE(entries[0].getPosition() == 1);
    REQUIRE(entries[1].getPosition() == 2);
    REQUIRE(entries[2].getPosition() == 3);
}

TEST_CASE("Playlist rejects duplicate entry IDs") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));

    REQUIRE_THROWS_AS(
        playlist.addEntry(PlaylistEntry("ENT001", "REC002", 2)),
        std::invalid_argument
    );
}

TEST_CASE("Playlist rejects duplicate recordings") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));

    REQUIRE_THROWS_AS(
        playlist.addEntry(PlaylistEntry("ENT002", "REC001", 2)),
        std::invalid_argument
    );
}

TEST_CASE("Playlist rejects entries with invalid positions") {
    Playlist playlist("PLY001", "Morning Mix");

    REQUIRE_THROWS_AS(
        playlist.addEntry(PlaylistEntry("ENT001", "REC001", 2)),
        std::invalid_argument
    );
}

TEST_CASE("Playlist can remove entries and normalize positions") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));
    playlist.addEntry(PlaylistEntry("ENT002", "REC002", 2));
    playlist.addEntry(PlaylistEntry("ENT003", "REC003", 3));

    playlist.removeEntry("ENT002");

    const auto& entries = playlist.getEntries();

    REQUIRE(entries.size() == 2);
    REQUIRE(entries[0].getPosition() == 1);
    REQUIRE(entries[1].getPosition() == 2);
    REQUIRE(entries[1].getEntryId() == "ENT003");
    REQUIRE(playlist.findEntry("ENT002") == nullptr);
}

TEST_CASE("Playlist rejects removal of missing entries") {
    Playlist playlist("PLY001", "Morning Mix");

    REQUIRE_THROWS_AS(
        playlist.removeEntry("ENT001"),
        std::invalid_argument
    );
}

TEST_CASE("Playlist can move entries") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));
    playlist.addEntry(PlaylistEntry("ENT002", "REC002", 2));
    playlist.addEntry(PlaylistEntry("ENT003", "REC003", 3));

    playlist.moveEntry("ENT003", 1);

    const auto& entries = playlist.getEntries();

    REQUIRE(entries[0].getEntryId() == "ENT003");
    REQUIRE(entries[1].getEntryId() == "ENT001");
    REQUIRE(entries[2].getEntryId() == "ENT002");
    REQUIRE(entries[0].getPosition() == 1);
    REQUIRE(entries[1].getPosition() == 2);
    REQUIRE(entries[2].getPosition() == 3);
}

TEST_CASE("Playlist rejects invalid move requests") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));

    REQUIRE_THROWS_AS(
        playlist.moveEntry("MISSING", 1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        playlist.moveEntry("ENT001", 0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        playlist.moveEntry("ENT001", 2),
        std::invalid_argument
    );
}

TEST_CASE("Playlist can clear all entries") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.addEntry(PlaylistEntry("ENT001", "REC001", 1));
    playlist.addEntry(PlaylistEntry("ENT002", "REC002", 2));

    playlist.clearEntries();

    REQUIRE_FALSE(playlist.hasEntries());
    REQUIRE(playlist.getEntryCount() == 0);
}

TEST_CASE("Playlist can be activated and deactivated") {
    Playlist playlist("PLY001", "Morning Mix");

    playlist.deactivate();
    REQUIRE_FALSE(playlist.isActive());

    playlist.activate();
    REQUIRE(playlist.isActive());
}

#include "Rating.h"
#include "Review.h"

TEST_CASE("Rating stores its information") {
    Rating rating(
        "RAT001",
        "REC001",
        5,
        "2026-11-28T10:00:00",
        "Excellent recording"
    );

    REQUIRE(rating.getRatingId() == "RAT001");
    REQUIRE(rating.getRecordingId() == "REC001");
    REQUIRE(rating.getScore() == 5);
    REQUIRE(rating.getRatedAt() == "2026-11-28T10:00:00");
    REQUIRE(rating.getComment() == "Excellent recording");
    REQUIRE(rating.hasComment());
    REQUIRE(rating.isValid());
}

TEST_CASE("Rating supports optional date and comment") {
    Rating rating("RAT001", "REC001", 4);

    REQUIRE(rating.getRatedAt().empty());
    REQUIRE(rating.getComment().empty());
    REQUIRE_FALSE(rating.hasComment());
    REQUIRE(rating.isValid());
}

TEST_CASE("Rating rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Rating("", "REC001", 5),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Rating("RAT001", "", 5),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Rating("RAT001", "REC001", 0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Rating("RAT001", "REC001", 6),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Rating("RAT001", "REC001", 4, "invalid-date"),
        std::invalid_argument
    );
}

TEST_CASE("Rating can update its score") {
    Rating rating("RAT001", "REC001", 3);

    rating.updateScore(5);

    REQUIRE(rating.getScore() == 5);
}

TEST_CASE("Rating rejects scores outside its scale") {
    Rating rating("RAT001", "REC001", 3);

    REQUIRE_THROWS_AS(
        rating.updateScore(0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        rating.updateScore(6),
        std::invalid_argument
    );
}

TEST_CASE("Rating can update its date and comment") {
    Rating rating("RAT001", "REC001", 4);

    rating.updateRatedAt("2026-11-28T10:30:00");
    rating.updateComment("Very good sound quality");

    REQUIRE(rating.getRatedAt() == "2026-11-28T10:30:00");
    REQUIRE(rating.getComment() == "Very good sound quality");
    REQUIRE(rating.hasComment());
}

TEST_CASE("Rating rejects an invalid updated date") {
    Rating rating("RAT001", "REC001", 4);

    REQUIRE_THROWS_AS(
        rating.updateRatedAt("not-a-date"),
        std::invalid_argument
    );
}

TEST_CASE("Rating identifies its recording") {
    Rating rating("RAT001", "REC001", 4);

    REQUIRE(rating.matchesRecording("REC001"));
    REQUIRE_FALSE(rating.matchesRecording("REC002"));
}

TEST_CASE("Rating exposes its valid score boundaries") {
    REQUIRE(Rating::MIN_SCORE == 1);
    REQUIRE(Rating::MAX_SCORE == 5);
}

TEST_CASE("Review stores its information") {
    Review review(
        "REV001",
        "REC001",
        "Wonderful recording",
        "The arrangement and sound quality are excellent.",
        "2026-11-28T10:00:00"
    );

    REQUIRE(review.getReviewId() == "REV001");
    REQUIRE(review.getRecordingId() == "REC001");
    REQUIRE(review.getTitle() == "Wonderful recording");
    REQUIRE(review.getContent() ==
            "The arrangement and sound quality are excellent.");
    REQUIRE(review.getCreatedAt() == "2026-11-28T10:00:00");
    REQUIRE(review.getUpdatedAt() == "2026-11-28T10:00:00");
    REQUIRE(review.isActive());
    REQUIRE(review.hasContent());
    REQUIRE_FALSE(review.hasBeenEdited());
    REQUIRE(review.isValid());
}

TEST_CASE("Review rejects invalid construction") {
    REQUIRE_THROWS_AS(
        Review("", "REC001", "Title", "Content",
               "2026-11-28T10:00:00"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Review("REV001", "", "Title", "Content",
               "2026-11-28T10:00:00"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Review("REV001", "REC001", "", "Content",
               "2026-11-28T10:00:00"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Review("REV001", "REC001", "Title", "Content",
               "invalid-date"),
        std::invalid_argument
    );
}

TEST_CASE("Review can update its title and content") {
    Review review(
        "REV001",
        "REC001",
        "Original title",
        "Original content",
        "2026-11-28T10:00:00"
    );

    review.updateTitle("Updated title");
    review.updateContent("Updated review content");

    REQUIRE(review.getTitle() == "Updated title");
    REQUIRE(review.getContent() == "Updated review content");
    REQUIRE(review.hasContent());
}

TEST_CASE("Review rejects an empty updated title") {
    Review review(
        "REV001",
        "REC001",
        "Original title",
        "Content",
        "2026-11-28T10:00:00"
    );

    REQUIRE_THROWS_AS(
        review.updateTitle(""),
        std::invalid_argument
    );
}

TEST_CASE("Review can record an edit timestamp") {
    Review review(
        "REV001",
        "REC001",
        "Original title",
        "Content",
        "2026-11-28T10:00:00"
    );

    review.updateEditedAt("2026-11-28T11:00:00");

    REQUIRE(review.getUpdatedAt() == "2026-11-28T11:00:00");
    REQUIRE(review.hasBeenEdited());
}

TEST_CASE("Review rejects invalid edit timestamps") {
    Review review(
        "REV001",
        "REC001",
        "Original title",
        "Content",
        "2026-11-28T10:00:00"
    );

    REQUIRE_THROWS_AS(
        review.updateEditedAt("invalid-date"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        review.updateEditedAt("2026-11-28T09:00:00"),
        std::invalid_argument
    );
}

TEST_CASE("Review can be activated and deactivated") {
    Review review(
        "REV001",
        "REC001",
        "Title",
        "Content",
        "2026-11-28T10:00:00"
    );

    review.deactivate();
    REQUIRE_FALSE(review.isActive());

    review.activate();
    REQUIRE(review.isActive());
}

TEST_CASE("Review identifies its recording") {
    Review review(
        "REV001",
        "REC001",
        "Title",
        "Content",
        "2026-11-28T10:00:00"
    );

    REQUIRE(review.matchesRecording("REC001"));
    REQUIRE_FALSE(review.matchesRecording("REC002"));
}

TEST_CASE("Review can have empty written content") {
    Review review(
        "REV001",
        "REC001",
        "Title only",
        "",
        "2026-11-28T10:00:00"
    );

    REQUIRE_FALSE(review.hasContent());
    REQUIRE(review.isValid());
}

TEST_CASE("Listening session stores its information") {
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240, "Morning music");

    REQUIRE(session.getSessionId() == "SES001");
    REQUIRE(session.getRecordingId() == "REC001");
    REQUIRE(session.getListenedAt() == "2026-11-28T10:00:00");
    REQUIRE(session.getDurationSeconds() == 240);
    REQUIRE(session.getNotes() == "Morning music");
}

TEST_CASE("Listening session supports optional notes") {
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);

    REQUIRE_FALSE(session.hasNotes());
    REQUIRE(session.isValid());
}

TEST_CASE("Listening session rejects invalid construction") {
    REQUIRE_THROWS_AS(
        ListeningSession("", "REC001", "2026-11-28T10:00:00", 240),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        ListeningSession("SES001", "", "2026-11-28T10:00:00", 240),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        ListeningSession("SES001", "REC001", "invalid", 240),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 0),
        std::invalid_argument);
}

TEST_CASE("Listening session can update its information") {
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);

    session.updateListenedAt("2026-11-28T11:00:00");
    session.updateDuration(300);
    session.updateNotes("Updated notes");

    REQUIRE(session.getListenedAt() == "2026-11-28T11:00:00");
    REQUIRE(session.getDurationSeconds() == 300);
    REQUIRE(session.getNotes() == "Updated notes");
    REQUIRE(session.hasNotes());
}

TEST_CASE("Listening session rejects invalid updates") {
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);

    REQUIRE_THROWS_AS(
        session.updateListenedAt("invalid"),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        session.updateDuration(0),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        session.updateDuration(-10),
        std::invalid_argument);
}

TEST_CASE("Listening session identifies its recording") {
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);

    REQUIRE(session.matchesRecording("REC001"));
    REQUIRE_FALSE(session.matchesRecording("REC002"));
}

TEST_CASE("Listening history starts empty") {
    ListeningHistory history;

    REQUIRE(history.getSessionCount() == 0);
    REQUIRE(history.getTotalListeningSeconds() == 0);
    REQUIRE_FALSE(history.hasSessions());
    REQUIRE(history.isValid());
}

TEST_CASE("Listening history can add sessions") {
    ListeningHistory history;
    ListeningSession session(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);

    history.addSession(session);

    REQUIRE(history.getSessionCount() == 1);
    REQUIRE(history.containsSession("SES001"));
    REQUIRE(history.hasSessions());
}

TEST_CASE("Listening history rejects duplicate session IDs") {
    ListeningHistory history;
    ListeningSession first(
        "SES001", "REC001", "2026-11-28T10:00:00", 240);
    ListeningSession second(
        "SES001", "REC002", "2026-11-28T11:00:00", 300);

    history.addSession(first);

    REQUIRE_THROWS_AS(
        history.addSession(second),
        std::invalid_argument);

    REQUIRE(history.getSessionCount() == 1);
}

TEST_CASE("Listening history can find a session") {
    ListeningHistory history;
    history.addSession(ListeningSession(
        "SES001", "REC001", "2026-11-28T10:00:00", 240));

    const ListeningSession* found = history.findSession("SES001");

    REQUIRE(found != nullptr);
    REQUIRE(found->getRecordingId() == "REC001");
    REQUIRE(history.findSession("SES999") == nullptr);
}

TEST_CASE("Listening history can find sessions by recording") {
    ListeningHistory history;

    history.addSession(ListeningSession(
        "SES001", "REC001", "2026-11-28T10:00:00", 240));
    history.addSession(ListeningSession(
        "SES002", "REC002", "2026-11-28T11:00:00", 180));
    history.addSession(ListeningSession(
        "SES003", "REC001", "2026-11-28T12:00:00", 300));

    const auto results = history.findByRecording("REC001");

    REQUIRE(results.size() == 2);
    REQUIRE(results[0]->getSessionId() == "SES001");
    REQUIRE(results[1]->getSessionId() == "SES003");
}

TEST_CASE("Listening history calculates total listening time") {
    ListeningHistory history;

    history.addSession(ListeningSession(
        "SES001", "REC001", "2026-11-28T10:00:00", 240));
    history.addSession(ListeningSession(
        "SES002", "REC002", "2026-11-28T11:00:00", 180));

    REQUIRE(history.getTotalListeningSeconds() == 420);
}

TEST_CASE("Listening history can remove a session") {
    ListeningHistory history;

    history.addSession(ListeningSession(
        "SES001", "REC001", "2026-11-28T10:00:00", 240));

    history.removeSession("SES001");

    REQUIRE(history.getSessionCount() == 0);
    REQUIRE_FALSE(history.containsSession("SES001"));
}

TEST_CASE("Listening history rejects removal of missing sessions") {
    ListeningHistory history;

    REQUIRE_THROWS_AS(
        history.removeSession("SES999"),
        std::invalid_argument);
}

TEST_CASE("Listening history can clear all sessions") {
    ListeningHistory history;

    history.addSession(ListeningSession(
        "SES001", "REC001", "2026-11-28T10:00:00", 240));
    history.addSession(ListeningSession(
        "SES002", "REC002", "2026-11-28T11:00:00", 180));

    history.clear();

    REQUIRE(history.getSessionCount() == 0);
    REQUIRE_FALSE(history.hasSessions());
    REQUIRE(history.isValid());
}

TEST_CASE("Library settings use default values") {
    LibrarySettings settings;

    REQUIRE(settings.getLibraryName() == "My Audio Collection");
    REQUIRE(settings.getStorageFilePath() == "audio_collection.acdb");
    REQUIRE_FALSE(settings.isAutomaticBackupEnabled());
    REQUIRE(settings.getMaximumBackupCount() ==
            LibrarySettings::DEFAULT_BACKUP_COUNT);
    REQUIRE_FALSE(settings.shouldShowArchivedRecordings());
    REQUIRE(settings.getDefaultAudioFormat() == AudioFormat::MP3);
    REQUIRE(settings.isValid());
}

TEST_CASE("Library settings accept custom library details") {
    LibrarySettings settings("My Music", "music-library.acdb");

    REQUIRE(settings.getLibraryName() == "My Music");
    REQUIRE(settings.getStorageFilePath() == "music-library.acdb");
}

TEST_CASE("Library settings reject empty required values") {
    REQUIRE_THROWS_AS(
        LibrarySettings("", "audio_collection.acdb"),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        LibrarySettings("My Music", ""),
        std::invalid_argument);
}

TEST_CASE("Library settings can update library details") {
    LibrarySettings settings;

    settings.updateLibraryName("New Library");
    settings.updateStorageFilePath("new-library.acdb");

    REQUIRE(settings.getLibraryName() == "New Library");
    REQUIRE(settings.getStorageFilePath() == "new-library.acdb");
}

TEST_CASE("Library settings reject empty updates") {
    LibrarySettings settings;

    REQUIRE_THROWS_AS(
        settings.updateLibraryName(""),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        settings.updateStorageFilePath(""),
        std::invalid_argument);
}

TEST_CASE("Library settings can enable and disable automatic backups") {
    LibrarySettings settings;

    settings.enableAutomaticBackup();
    REQUIRE(settings.isAutomaticBackupEnabled());

    settings.disableAutomaticBackup();
    REQUIRE_FALSE(settings.isAutomaticBackupEnabled());
}

TEST_CASE("Library settings validate backup count") {
    LibrarySettings settings;

    settings.updateMaximumBackupCount(10);
    REQUIRE(settings.getMaximumBackupCount() == 10);

    REQUIRE_THROWS_AS(
        settings.updateMaximumBackupCount(0),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        settings.updateMaximumBackupCount(
            LibrarySettings::MAXIMUM_BACKUP_COUNT + 1),
        std::invalid_argument);
}

TEST_CASE("Library settings control archived recording visibility") {
    LibrarySettings settings;

    settings.showArchivedRecordings();
    REQUIRE(settings.shouldShowArchivedRecordings());

    settings.hideArchivedRecordings();
    REQUIRE_FALSE(settings.shouldShowArchivedRecordings());
}

TEST_CASE("Library settings can update the default audio format") {
    LibrarySettings settings;

    settings.updateDefaultAudioFormat(AudioFormat::FLAC);

    REQUIRE(settings.getDefaultAudioFormat() == AudioFormat::FLAC);
}

TEST_CASE("Library settings reject an unknown default audio format") {
    LibrarySettings settings;

    REQUIRE_THROWS_AS(
        settings.updateDefaultAudioFormat(AudioFormat::Unknown),
        std::invalid_argument);
}

TEST_CASE("Audio collection starts empty and valid") {
    AudioCollection collection;

    REQUIRE(collection.isEmpty());
    REQUIRE(collection.isValid());
    REQUIRE(collection.getRecordingCount() == 0);
    REQUIRE(collection.getArtistCount() == 0);
    REQUIRE(collection.getAlbumCount() == 0);
}

TEST_CASE("Audio collection can add and find recordings") {
    AudioCollection collection;
    AudioRecording recording("REC001", "Example Song", 215);

    collection.addRecording(recording);

    REQUIRE_FALSE(collection.isEmpty());
    REQUIRE(collection.getRecordingCount() == 1);

    AudioRecording* found = collection.findRecording("REC001");

    REQUIRE(found != nullptr);
    REQUIRE(found->getTitle() == "Example Song");
    REQUIRE(found->getRecordingId() == "REC001");
}

TEST_CASE("Audio collection returns null for a missing recording") {
    AudioCollection collection;

    REQUIRE(collection.findRecording("REC999") == nullptr);
}

TEST_CASE("Audio collection rejects duplicate recording IDs") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("REC001", "First Song", 180)
    );

    REQUIRE_THROWS_AS(
        collection.addRecording(
            AudioRecording("REC001", "Second Song", 200)
        ),
        std::invalid_argument
    );

    REQUIRE(collection.getRecordingCount() == 1);
}

TEST_CASE("Audio collection can remove recordings") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("REC001", "Example Song", 215)
    );

    collection.removeRecording("REC001");

    REQUIRE(collection.getRecordingCount() == 0);
    REQUIRE(collection.findRecording("REC001") == nullptr);
    REQUIRE(collection.isEmpty());
}

TEST_CASE("Audio collection rejects removal of missing recordings") {
    AudioCollection collection;

    REQUIRE_THROWS_AS(
        collection.removeRecording("REC999"),
        std::out_of_range
    );
}

TEST_CASE("Audio collection exposes its recordings as read-only data") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("REC001", "Example Song", 215)
    );

    const AudioCollection& readOnlyCollection = collection;

    const AudioRecording* found =
        readOnlyCollection.findRecording("REC001");

    REQUIRE(found != nullptr);
    REQUIRE(found->getTitle() == "Example Song");
    REQUIRE(readOnlyCollection.getRecordings().size() == 1);
}

TEST_CASE("Audio collection allows updates through mutable lookup") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("REC001", "Old Title", 215)
    );

    AudioRecording* found = collection.findRecording("REC001");

    REQUIRE(found != nullptr);

    found->updateTitle("Updated Title");

    REQUIRE(
        collection.findRecording("REC001")->getTitle()
        == "Updated Title"
    );
}

TEST_CASE("Audio collection can manage artists") {
    AudioCollection collection;

    collection.addArtist(Artist("ART001", "Example Artist"));

    REQUIRE(collection.getArtistCount() == 1);
    REQUIRE(collection.findArtist("ART001") != nullptr);
    REQUIRE(collection.findArtist("ART999") == nullptr);

    collection.removeArtist("ART001");

    REQUIRE(collection.getArtistCount() == 0);
    REQUIRE(collection.findArtist("ART001") == nullptr);
}

TEST_CASE("Audio collection rejects duplicate artist IDs") {
    AudioCollection collection;

    collection.addArtist(Artist("ART001", "First Artist"));

    REQUIRE_THROWS_AS(
        collection.addArtist(Artist("ART001", "Second Artist")),
        std::invalid_argument
    );

    REQUIRE(collection.getArtistCount() == 1);
}

TEST_CASE("Audio collection can manage albums") {
    AudioCollection collection;

    collection.addAlbum(Album("ALB001", "Example Album"));

    REQUIRE(collection.getAlbumCount() == 1);
    REQUIRE(collection.findAlbum("ALB001") != nullptr);
    REQUIRE(collection.findAlbum("ALB999") == nullptr);

    collection.removeAlbum("ALB001");

    REQUIRE(collection.getAlbumCount() == 0);
}

TEST_CASE("Audio collection rejects duplicate album IDs") {
    AudioCollection collection;

    collection.addAlbum(Album("ALB001", "First Album"));

    REQUIRE_THROWS_AS(
        collection.addAlbum(Album("ALB001", "Second Album")),
        std::invalid_argument
    );

    REQUIRE(collection.getAlbumCount() == 1);
}

TEST_CASE("Audio collection can manage audio files") {
    AudioCollection collection;

    collection.addAudioFile(
        AudioFile("FILE001", "music/song.mp3", AudioFormat::MP3)
    );

    REQUIRE(collection.getAudioFiles().size() == 1);
    REQUIRE(collection.findAudioFile("FILE001") != nullptr);

    collection.removeAudioFile("FILE001");

    REQUIRE(collection.getAudioFiles().empty());
}

TEST_CASE("Audio collection can manage metadata") {
    AudioCollection collection;

    collection.addMetadata(
        AudioMetadata("META001", "Example Song")
    );

    REQUIRE(collection.getMetadata().size() == 1);
    REQUIRE(collection.findMetadata("META001") != nullptr);

    collection.removeMetadata("META001");

    REQUIRE(collection.getMetadata().empty());
}

TEST_CASE("Audio collection can manage contributors and contributions") {
    AudioCollection collection;

    collection.addContributor(
        Contributor("CONT001", "Example Contributor")
    );

    collection.addContribution(
        Contribution(
            "CONTR001",
            "REC001",
            "CONT001",
            ContributionRole::Composer
        )
    );

    REQUIRE(collection.getContributors().size() == 1);
    REQUIRE(collection.getContributions().size() == 1);
    REQUIRE(collection.findContributor("CONT001") != nullptr);
    REQUIRE(collection.findContribution("CONTR001") != nullptr);
}

TEST_CASE("Audio collection can manage genres and tags") {
    AudioCollection collection;

    collection.addGenre(Genre("GEN001", "Rock"));
    collection.addTag(Tag("TAG001", "Favourite"));

    REQUIRE(collection.getGenres().size() == 1);
    REQUIRE(collection.getTags().size() == 1);
    REQUIRE(collection.findGenre("GEN001") != nullptr);
    REQUIRE(collection.findTag("TAG001") != nullptr);

    collection.removeGenre("GEN001");
    collection.removeTag("TAG001");

    REQUIRE(collection.getGenres().empty());
    REQUIRE(collection.getTags().empty());
}

TEST_CASE("Audio collection can manage collection groups") {
    AudioCollection collection;

    collection.addCollectionGroup(
        CollectionGroup("GRP001", "Road Trip")
    );

    REQUIRE(collection.getCollectionGroups().size() == 1);
    REQUIRE(collection.findCollectionGroup("GRP001") != nullptr);

    collection.removeCollectionGroup("GRP001");

    REQUIRE(collection.getCollectionGroups().empty());
}

TEST_CASE("Audio collection can manage playlists") {
    AudioCollection collection;

    collection.addPlaylist(Playlist("PLY001", "Workout"));

    REQUIRE(collection.getPlaylists().size() == 1);
    REQUIRE(collection.findPlaylist("PLY001") != nullptr);

    collection.removePlaylist("PLY001");

    REQUIRE(collection.getPlaylists().empty());
}

TEST_CASE("Audio collection can manage ratings and reviews") {
    AudioCollection collection;

    collection.addRating(Rating("RAT001", "REC001", 5));

    collection.addReview(
        Review(
            "REV001",
            "REC001",
            "Excellent",
            "A very good recording.",
            "2026-11-28T10:00:00"
        )
    );

    REQUIRE(collection.getRatings().size() == 1);
    REQUIRE(collection.getReviews().size() == 1);
    REQUIRE(collection.findRating("RAT001") != nullptr);
    REQUIRE(collection.findReview("REV001") != nullptr);

    collection.removeRating("RAT001");
    collection.removeReview("REV001");

    REQUIRE(collection.getRatings().empty());
    REQUIRE(collection.getReviews().empty());
}

TEST_CASE("Audio collection owns its listening history") {
    AudioCollection collection;

    ListeningHistory& history = collection.getListeningHistory();

    history.addSession(
        ListeningSession(
            "SES001",
            "REC001",
            "2026-11-28T10:00:00",
            240
        )
    );

    REQUIRE(collection.getListeningHistory().getSessionCount() == 1);
    REQUIRE(collection.getListeningHistory()
                .getTotalListeningSeconds() == 240);
    REQUIRE_FALSE(collection.isEmpty());
}

TEST_CASE("Audio collection owns its library settings") {
    AudioCollection collection;

    LibrarySettings& settings = collection.getLibrarySettings();

    settings.updateLibraryName("My Test Library");

    REQUIRE(
        collection.getLibrarySettings().getLibraryName()
        == "My Test Library"
    );
}

TEST_CASE("Audio collection validates its stored entities") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("REC001", "Example Song", 215)
    );

    collection.addArtist(
        Artist("ART001", "Example Artist")
    );

    collection.addAlbum(
        Album("ALB001", "Example Album")
    );

    REQUIRE(collection.isValid());
}

TEST_CASE("Validation issue stores its information") {
    ValidationIssue issue(
        ValidationSeverity::Error,
        "AudioRecording",
        "REC001",
        "Referenced artist does not exist."
    );

    REQUIRE(issue.getSeverity() == ValidationSeverity::Error);
    REQUIRE(issue.getEntityType() == "AudioRecording");
    REQUIRE(issue.getEntityId() == "REC001");
    REQUIRE(issue.getMessage() == "Referenced artist does not exist.");
}

TEST_CASE("Validation issue identifies errors") {
    ValidationIssue issue(
        ValidationSeverity::Error,
        "Artist",
        "ART001",
        "Artist information is invalid."
    );

    REQUIRE(issue.isError());
    REQUIRE_FALSE(issue.isWarning());
}

TEST_CASE("Validation issue identifies warnings") {
    ValidationIssue issue(
        ValidationSeverity::Warning,
        "AudioFile",
        "FILE001",
        "Audio file could not be found."
    );

    REQUIRE(issue.isWarning());
    REQUIRE_FALSE(issue.isError());
}

TEST_CASE("Validation issue rejects an empty entity type") {
    REQUIRE_THROWS_AS(
        ValidationIssue(
            ValidationSeverity::Error,
            "",
            "REC001",
            "Invalid reference."
        ),
        std::invalid_argument
    );
}

TEST_CASE("Validation issue rejects an empty message") {
    REQUIRE_THROWS_AS(
        ValidationIssue(
            ValidationSeverity::Error,
            "AudioRecording",
            "REC001",
            ""
        ),
        std::invalid_argument
    );
}

TEST_CASE("Validation issue rejects an unknown severity") {
    REQUIRE_THROWS_AS(
        ValidationIssue(
            static_cast<ValidationSeverity>(99),
            "AudioRecording",
            "REC001",
            "Invalid severity."
        ),
        std::invalid_argument
    );
}


TEST_CASE("Validation result starts empty") {
    ValidationResult result;

    REQUIRE(result.getIssueCount() == 0);
    REQUIRE(result.getErrorCount() == 0);
    REQUIRE(result.getWarningCount() == 0);
    REQUIRE_FALSE(result.hasErrors());
    REQUIRE_FALSE(result.hasWarnings());
    REQUIRE(result.isValid());
}

TEST_CASE("Validation result can add errors") {
    ValidationResult result;

    result.addError(
        "AudioRecording",
        "REC001",
        "Referenced artist does not exist."
    );

    REQUIRE(result.getIssueCount() == 1);
    REQUIRE(result.getErrorCount() == 1);
    REQUIRE(result.hasErrors());
    REQUIRE_FALSE(result.isValid());
}

TEST_CASE("Validation result can add warnings") {
    ValidationResult result;

    result.addWarning(
        "AudioFile",
        "FILE001",
        "Audio file could not be found."
    );

    REQUIRE(result.getIssueCount() == 1);
    REQUIRE(result.getWarningCount() == 1);
    REQUIRE(result.hasWarnings());
    REQUIRE_FALSE(result.hasErrors());
    REQUIRE(result.isValid());
}

TEST_CASE("Validation result can store multiple issues") {
    ValidationResult result;

    result.addError("Artist", "ART001", "Missing artist.");
    result.addWarning("AudioFile", "FILE001", "File is unavailable.");
    result.addError("Album", "ALB001", "Missing album.");

    REQUIRE(result.getIssueCount() == 3);
    REQUIRE(result.getErrorCount() == 2);
    REQUIRE(result.getWarningCount() == 1);
}

TEST_CASE("Validation result can add an existing issue") {
    ValidationResult result;

    ValidationIssue issue(
        ValidationSeverity::Warning,
        "AudioRecording",
        "REC001",
        "Recording has no tags."
    );

    result.addIssue(issue);

    REQUIRE(result.getIssueCount() == 1);
    REQUIRE(result.getIssues().front().getMessage() ==
            "Recording has no tags.");
}

TEST_CASE("Validation result can be cleared") {
    ValidationResult result;

    result.addError("Artist", "ART001", "Missing artist.");
    result.addWarning("AudioFile", "FILE001", "Missing file.");

    result.clear();

    REQUIRE(result.getIssueCount() == 0);
    REQUIRE(result.getErrorCount() == 0);
    REQUIRE(result.getWarningCount() == 0);
    REQUIRE(result.isValid());
}


// VALIDATION_SERVICE_TESTS
TEST_CASE("Validation service accepts an empty collection") {
    AudioCollection collection;
    ValidationService service;

    const ValidationResult result = service.validate(collection);

    CHECK(result.isValid());
    CHECK(result.getIssueCount() == 0);
}

TEST_CASE("Validation service detects missing recording relationships") {
    AudioCollection collection;
    ValidationService service;

    AudioRecording recording(
        "R1", "Song", 180, "", "", "", 0,
        "MISSING_FILE", "MISSING_METADATA", "MISSING_ALBUM"
    );
    recording.addArtist("MISSING_ARTIST");
    recording.addGenre("MISSING_GENRE");
    recording.addTag("MISSING_TAG");
    collection.addRecording(recording);

    const ValidationResult result = service.validate(collection);

    CHECK(result.hasErrors());
    CHECK(result.getErrorCount() == 6);
}

TEST_CASE("Validation service checks albums playlists and groups") {
    AudioCollection collection;
    ValidationService service;

    Album album("AL1", "Album");
    album.addArtist("MISSING_ARTIST");
    album.addTrack(AlbumTrack("AT1", "MISSING_RECORDING", 1));
    collection.addAlbum(album);

    CollectionGroup group("CG1", "Group");
    group.addRecording("MISSING_GROUP_RECORDING");
    collection.addCollectionGroup(group);

    Playlist playlist("P1", "Playlist");
    playlist.addEntry(PlaylistEntry("PE1", "MISSING_PLAYLIST_RECORDING", 1));
    collection.addPlaylist(playlist);

    const ValidationResult result = service.validate(collection);

    CHECK(result.getErrorCount() == 4);
}

TEST_CASE("Validation service checks contributions ratings reviews and sessions") {
    AudioCollection collection;
    ValidationService service;

    collection.addContribution(Contribution(
        "CO1", "MISSING_RECORDING", "MISSING_CONTRIBUTOR",
        ContributionRole::Producer
    ));
    collection.addRating(Rating("RA1", "MISSING_RATING_RECORDING", 5));
    collection.addReview(Review(
        "RV1", "MISSING_REVIEW_RECORDING", "Title", "Text",
        "2026-01-01T12:00:00"
    ));
    collection.getListeningHistory().addSession(ListeningSession(
        "LS1", "MISSING_SESSION_RECORDING", "2026-01-01T12:00:00", 60
    ));

    const ValidationResult result = service.validate(collection);

    CHECK(result.getErrorCount() == 5);
}

TEST_CASE("Validation service detects missing and circular genre parents") {
    AudioCollection collection;
    ValidationService service;

    collection.addGenre(Genre("G1", "Missing parent", "", "G404"));
    collection.addGenre(Genre("G2", "Cycle A", "", "G3"));
    collection.addGenre(Genre("G3", "Cycle B", "", "G2"));

    const ValidationResult result = service.validate(collection);

    CHECK(result.hasErrors());
    CHECK(result.getErrorCount() >= 2);
}

TEST_CASE("Validation service accepts valid relationships") {
    AudioCollection collection;
    ValidationService service;

    collection.addAudioFile(AudioFile("F1", "song.mp3", AudioFormat::MP3));
    collection.addMetadata(AudioMetadata("M1", "Song metadata"));
    collection.addArtist(Artist("A1", "Artist"));
    collection.addContributor(Contributor("C1", "Contributor"));
    collection.addGenre(Genre("G1", "Rock"));
    collection.addTag(Tag("T1", "Favorite"));

    AudioRecording recording(
        "R1", "Song", 180, "", "", "", 0, "F1", "M1", "AL1"
    );
    recording.addArtist("A1");
    recording.addGenre("G1");
    recording.addTag("T1");
    collection.addRecording(recording);

    Album album("AL1", "Album");
    album.addArtist("A1");
    album.addTrack(AlbumTrack("AT1", "R1", 1));
    collection.addAlbum(album);

    collection.addContribution(Contribution(
        "CO1", "R1", "C1", ContributionRole::Producer
    ));

    CollectionGroup group("CG1", "Group");
    group.addRecording("R1");
    collection.addCollectionGroup(group);

    Playlist playlist("P1", "Playlist");
    playlist.addEntry(PlaylistEntry("PE1", "R1", 1));
    collection.addPlaylist(playlist);

    collection.addRating(Rating("RA1", "R1", 5));
    collection.addReview(Review(
        "RV1", "R1", "Review", "Good", "2026-01-01T12:00:00"
    ));
    collection.getListeningHistory().addSession(ListeningSession(
        "LS1", "R1", "2026-01-01T12:00:00", 60
    ));

    const ValidationResult result = service.validate(collection);

    CHECK(result.isValid());
    CHECK(result.getIssueCount() == 0);
}


// SEARCH_CRITERIA_TESTS
TEST_CASE("Search criteria starts empty and valid") {
    SearchCriteria criteria;

    CHECK(criteria.isEmpty());
    CHECK(criteria.isValid());
    CHECK_FALSE(criteria.hasTextQuery());
    CHECK_FALSE(criteria.hasArtistFilter());
    CHECK_FALSE(criteria.hasGenreFilter());
    CHECK_FALSE(criteria.hasTagFilter());
    CHECK_FALSE(criteria.hasFormatFilter());
    CHECK_FALSE(criteria.hasDurationFilter());
}

TEST_CASE("Search criteria stores text and relationship filters") {
    SearchCriteria criteria;

    criteria.setTextQuery("jazz");
    criteria.setArtistId("A1");
    criteria.setGenreId("G1");
    criteria.setTagId("T1");

    CHECK(criteria.getTextQuery() == "jazz");
    CHECK(criteria.getArtistId() == "A1");
    CHECK(criteria.getGenreId() == "G1");
    CHECK(criteria.getTagId() == "T1");
    CHECK(criteria.hasTextQuery());
    CHECK(criteria.hasArtistFilter());
    CHECK(criteria.hasGenreFilter());
    CHECK(criteria.hasTagFilter());
    CHECK_FALSE(criteria.isEmpty());
}

TEST_CASE("Search criteria supports audio format filtering") {
    SearchCriteria criteria;

    criteria.setFormat(AudioFormat::FLAC);

    CHECK(criteria.getFormat() == AudioFormat::FLAC);
    CHECK(criteria.hasFormatFilter());

    criteria.setFormat(AudioFormat::Unknown);

    CHECK_FALSE(criteria.hasFormatFilter());
}

TEST_CASE("Search criteria rejects unsupported audio formats") {
    SearchCriteria criteria;

    CHECK_THROWS_AS(
        criteria.setFormat(static_cast<AudioFormat>(999)),
        std::invalid_argument
    );
}

TEST_CASE("Search criteria stores favorite and archived options") {
    SearchCriteria criteria;

    criteria.setFavoritesOnly(true);
    criteria.setIncludeArchived(true);

    CHECK(criteria.isFavoritesOnly());
    CHECK(criteria.includesArchived());
    CHECK_FALSE(criteria.isEmpty());
}

TEST_CASE("Search criteria accepts valid duration ranges") {
    SearchCriteria criteria;

    criteria.setDurationRange(60, 300);

    CHECK(criteria.getMinimumDuration() == 60);
    CHECK(criteria.getMaximumDuration() == 300);
    CHECK(criteria.hasDurationFilter());
    CHECK(criteria.isValid());
}

TEST_CASE("Search criteria accepts an open-ended duration range") {
    SearchCriteria criteria;

    criteria.setDurationRange(120, 0);

    CHECK(criteria.getMinimumDuration() == 120);
    CHECK(criteria.getMaximumDuration() == 0);
    CHECK(criteria.isValid());
}

TEST_CASE("Search criteria rejects invalid duration ranges") {
    SearchCriteria criteria;

    CHECK_THROWS_AS(criteria.setDurationRange(-1, 100), std::invalid_argument);
    CHECK_THROWS_AS(criteria.setDurationRange(100, -1), std::invalid_argument);
    CHECK_THROWS_AS(criteria.setDurationRange(300, 100), std::invalid_argument);
}

TEST_CASE("Search criteria can clear all filters") {
    SearchCriteria criteria;

    criteria.setTextQuery("rock");
    criteria.setArtistId("A1");
    criteria.setFormat(AudioFormat::MP3);
    criteria.setFavoritesOnly(true);
    criteria.setIncludeArchived(true);
    criteria.setDurationRange(60, 300);

    criteria.clear();

    CHECK(criteria.isEmpty());
    CHECK(criteria.isValid());
    CHECK(criteria.getTextQuery().empty());
    CHECK(criteria.getArtistId().empty());
    CHECK(criteria.getFormat() == AudioFormat::Unknown);
    CHECK_FALSE(criteria.isFavoritesOnly());
    CHECK_FALSE(criteria.includesArchived());
    CHECK(criteria.getMinimumDuration() == 0);
    CHECK(criteria.getMaximumDuration() == 0);
}


// SEARCH_RESULT_TESTS
TEST_CASE("Search result starts empty and valid") {
    SearchResult result;
    REQUIRE(result.isEmpty());
    REQUIRE(result.isValid());
    REQUIRE(result.getResultCount() == 0);
}

TEST_CASE("Search result can add recording IDs") {
    SearchResult result;
    result.addRecordingId("REC001");
    result.addRecordingId("REC002");

    REQUIRE(result.getResultCount() == 2);
    REQUIRE(result.containsRecording("REC001"));
    REQUIRE(result.containsRecording("REC002"));
}

TEST_CASE("Search result rejects empty recording IDs") {
    SearchResult result;
    REQUIRE_THROWS_AS(result.addRecordingId(""), std::invalid_argument);
    REQUIRE(result.isEmpty());
}

TEST_CASE("Search result rejects duplicate recording IDs") {
    SearchResult result;
    result.addRecordingId("REC001");

    REQUIRE_THROWS_AS(result.addRecordingId("REC001"), std::invalid_argument);
    REQUIRE(result.getResultCount() == 1);
}

TEST_CASE("Search result can remove a recording ID") {
    SearchResult result;
    result.addRecordingId("REC001");
    result.addRecordingId("REC002");

    REQUIRE(result.removeRecordingId("REC001"));
    REQUIRE_FALSE(result.containsRecording("REC001"));
    REQUIRE(result.getResultCount() == 1);
}

TEST_CASE("Search result returns false when removing a missing ID") {
    SearchResult result;
    REQUIRE_FALSE(result.removeRecordingId("MISSING"));
}

TEST_CASE("Search result exposes recording IDs as read-only data") {
    SearchResult result;
    result.addRecordingId("REC001");

    const std::vector<EntityId>& ids = result.getRecordingIds();
    REQUIRE(ids.size() == 1);
    REQUIRE(ids.front() == "REC001");
}

TEST_CASE("Search result can clear all recording IDs") {
    SearchResult result;
    result.addRecordingId("REC001");
    result.addRecordingId("REC002");

    result.clear();

    REQUIRE(result.isEmpty());
    REQUIRE(result.isValid());
    REQUIRE(result.getResultCount() == 0);
}


// SEARCH_SERVICE_TESTS
TEST_CASE("Search service returns non-archived recordings by default") {
    AudioCollection collection;
    SearchService service;

    collection.addRecording(AudioRecording("R1", "Song One", 180));
    collection.addRecording(AudioRecording("R2", "Song Two", 200));

    AudioRecording archived("R3", "Archived Song", 220);
    archived.archive();
    collection.addRecording(archived);

    const SearchResult result = service.search(collection, SearchCriteria());

    REQUIRE(result.getResultCount() == 2);
    REQUIRE(result.containsRecording("R1"));
    REQUIRE(result.containsRecording("R2"));
    REQUIRE_FALSE(result.containsRecording("R3"));
}

TEST_CASE("Search service can include archived recordings") {
    AudioCollection collection;
    SearchService service;

    AudioRecording recording("R1", "Archived Song", 180);
    recording.archive();
    collection.addRecording(recording);

    SearchCriteria criteria;
    criteria.setIncludeArchived(true);

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R1"));
}

TEST_CASE("Search service performs case-insensitive text searches") {
    AudioCollection collection;
    SearchService service;

    collection.addRecording(
        AudioRecording("R1", "Jazz Evening", 180, "", "Live performance")
    );
    collection.addRecording(
        AudioRecording("R2", "Rock Anthem", 200, "", "Studio recording")
    );

    SearchCriteria criteria;
    criteria.setTextQuery("JAZZ");

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R1"));
}

TEST_CASE("Search service searches recording descriptions and languages") {
    AudioCollection collection;
    SearchService service;

    collection.addRecording(
        AudioRecording("R1", "First Song", 180, "", "Acoustic session", "English")
    );
    collection.addRecording(
        AudioRecording("R2", "Second Song", 200, "", "Studio version", "French")
    );

    SearchCriteria descriptionCriteria;
    descriptionCriteria.setTextQuery("ACOUSTIC");

    SearchCriteria languageCriteria;
    languageCriteria.setTextQuery("french");

    const SearchResult descriptionResult =
        service.search(collection, descriptionCriteria);
    const SearchResult languageResult =
        service.search(collection, languageCriteria);

    REQUIRE(descriptionResult.containsRecording("R1"));
    REQUIRE(languageResult.containsRecording("R2"));
}

TEST_CASE("Search service filters by artist genre and tag") {
    AudioCollection collection;
    SearchService service;

    AudioRecording first("R1", "First Song", 180);
    first.addArtist("A1");
    first.addGenre("G1");
    first.addTag("T1");

    AudioRecording second("R2", "Second Song", 180);
    second.addArtist("A2");
    second.addGenre("G1");
    second.addTag("T2");

    collection.addRecording(first);
    collection.addRecording(second);

    SearchCriteria criteria;
    criteria.setArtistId("A1");
    criteria.setGenreId("G1");
    criteria.setTagId("T1");

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R1"));
    REQUIRE_FALSE(result.containsRecording("R2"));
}

TEST_CASE("Search service filters recordings by audio format") {
    AudioCollection collection;
    SearchService service;

    collection.addAudioFile(
        AudioFile("F1", "song.mp3", AudioFormat::MP3)
    );
    collection.addAudioFile(
        AudioFile("F2", "song.flac", AudioFormat::FLAC)
    );

    collection.addRecording(
        AudioRecording("R1", "MP3 Song", 180, "", "", "", 0, "F1")
    );
    collection.addRecording(
        AudioRecording("R2", "FLAC Song", 180, "", "", "", 0, "F2")
    );
    collection.addRecording(
        AudioRecording("R3", "No File Song", 180)
    );

    SearchCriteria criteria;
    criteria.setFormat(AudioFormat::FLAC);

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R2"));
}

TEST_CASE("Search service filters favorite recordings") {
    AudioCollection collection;
    SearchService service;

    AudioRecording favorite("R1", "Favorite Song", 180);
    favorite.markFavorite();

    collection.addRecording(favorite);
    collection.addRecording(AudioRecording("R2", "Regular Song", 180));

    SearchCriteria criteria;
    criteria.setFavoritesOnly(true);

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R1"));
    REQUIRE_FALSE(result.containsRecording("R2"));
}

TEST_CASE("Search service filters recordings by duration range") {
    AudioCollection collection;
    SearchService service;

    collection.addRecording(AudioRecording("R1", "Short Song", 90));
    collection.addRecording(AudioRecording("R2", "Medium Song", 180));
    collection.addRecording(AudioRecording("R3", "Long Song", 300));

    SearchCriteria criteria;
    criteria.setDurationRange(120, 240);

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R2"));
}

TEST_CASE("Search service combines multiple filters") {
    AudioCollection collection;
    SearchService service;

    collection.addAudioFile(
        AudioFile("F1", "first.flac", AudioFormat::FLAC)
    );
    collection.addAudioFile(
        AudioFile("F2", "second.mp3", AudioFormat::MP3)
    );

    AudioRecording first(
        "R1", "Jazz One", 180, "", "", "", 0, "F1"
    );
    first.addArtist("A1");
    first.markFavorite();

    AudioRecording second(
        "R2", "Jazz Two", 180, "", "", "", 0, "F2"
    );
    second.addArtist("A1");
    second.markFavorite();

    collection.addRecording(first);
    collection.addRecording(second);

    SearchCriteria criteria;
    criteria.setTextQuery("jazz");
    criteria.setArtistId("A1");
    criteria.setFormat(AudioFormat::FLAC);
    criteria.setFavoritesOnly(true);
    criteria.setDurationRange(120, 240);

    const SearchResult result = service.search(collection, criteria);

    REQUIRE(result.getResultCount() == 1);
    REQUIRE(result.containsRecording("R1"));
    REQUIRE_FALSE(result.containsRecording("R2"));
}


// STATISTICS_SERVICE_TESTS

TEST_CASE("Statistics for an empty collection are zero") {
    AudioCollection collection;
    StatisticsService service;

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getRecordingCount() == 0);
    REQUIRE(stats.getArtistCount() == 0);
    REQUIRE(stats.getAlbumCount() == 0);
    REQUIRE(stats.getFavoriteCount() == 0);
    REQUIRE(stats.getArchivedCount() == 0);
    REQUIRE(stats.getTotalRecordingDuration() == 0);
    REQUIRE(stats.getTotalListeningSeconds() == 0);
    REQUIRE(stats.getRatingCount() == 0);
    REQUIRE(stats.getAverageRating() == 0.0);
}

TEST_CASE("Statistics count recordings, favorites and archived items") {
    AudioCollection collection;
    StatisticsService service;

    AudioRecording first("R001", "First Recording", 180);
    first.markFavorite();

    AudioRecording second("R002", "Second Recording", 240);
    second.archive();

    AudioRecording third("R003", "Third Recording", 60);

    collection.addRecording(first);
    collection.addRecording(second);
    collection.addRecording(third);

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getRecordingCount() == 3);
    REQUIRE(stats.getFavoriteCount() == 1);
    REQUIRE(stats.getArchivedCount() == 1);
    REQUIRE(stats.getTotalRecordingDuration() == 480);
}

TEST_CASE("Statistics calculate artist recording totals") {
    AudioCollection collection;
    StatisticsService service;

    collection.addArtist(Artist("A001", "Artist One"));
    collection.addArtist(Artist("A002", "Artist Two"));

    AudioRecording first("R001", "First", 120);
    first.addArtist("A001");
    first.addArtist("A002");

    AudioRecording second("R002", "Second", 180);
    second.addArtist("A001");

    collection.addRecording(first);
    collection.addRecording(second);

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getArtistStatistics().size() == 2);

    const auto& artists = stats.getArtistStatistics();

    REQUIRE(artists[0].getArtistId() == "A001");
    REQUIRE(artists[0].getRecordingCount() == 2);
    REQUIRE(artists[0].getTotalDuration() == 300);

    REQUIRE(artists[1].getArtistId() == "A002");
    REQUIRE(artists[1].getRecordingCount() == 1);
    REQUIRE(artists[1].getTotalDuration() == 120);
}

TEST_CASE("Statistics calculate genre recording totals") {
    AudioCollection collection;
    StatisticsService service;

    collection.addGenre(Genre("G001", "Rock"));
    collection.addGenre(Genre("G002", "Jazz"));

    AudioRecording first("R001", "First", 100);
    first.addGenre("G001");

    AudioRecording second("R002", "Second", 200);
    second.addGenre("G001");
    second.addGenre("G002");

    collection.addRecording(first);
    collection.addRecording(second);

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getGenreStatistics().size() == 2);

    const auto& genres = stats.getGenreStatistics();

    REQUIRE(genres[0].getGenreId() == "G001");
    REQUIRE(genres[0].getRecordingCount() == 2);
    REQUIRE(genres[0].getTotalDuration() == 300);

    REQUIRE(genres[1].getGenreId() == "G002");
    REQUIRE(genres[1].getRecordingCount() == 1);
    REQUIRE(genres[1].getTotalDuration() == 200);
}

TEST_CASE("Statistics calculate file counts and sizes by format") {
    AudioCollection collection;
    StatisticsService service;

    collection.addAudioFile(
        AudioFile("F001", "first.mp3", AudioFormat::MP3, 1000)
    );
    collection.addAudioFile(
        AudioFile("F002", "second.mp3", AudioFormat::MP3, 2000)
    );
    collection.addAudioFile(
        AudioFile("F003", "third.wav", AudioFormat::WAV, 3000)
    );

    AudioRecording first("R001", "First", 120);
    first.setFileId("F001");

    AudioRecording second("R002", "Second", 180);
    second.setFileId("F003");

    collection.addRecording(first);
    collection.addRecording(second);

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getFormatStatistics().size() == 8);

    const auto& formats = stats.getFormatStatistics();

    REQUIRE(formats[0].getFormat() == AudioFormat::MP3);
    REQUIRE(formats[0].getFileCount() == 2);
    REQUIRE(formats[0].getRecordingCount() == 1);
    REQUIRE(formats[0].getTotalFileSize() == 3000);

    REQUIRE(formats[1].getFormat() == AudioFormat::WAV);
    REQUIRE(formats[1].getFileCount() == 1);
    REQUIRE(formats[1].getRecordingCount() == 1);
    REQUIRE(formats[1].getTotalFileSize() == 3000);
}

TEST_CASE("Statistics calculate average rating and listening time") {
    AudioCollection collection;
    StatisticsService service;

    collection.addRecording(
        AudioRecording("R001", "First Recording", 180)
    );

    collection.addRating(Rating("RT001", "R001", 4));
    collection.addRating(Rating("RT002", "R001", 5));

    collection.getListeningHistory().addSession(
        ListeningSession("LS001", "R001", "2026-01-01T10:00:00", 120)
    );
    collection.getListeningHistory().addSession(
        ListeningSession("LS002", "R001", "2026-01-02T10:00:00", 90)
    );

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getRatingCount() == 2);
    REQUIRE(stats.getAverageRating() == 4.5);
    REQUIRE(stats.getTotalListeningSeconds() == 210);
}

TEST_CASE("Statistics include artists and genres without recordings") {
    AudioCollection collection;
    StatisticsService service;

    collection.addArtist(Artist("A001", "Unused Artist"));
    collection.addGenre(Genre("G001", "Unused Genre"));

    const CollectionStatistics stats =
        service.generateStatistics(collection);

    REQUIRE(stats.getArtistStatistics().size() == 1);
    REQUIRE(stats.getArtistStatistics()[0].getRecordingCount() == 0);
    REQUIRE(stats.getArtistStatistics()[0].getTotalDuration() == 0);

    REQUIRE(stats.getGenreStatistics().size() == 1);
    REQUIRE(stats.getGenreStatistics()[0].getRecordingCount() == 0);
    REQUIRE(stats.getGenreStatistics()[0].getTotalDuration() == 0);
}


// TEXT_FILE_SERIALIZER_TESTS

TEST_CASE("Serializer writes the collection format header") {
    AudioCollection collection;
    TextFileSerializer serializer;

    const std::string result = serializer.serialize(collection);

    REQUIRE(result.find("HEADER\tAUDIO_COLLECTION\t1") == 0);
    REQUIRE(result.find("SETTINGS\t") != std::string::npos);
}

TEST_CASE("Serializer preserves recording data and escapes special characters") {
    AudioCollection collection;
    TextFileSerializer serializer;

    collection.addRecording(
        AudioRecording("R001", "Song\tOne", 180, "",
                       "First line\nSecond line")
    );

    const std::string result = serializer.serialize(collection);

    REQUIRE(result.find("RECORDING\tR001\tSong%09One") !=
            std::string::npos);
    REQUIRE(result.find("First line%0ASecond line") !=
            std::string::npos);
}

TEST_CASE("Serializer includes nested album and playlist records") {
    AudioCollection collection;
    TextFileSerializer serializer;

    collection.addRecording(AudioRecording("R001", "Example Song", 200));

    Album album("AL001", "Example Album");
    album.addTrack(AlbumTrack("AT001", "R001", 1));
    collection.addAlbum(album);

    Playlist playlist("PL001", "Example Playlist");
    playlist.addEntry(PlaylistEntry("PE001", "R001", 1));
    collection.addPlaylist(playlist);

    const std::string result = serializer.serialize(collection);

    REQUIRE(result.find("ALBUM_TRACK\tAL001\tAT001\tR001") !=
            std::string::npos);
    REQUIRE(result.find("PLAYLIST_ENTRY\tPL001\tPE001\tR001") !=
            std::string::npos);
}


// TEXT_FILE_PARSER_TESTS

TEST_CASE("Parser reconstructs an empty collection") {
    AudioCollection original;
    TextFileSerializer serializer;
    TextFileParser parser;

    const AudioCollection restored = parser.parse(serializer.serialize(original));

    REQUIRE(restored.isEmpty());
    REQUIRE(restored.isValid());
}

TEST_CASE("Parser reconstructs recordings and escaped text") {
    AudioCollection original;
    TextFileSerializer serializer;
    TextFileParser parser;

    original.addRecording(
        AudioRecording("R001", "Song\tOne", 180, "",
                       "First line\nSecond line")
    );

    const AudioCollection restored = parser.parse(serializer.serialize(original));
    const AudioRecording* recording = restored.findRecording("R001");

    REQUIRE(recording != nullptr);
    REQUIRE(recording->getTitle() == "Song\tOne");
    REQUIRE(recording->getDescription() == "First line\nSecond line");
    REQUIRE(recording->getDuration() == 180);
}

TEST_CASE("Parser reconstructs collection relationships") {
    AudioCollection original;
    TextFileSerializer serializer;
    TextFileParser parser;

    original.addArtist(Artist("A001", "Example Artist"));
    original.addRecording(AudioRecording("R001", "Example Song", 200));

    AudioRecording* recording = original.findRecording("R001");
    REQUIRE(recording != nullptr);
    recording->addArtist("A001");

    Album album("AL001", "Example Album");
    album.addArtist("A001");
    album.addTrack(AlbumTrack("AT001", "R001", 1));
    original.addAlbum(album);

    Playlist playlist("PL001", "Example Playlist");
    playlist.addEntry(PlaylistEntry("PE001", "R001", 1, "First track"));
    original.addPlaylist(playlist);

    const AudioCollection restored = parser.parse(serializer.serialize(original));

    REQUIRE(restored.findRecording("R001")->getArtistIds().size() == 1);
    REQUIRE(restored.findAlbum("AL001")->getTracks().size() == 1);
    REQUIRE(restored.findPlaylist("PL001")->getEntries().size() == 1);
}

TEST_CASE("Parser rejects an unsupported file version") {
    TextFileParser parser;

    REQUIRE_THROWS_AS(
        parser.parse("HEADER\tAUDIO_COLLECTION\t99\n"),
        StorageException
    );
}

TEST_CASE("Parser rejects missing collection settings") {
    TextFileParser parser;

    REQUIRE_THROWS_AS(
        parser.parse("HEADER\tAUDIO_COLLECTION\t1\n"),
        StorageException
    );
}

TEST_CASE("Parser rejects malformed records") {
    TextFileParser parser;

    REQUIRE_THROWS_AS(
        parser.parse(
            "HEADER\tAUDIO_COLLECTION\t1\n"
            "SETTINGS\tLibrary\tfile.acdb\t0\t5\t1\t0\n"
            "RECORDING\tR001\n"
        ),
        StorageException
    );
}


// TEXT_FILE_STORAGE_TESTS

namespace {

std::filesystem::path storageTestPath(const std::string& name) {
    return std::filesystem::temp_directory_path() / name;
}

void cleanStorageTestFiles(const std::filesystem::path& path) {
    std::error_code error;
    std::filesystem::remove(path, error);

    std::filesystem::path temporary = path;
    temporary += ".tmp";
    std::filesystem::remove(temporary, error);

    std::filesystem::path backup = path;
    backup += ".bak";
    std::filesystem::remove(backup, error);
}

}

TEST_CASE("Storage saves and loads an audio collection") {
    const auto path = storageTestPath("audio_collection_round_trip.acdb");
    cleanStorageTestFiles(path);

    AudioCollection original;
    original.addRecording(
        AudioRecording("R001", "Storage Test Song", 180)
    );

    TextFileStorage storage;
    storage.save(original, path);

    AudioCollection restored;
    storage.load(restored, path);

    REQUIRE(restored.getRecordingCount() == 1);
    REQUIRE(restored.findRecording("R001") != nullptr);
    REQUIRE(
        restored.findRecording("R001")->getTitle() == "Storage Test Song"
    );

    cleanStorageTestFiles(path);
}

TEST_CASE("Storage can overwrite an existing collection file") {
    const auto path = storageTestPath("audio_collection_overwrite.acdb");
    cleanStorageTestFiles(path);

    TextFileStorage storage;

    AudioCollection first;
    first.addRecording(AudioRecording("R001", "First Song", 120));
    storage.save(first, path);

    AudioCollection second;
    second.addRecording(AudioRecording("R002", "Second Song", 200));
    storage.save(second, path);

    AudioCollection restored;
    storage.load(restored, path);

    REQUIRE(restored.getRecordingCount() == 1);
    REQUIRE(restored.findRecording("R001") == nullptr);
    REQUIRE(restored.findRecording("R002") != nullptr);
    REQUIRE(restored.findRecording("R002")->getTitle() == "Second Song");

    cleanStorageTestFiles(path);
}

TEST_CASE("Storage rejects loading a missing file") {
    const auto path = storageTestPath("audio_collection_missing.acdb");
    cleanStorageTestFiles(path);

    AudioCollection collection;
    TextFileStorage storage;

    REQUIRE_THROWS_AS(storage.load(collection, path), StorageException);
}

TEST_CASE("Storage preserves the collection when loading malformed data") {
    const auto path = storageTestPath("audio_collection_malformed.acdb");
    cleanStorageTestFiles(path);

    {
        std::ofstream output(path);
        REQUIRE(static_cast<bool>(output));
        output << "INVALID_STORAGE_CONTENT\n";
    }

    AudioCollection collection;
    collection.addRecording(
        AudioRecording("R001", "Existing Song", 150)
    );

    TextFileStorage storage;

    REQUIRE_THROWS_AS(storage.load(collection, path), StorageException);
    REQUIRE(collection.getRecordingCount() == 1);
    REQUIRE(collection.findRecording("R001") != nullptr);
    REQUIRE(
        collection.findRecording("R001")->getTitle() == "Existing Song"
    );

    cleanStorageTestFiles(path);
}

TEST_CASE("Storage rejects saving to an unavailable directory") {
    const auto path = storageTestPath(
        "audio_collection_missing_directory"
    ) / "collection.acdb";

    cleanStorageTestFiles(path);

    AudioCollection collection;
    collection.addRecording(
        AudioRecording("R001", "Unsaved Song", 100)
    );

    TextFileStorage storage;

    REQUIRE_THROWS_AS(storage.save(collection, path), StorageException);
}



// BACKUP_SERVICE_TESTS

#include <chrono>
#include <filesystem>
#include <thread>

namespace {

std::filesystem::path backupTestDirectory() {
    const auto timestamp =
        std::chrono::high_resolution_clock::now()
            .time_since_epoch()
            .count();

    return std::filesystem::temp_directory_path() /
        ("audio_collection_backup_test_" + std::to_string(timestamp));
}

}

TEST_CASE("Backup service creates a backup") {
    const auto directory = backupTestDirectory();
    AudioCollection collection;
    BackupService service;

    const BackupRecord record = service.createBackup(collection, directory);

    REQUIRE(record.isValid());
    REQUIRE(record.isSuccessful());
    REQUIRE(std::filesystem::is_regular_file(record.getBackupPath()));
    REQUIRE(DateTimeUtility::validateDateTime(record.getCreatedAt()));

    std::filesystem::remove_all(directory);
}

TEST_CASE("Backup service can list created backups") {
    const auto directory = backupTestDirectory();
    AudioCollection collection;
    BackupService service;

    service.createBackup(collection, directory);
    service.createBackup(collection, directory);

    const auto backups = service.listBackups(directory);

    REQUIRE(backups.size() == 2);

    std::filesystem::remove_all(directory);
}

TEST_CASE("Backup service restores a previous collection") {
    const auto directory = backupTestDirectory();
    AudioCollection collection;
    collection.addArtist(Artist("artist-1", "Original Artist"));

    BackupService service;
    const BackupRecord backup = service.createBackup(collection, directory);

    collection.removeArtist("artist-1");
    REQUIRE(collection.getArtistCount() == 0);

    const BackupRecord restored =
        service.restoreBackup(collection, backup.getBackupPath());

    REQUIRE(restored.isRestored());
    REQUIRE(collection.getArtistCount() == 1);
    REQUIRE(collection.findArtist("artist-1") != nullptr);

    std::filesystem::remove_all(directory);
}

TEST_CASE("Backup service enforces the configured retention limit") {
    const auto directory = backupTestDirectory();
    AudioCollection collection;
    collection.getLibrarySettings().updateMaximumBackupCount(1);

    BackupService service;
    service.createBackup(collection, directory);
    service.createBackup(collection, directory);

    const auto backups = service.listBackups(directory);

    REQUIRE(backups.size() == 1);

    std::filesystem::remove_all(directory);
}

TEST_CASE("Backup service rejects restoring a missing backup") {
    AudioCollection collection;
    BackupService service;

    REQUIRE_THROWS_AS(
        service.restoreBackup(
            collection,
            std::filesystem::temp_directory_path() /
                "audio_collection_missing_backup.acdb"
        ),
        StorageException
    );
}

TEST_CASE("Backup service rejects a zero retention limit") {
    BackupService service;

    REQUIRE_THROWS_AS(
        service.enforceRetention(backupTestDirectory(), 0),
        StorageException
    );
}

TEST_CASE("Backup record identifies successful and restored backups") {
    const auto path =
        std::filesystem::temp_directory_path() / "test_backup.acdb";

    BackupRecord record(
        "BKP-001",
        path,
        "2026-11-30T10:00:00"
    );

    REQUIRE(record.isValid());
    REQUIRE(record.isSuccessful());
    REQUIRE_FALSE(record.isRestored());

    record.markRestored();

    REQUIRE(record.isRestored());
    REQUIRE_FALSE(record.isSuccessful());
}


// IMPORT_EXPORT_SERVICE_TESTS

#include <chrono>
#include <filesystem>

namespace {
std::filesystem::path importExportTestDirectory() {
    const auto stamp =
        std::chrono::high_resolution_clock::now()
            .time_since_epoch().count();

    auto directory = std::filesystem::temp_directory_path()
        / ("audio_import_export_" + std::to_string(stamp));

    std::filesystem::create_directories(directory);
    return directory;
}
}

TEST_CASE("Import service merges recordings into an existing collection") {
    const auto directory = importExportTestDirectory();
    const auto file = directory / "source.acdb";

    AudioCollection source;
    source.addRecording(AudioRecording("import-song", "Imported Song", 180));
    TextFileStorage().save(source, file);

    AudioCollection destination;
    destination.addArtist(Artist("existing-artist", "Existing Artist"));

    const auto report = ImportService().importFromFile(destination, file);

    REQUIRE(report.isSuccessful());
    REQUIRE(report.getImportedEntityCount() == 1);
    REQUIRE(destination.getRecordingCount() == 1);
    REQUIRE(destination.getArtistCount() == 1);
    REQUIRE(destination.findRecording("import-song") != nullptr);
    REQUIRE(destination.findArtist("existing-artist") != nullptr);

    std::filesystem::remove_all(directory);
}

TEST_CASE("Import service preserves the destination when an ID conflicts") {
    const auto directory = importExportTestDirectory();
    const auto file = directory / "conflict.acdb";

    AudioCollection source;
    source.addRecording(AudioRecording("same-id", "Imported Song", 180));
    TextFileStorage().save(source, file);

    AudioCollection destination;
    destination.addRecording(AudioRecording("same-id", "Original Song", 200));

    REQUIRE_THROWS_AS(
        ImportService().importFromFile(destination, file),
        ImportException
    );

    REQUIRE(destination.getRecordingCount() == 1);
    REQUIRE(destination.findRecording("same-id")->getTitle() == "Original Song");

    std::filesystem::remove_all(directory);
}

TEST_CASE("Import service rejects an empty source path") {
    AudioCollection collection;

    REQUIRE_THROWS_AS(
        ImportService().importFromFile(collection, {}),
        ImportException
    );
    REQUIRE(collection.isEmpty());
}

TEST_CASE("Import service rejects a missing source file") {
    AudioCollection collection;
    const auto missing = importExportTestDirectory() / "missing.acdb";

    REQUIRE_THROWS_AS(
        ImportService().importFromFile(collection, missing),
        ImportException
    );
    REQUIRE(collection.isEmpty());
}

TEST_CASE("Export service writes a collection that can be loaded again") {
    const auto directory = importExportTestDirectory();
    const auto file = directory / "exported.acdb";

    AudioCollection original;
    original.addRecording(AudioRecording("export-song", "Exported Song", 240));
    original.addArtist(Artist("export-artist", "Export Artist"));

    const auto report = ExportService().exportToFile(original, file);

    REQUIRE(report.isSuccessful());
    REQUIRE(report.getExportedEntityCount() == 2);
    REQUIRE(std::filesystem::exists(file));

    AudioCollection restored;
    TextFileStorage().load(restored, file);

    REQUIRE(restored.getRecordingCount() == 1);
    REQUIRE(restored.getArtistCount() == 1);
    REQUIRE(restored.findRecording("export-song") != nullptr);

    std::filesystem::remove_all(directory);
}

TEST_CASE("Export service rejects an empty destination path") {
    AudioCollection collection;

    REQUIRE_THROWS_AS(
        ExportService().exportToFile(collection, {}),
        ExportException
    );
}

TEST_CASE("Export report exposes its destination and entity count") {
    ExportReport report("collection.acdb", 12);

    REQUIRE(report.getDestinationFile() == "collection.acdb");
    REQUIRE(report.getExportedEntityCount() == 12);
    REQUIRE(report.isSuccessful());
}

TEST_CASE("Import report exposes its source and entity count") {
    ImportReport report("source.acdb", 7);

    REQUIRE(report.getSourceFile() == "source.acdb");
    REQUIRE(report.getImportedEntityCount() == 7);
    REQUIRE(report.isSuccessful());
}


// DUPLICATE_DETECTION_TESTS

TEST_CASE("Duplicate match stores its information") {
    DuplicateMatch match(
        "recording-1",
        "recording-2",
        100,
        {"Matching title and artist."}
    );

    REQUIRE(match.getFirstRecordingId() == "recording-1");
    REQUIRE(match.getSecondRecordingId() == "recording-2");
    REQUIRE(match.getSimilarityScore() == 100);
    REQUIRE(match.isHighConfidence());
    REQUIRE(match.isValid());
    REQUIRE(match.getReasons().size() == 1);
}

TEST_CASE("Duplicate match identifies lower confidence results") {
    DuplicateMatch match(
        "recording-1",
        "recording-2",
        75,
        {"Matching title; artist match not found."}
    );

    REQUIRE_FALSE(match.isHighConfidence());
    REQUIRE(match.isValid());
}

TEST_CASE("Duplicate match rejects invalid information") {
    REQUIRE_THROWS_AS(
        DuplicateMatch("", "recording-2", 100, {"Reason"}),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        DuplicateMatch(
            "recording-1",
            "recording-1",
            100,
            {"Reason"}
        ),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        DuplicateMatch(
            "recording-1",
            "recording-2",
            101,
            {"Reason"}
        ),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        DuplicateMatch("recording-1", "recording-2", 80, {}),
        std::invalid_argument
    );
}

TEST_CASE("Duplicate detection finds matching titles and artists") {
    AudioCollection collection;
    collection.addArtist(Artist("artist-1", "The Example Artist"));

    AudioRecording first("recording-1", "Midnight, Rain!", 180);
    AudioRecording second("recording-2", "MIDNIGHT RAIN", 200);

    first.addArtist("artist-1");
    second.addArtist("artist-1");

    collection.addRecording(first);
    collection.addRecording(second);

    const auto matches =
        DuplicateDetectionService().findDuplicates(collection);

    REQUIRE(matches.size() == 1);
    REQUIRE(matches[0].getFirstRecordingId() == "recording-1");
    REQUIRE(matches[0].getSecondRecordingId() == "recording-2");
    REQUIRE(matches[0].getSimilarityScore() == 100);
    REQUIRE(matches[0].isHighConfidence());
}

TEST_CASE("Duplicate detection reports title matches without artist matches") {
    AudioCollection collection;
    collection.addArtist(Artist("artist-1", "First Artist"));
    collection.addArtist(Artist("artist-2", "Second Artist"));

    AudioRecording first("recording-1", "Summer Lights", 180);
    AudioRecording second("recording-2", "Summer Lights", 190);

    first.addArtist("artist-1");
    second.addArtist("artist-2");

    collection.addRecording(first);
    collection.addRecording(second);

    const auto matches =
        DuplicateDetectionService().findDuplicates(collection);

    REQUIRE(matches.size() == 1);
    REQUIRE(matches[0].getSimilarityScore() == 75);
    REQUIRE_FALSE(matches[0].isHighConfidence());
}

TEST_CASE("Duplicate detection ignores recordings with different titles") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("recording-1", "First Song", 180)
    );
    collection.addRecording(
        AudioRecording("recording-2", "Second Song", 180)
    );

    const auto matches =
        DuplicateDetectionService().findDuplicates(collection);

    REQUIRE(matches.empty());
}

TEST_CASE("Duplicate detection can search for one recording") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("recording-1", "Same Song", 180)
    );
    collection.addRecording(
        AudioRecording("recording-2", "Same Song", 190)
    );
    collection.addRecording(
        AudioRecording("recording-3", "Different Song", 200)
    );

    const auto matches =
        DuplicateDetectionService().findDuplicatesFor(
            collection,
            "recording-1"
        );

    REQUIRE(matches.size() == 1);
    REQUIRE(matches[0].getFirstRecordingId() == "recording-1");
    REQUIRE(matches[0].getSecondRecordingId() == "recording-2");
}

TEST_CASE("Duplicate detection returns no results for a missing recording") {
    AudioCollection collection;
    collection.addRecording(
        AudioRecording("recording-1", "Example Song", 180)
    );

    const auto matches =
        DuplicateDetectionService().findDuplicatesFor(
            collection,
            "missing-recording"
        );

    REQUIRE(matches.empty());
}

TEST_CASE("Duplicate detection does not modify the collection") {
    AudioCollection collection;

    collection.addRecording(
        AudioRecording("recording-1", "Same Song", 180)
    );
    collection.addRecording(
        AudioRecording("recording-2", "Same Song", 190)
    );

    const std::size_t originalCount = collection.getRecordings().size();

    DuplicateDetectionService().findDuplicates(collection);

    REQUIRE(collection.getRecordings().size() == originalCount);
}


TEST_CASE("Collection service adds and finds recordings") {
    AudioCollection collection;
    CollectionService service;
    const AudioRecording recording("REC001", "Example recording", 180);

    service.addRecording(collection, recording);

    REQUIRE(service.getRecordingCount(collection) == 1);
    REQUIRE(service.findRecording(collection, "REC001") != nullptr);
    REQUIRE(service.findRecording(collection, "REC001")->getTitle()
            == "Example recording");
    REQUIRE(service.getAllRecordings(collection).size() == 1);
}

TEST_CASE("Collection service rejects duplicate recording IDs") {
    AudioCollection collection;
    CollectionService service;
    const AudioRecording first("REC001", "First recording", 180);
    const AudioRecording duplicate("REC001", "Another title", 200);

    service.addRecording(collection, first);

    REQUIRE_THROWS_AS(
        service.addRecording(collection, duplicate),
        DuplicateRecordingException
    );
    REQUIRE(service.getRecordingCount(collection) == 1);
}

TEST_CASE("Collection service manages recording favorites") {
    AudioCollection collection;
    CollectionService service;

    service.addRecording(
        collection,
        AudioRecording("REC001", "Example recording", 180)
    );

    service.markFavorite(collection, "REC001");
    REQUIRE(collection.findRecording("REC001")->isFavorite());

    service.removeFavorite(collection, "REC001");
    REQUIRE_FALSE(collection.findRecording("REC001")->isFavorite());
}

TEST_CASE("Collection service archives and restores recordings") {
    AudioCollection collection;
    CollectionService service;

    service.addRecording(
        collection,
        AudioRecording("REC001", "Example recording", 180)
    );

    service.archiveRecording(collection, "REC001");
    REQUIRE(collection.findRecording("REC001")->isArchived());

    service.restoreRecording(collection, "REC001");
    REQUIRE_FALSE(collection.findRecording("REC001")->isArchived());
}

TEST_CASE("Collection service removes an unreferenced recording") {
    AudioCollection collection;
    CollectionService service;

    service.addRecording(
        collection,
        AudioRecording("REC001", "Example recording", 180)
    );

    service.removeRecording(collection, "REC001");

    REQUIRE(service.getRecordingCount(collection) == 0);
    REQUIRE(service.findRecording(collection, "REC001") == nullptr);
}

TEST_CASE("Collection service reports missing recordings") {
    AudioCollection collection;
    CollectionService service;

    REQUIRE_THROWS_AS(
        service.removeRecording(collection, "REC404"),
        RecordingNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.markFavorite(collection, "REC404"),
        RecordingNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.removeFavorite(collection, "REC404"),
        RecordingNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.archiveRecording(collection, "REC404"),
        RecordingNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.restoreRecording(collection, "REC404"),
        RecordingNotFoundException
    );
}

TEST_CASE("Collection service validates the collection") {
    AudioCollection collection;
    CollectionService service;

    service.addRecording(
        collection,
        AudioRecording("REC001", "Example recording", 180)
    );

    REQUIRE(service.validateCollection(collection).isValid());
}


TEST_CASE("ArtistService adds and finds artists") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "Example Artist"));

    REQUIRE(service.getArtistCount(collection) == 1);
    REQUIRE(service.findArtist(collection, "ART001") != nullptr);
    REQUIRE(service.findArtist(collection, "ART001")->getName()
            == "Example Artist");
    REQUIRE(service.findArtist(collection, "MISSING") == nullptr);
}

TEST_CASE("ArtistService rejects duplicate artist IDs") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "First Artist"));

    REQUIRE_THROWS_AS(
        service.addArtist(collection, Artist("ART001", "Second Artist")),
        AudioCollectionException
    );
    REQUIRE(service.getArtistCount(collection) == 1);
}

TEST_CASE("ArtistService removes an unreferenced artist") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "Example Artist"));
    service.removeArtist(collection, "ART001");

    REQUIRE(service.getArtistCount(collection) == 0);
    REQUIRE(service.findArtist(collection, "ART001") == nullptr);
}

TEST_CASE("ArtistService prevents removing a referenced artist") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "Example Artist"));

    AudioRecording recording("REC001", "Example Recording", 180);
    recording.addArtist("ART001");
    collection.addRecording(recording);

    REQUIRE_THROWS_AS(
        service.removeArtist(collection, "ART001"),
        AudioCollectionException
    );
    REQUIRE(service.findArtist(collection, "ART001") != nullptr);
}

TEST_CASE("ArtistService reports missing artists") {
    AudioCollection collection;
    ArtistService service;

    REQUIRE_THROWS_AS(
        service.removeArtist(collection, "MISSING"),
        ArtistNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.activateArtist(collection, "MISSING"),
        ArtistNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.deactivateArtist(collection, "MISSING"),
        ArtistNotFoundException
    );
}

TEST_CASE("ArtistService updates artist information") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "Original Name"));

    service.updateName(collection, "ART001", "Updated Name");
    service.updateBiography(collection, "ART001", "New biography");
    service.updateCountry(collection, "ART001", "Canada");
    service.updateBirthDate(collection, "ART001", "1990-05-12");
    service.updateWebsite(collection, "ART001", "https://artist.example");

    const Artist* artist = service.findArtist(collection, "ART001");

    REQUIRE(artist != nullptr);
    REQUIRE(artist->getName() == "Updated Name");
    REQUIRE(artist->getBiography() == "New biography");
    REQUIRE(artist->getCountry() == "Canada");
    REQUIRE(artist->getBirthDate() == "1990-05-12");
    REQUIRE(artist->getWebsite() == "https://artist.example");
}

TEST_CASE("ArtistService manages artist activation") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "First Artist"));
    service.addArtist(collection, Artist("ART002", "Second Artist"));
    service.deactivateArtist(collection, "ART002");

    REQUIRE(service.getActiveArtists(collection).size() == 1);
    REQUIRE(service.getActiveArtists(collection)[0].getArtistId()
            == "ART001");

    service.activateArtist(collection, "ART002");

    REQUIRE(service.getActiveArtists(collection).size() == 2);
}

TEST_CASE("ArtistService returns all artists") {
    AudioCollection collection;
    ArtistService service;

    service.addArtist(collection, Artist("ART001", "First Artist"));
    service.addArtist(collection, Artist("ART002", "Second Artist"));

    REQUIRE(service.getAllArtists(collection).size() == 2);
    REQUIRE(service.getArtistCount(collection) == 2);
}


TEST_CASE("AlbumService adds and finds albums") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "Example Album"));

    REQUIRE(service.getAlbumCount(collection) == 1);
    REQUIRE(service.findAlbum(collection, "ALB001") != nullptr);
    REQUIRE(service.findAlbum(collection, "ALB001")->getTitle()
            == "Example Album");
    REQUIRE(service.findAlbum(collection, "MISSING") == nullptr);
}

TEST_CASE("AlbumService rejects duplicate album IDs") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "First Album"));

    REQUIRE_THROWS_AS(
        service.addAlbum(collection, Album("ALB001", "Second Album")),
        AudioCollectionException
    );
    REQUIRE(service.getAlbumCount(collection) == 1);
}

TEST_CASE("AlbumService removes an unreferenced album") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "Example Album"));
    service.removeAlbum(collection, "ALB001");

    REQUIRE(service.getAlbumCount(collection) == 0);
    REQUIRE(service.findAlbum(collection, "ALB001") == nullptr);
}

TEST_CASE("AlbumService reports a missing album") {
    AudioCollection collection;
    AlbumService service;

    REQUIRE_THROWS_AS(
        service.removeAlbum(collection, "MISSING"),
        AlbumNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.updateTitle(collection, "MISSING", "New Title"),
        AlbumNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.findTrack(collection, "MISSING", "ATR001"),
        AlbumNotFoundException
    );
}

TEST_CASE("AlbumService updates album information") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "Original Album"));

    service.updateTitle(collection, "ALB001", "Updated Album");
    service.updateReleaseDate(collection, "ALB001", "2025-04-10");
    service.updateDescription(collection, "ALB001", "New description");
    service.updateRecordLabel(collection, "ALB001", "Example Records");

    const Album* album = service.findAlbum(collection, "ALB001");

    REQUIRE(album->getTitle() == "Updated Album");
    REQUIRE(album->getReleaseDate() == "2025-04-10");
    REQUIRE(album->getDescription() == "New description");
    REQUIRE(album->getRecordLabel() == "Example Records");
}

TEST_CASE("AlbumService manages album artist relationships") {
    AudioCollection collection;
    AlbumService service;

    collection.addArtist(Artist("ART001", "Example Artist"));
    service.addAlbum(collection, Album("ALB001", "Example Album"));

    service.addArtist(collection, "ALB001", "ART001");

    REQUIRE(service.findAlbum(collection, "ALB001")->hasArtist("ART001"));

    service.removeArtist(collection, "ALB001", "ART001");

    REQUIRE_FALSE(
        service.findAlbum(collection, "ALB001")->hasArtist("ART001")
    );
}

TEST_CASE("AlbumService rejects missing artists") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "Example Album"));

    REQUIRE_THROWS_AS(
        service.addArtist(collection, "ALB001", "MISSING"),
        ArtistNotFoundException
    );
}

TEST_CASE("AlbumService manages album tracks") {
    AudioCollection collection;
    AlbumService service;

    collection.addRecording(AudioRecording("REC001", "First Track", 180));
    collection.addRecording(AudioRecording("REC002", "Second Track", 200));
    service.addAlbum(collection, Album("ALB001", "Example Album"));

    service.addTrack(
        collection, "ALB001", AlbumTrack("ATR001", "REC001", 1)
    );
    service.addTrack(
        collection, "ALB001", AlbumTrack("ATR002", "REC002", 2)
    );

    const Album* album = service.findAlbum(collection, "ALB001");

    REQUIRE(album->getTrackCount() == 2);
    REQUIRE(service.findTrack(collection, "ALB001", "ATR001") != nullptr);
    REQUIRE(service.findTrack(collection, "ALB001", "ATR003") == nullptr);
}

TEST_CASE("AlbumService rejects tracks with missing recordings") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "Example Album"));

    REQUIRE_THROWS_AS(
        service.addTrack(
            collection, "ALB001", AlbumTrack("ATR001", "MISSING", 1)
        ),
        RecordingNotFoundException
    );
}

TEST_CASE("AlbumService updates and removes tracks") {
    AudioCollection collection;
    AlbumService service;

    collection.addRecording(AudioRecording("REC001", "First Track", 180));
    service.addAlbum(collection, Album("ALB001", "Example Album"));
    service.addTrack(
        collection, "ALB001", AlbumTrack("ATR001", "REC001", 1)
    );

    service.updateTrackPosition(collection, "ALB001", "ATR001", 2, 4);

    const AlbumTrack* track =
        service.findTrack(collection, "ALB001", "ATR001");

    REQUIRE(track != nullptr);
    REQUIRE(track->getDiscNumber() == 2);
    REQUIRE(track->getTrackNumber() == 4);

    service.removeTrack(collection, "ALB001", "ATR001");

    REQUIRE(service.findTrack(collection, "ALB001", "ATR001") == nullptr);
    REQUIRE(service.findAlbum(collection, "ALB001")->getTrackCount() == 0);
}

TEST_CASE("AlbumService returns all albums") {
    AudioCollection collection;
    AlbumService service;

    service.addAlbum(collection, Album("ALB001", "First Album"));
    service.addAlbum(collection, Album("ALB002", "Second Album"));

    REQUIRE(service.getAllAlbums(collection).size() == 2);
    REQUIRE(service.getAlbumCount(collection) == 2);
}

#include "Playlist.h"
#include "PlaylistEntry.h"
#include "PlaylistService.h"

TEST_CASE("PlaylistService adds and finds playlists") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));

    REQUIRE(service.getPlaylistCount(collection) == 1);
    REQUIRE(service.findPlaylist(collection, "PLY001") != nullptr);
    REQUIRE(service.findPlaylist(collection, "PLY001")->getName()
            == "Favourites");
    REQUIRE(service.findPlaylist(collection, "MISSING") == nullptr);
}

TEST_CASE("PlaylistService rejects duplicate playlist IDs") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "First"));

    REQUIRE_THROWS_AS(
        service.addPlaylist(collection, Playlist("PLY001", "Second")),
        AudioCollectionException
    );
    REQUIRE(service.getPlaylistCount(collection) == 1);
}

TEST_CASE("PlaylistService removes playlists") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));
    service.removePlaylist(collection, "PLY001");

    REQUIRE(service.getPlaylistCount(collection) == 0);
    REQUIRE(service.findPlaylist(collection, "PLY001") == nullptr);
}

TEST_CASE("PlaylistService reports missing playlists") {
    AudioCollection collection;
    PlaylistService service;

    REQUIRE_THROWS_AS(
        service.removePlaylist(collection, "MISSING"),
        PlaylistNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.updateName(collection, "MISSING", "New name"),
        PlaylistNotFoundException
    );
    REQUIRE_THROWS_AS(
        service.findEntry(collection, "MISSING", "ENT001"),
        PlaylistNotFoundException
    );
}

TEST_CASE("PlaylistService updates playlist information") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "Old name"));

    service.updateName(collection, "PLY001", "New name");
    service.updateDescription(
        collection, "PLY001", "A collection of favourite recordings"
    );

    const Playlist* playlist = service.findPlaylist(collection, "PLY001");

    REQUIRE(playlist->getName() == "New name");
    REQUIRE(playlist->getDescription()
            == "A collection of favourite recordings");
}

TEST_CASE("PlaylistService adds and finds entries") {
    AudioCollection collection;
    PlaylistService service;

    collection.addRecording(AudioRecording("REC001", "First recording", 180));
    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));

    service.addEntry(
        collection,
        "PLY001",
        PlaylistEntry("ENT001", "REC001", 1, "My favourite")
    );

    const Playlist* playlist = service.findPlaylist(collection, "PLY001");
    const PlaylistEntry* entry =
        service.findEntry(collection, "PLY001", "ENT001");

    REQUIRE(playlist->getEntryCount() == 1);
    REQUIRE(entry != nullptr);
    REQUIRE(entry->getRecordingId() == "REC001");
    REQUIRE(entry->getNote() == "My favourite");
    REQUIRE(service.findEntry(collection, "PLY001", "MISSING") == nullptr);
}

TEST_CASE("PlaylistService rejects entries with missing recordings") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));

    REQUIRE_THROWS_AS(
        service.addEntry(
            collection,
            "PLY001",
            PlaylistEntry("ENT001", "MISSING", 1)
        ),
        RecordingNotFoundException
    );

    REQUIRE(service.findPlaylist(collection, "PLY001")->getEntryCount() == 0);
}

TEST_CASE("PlaylistService moves and removes entries") {
    AudioCollection collection;
    PlaylistService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    collection.addRecording(AudioRecording("REC002", "Second", 200));

    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));
    service.addEntry(
        collection, "PLY001", PlaylistEntry("ENT001", "REC001", 1)
    );
    service.addEntry(
        collection, "PLY001", PlaylistEntry("ENT002", "REC002", 2)
    );

    service.moveEntry(collection, "PLY001", "ENT002", 1);

    REQUIRE(
        service.findEntry(collection, "PLY001", "ENT002")->getPosition() == 1
    );
    REQUIRE(
        service.findEntry(collection, "PLY001", "ENT001")->getPosition() == 2
    );

    service.removeEntry(collection, "PLY001", "ENT002");

    REQUIRE(service.findEntry(collection, "PLY001", "ENT002") == nullptr);
    REQUIRE(service.findPlaylist(collection, "PLY001")->getEntryCount() == 1);
}

TEST_CASE("PlaylistService rejects entries for missing playlists") {
    AudioCollection collection;
    PlaylistService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));

    REQUIRE_THROWS_AS(
        service.addEntry(
            collection,
            "MISSING",
            PlaylistEntry("ENT001", "REC001", 1)
        ),
        PlaylistNotFoundException
    );
}

TEST_CASE("PlaylistService activates and deactivates playlists") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "Favourites"));

    service.deactivatePlaylist(collection, "PLY001");
    REQUIRE_FALSE(service.findPlaylist(collection, "PLY001")->isActive());

    service.activatePlaylist(collection, "PLY001");
    REQUIRE(service.findPlaylist(collection, "PLY001")->isActive());
}

TEST_CASE("PlaylistService returns all playlists") {
    AudioCollection collection;
    PlaylistService service;

    service.addPlaylist(collection, Playlist("PLY001", "First"));
    service.addPlaylist(collection, Playlist("PLY002", "Second"));

    REQUIRE(service.getAllPlaylists(collection).size() == 2);
    REQUIRE(service.getPlaylistCount(collection) == 2);
}

#include "GenreService.h"
#include "TagService.h"
#include "CollectionGroupService.h"
#include "ListeningHistoryService.h"

TEST_CASE("GenreService adds and finds genres") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Rock"));

    REQUIRE(service.getGenreCount(collection) == 1);
    REQUIRE(service.findGenre(collection, "GEN001") != nullptr);
    REQUIRE(service.findGenre(collection, "GEN001")->getName() == "Rock");
    REQUIRE(service.findGenre(collection, "MISSING") == nullptr);
}

TEST_CASE("GenreService rejects duplicate genres") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Rock"));

    REQUIRE_THROWS_AS(
        service.addGenre(collection, Genre("GEN001", "Jazz")),
        AudioCollectionException
    );
    REQUIRE(service.getGenreCount(collection) == 1);
}

TEST_CASE("GenreService manages parent genres") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Music"));
    service.addGenre(collection, Genre("GEN002", "Rock"));

    service.setParentGenre(collection, "GEN002", "GEN001");

    REQUIRE(service.findGenre(collection, "GEN002")->hasParentGenre());
    REQUIRE(
        service.findGenre(collection, "GEN002")->getParentGenreId()
        == "GEN001"
    );

    service.removeParentGenre(collection, "GEN002");

    REQUIRE_FALSE(service.findGenre(collection, "GEN002")->hasParentGenre());
}

TEST_CASE("GenreService rejects missing parent genres and cycles") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Music"));
    service.addGenre(collection, Genre("GEN002", "Rock"));

    REQUIRE_THROWS_AS(
        service.setParentGenre(collection, "GEN002", "MISSING"),
        AudioCollectionException
    );

    service.setParentGenre(collection, "GEN002", "GEN001");

    REQUIRE_THROWS_AS(
        service.setParentGenre(collection, "GEN001", "GEN002"),
        AudioCollectionException
    );

    REQUIRE(
        service.findGenre(collection, "GEN001")->getParentGenreId().empty()
    );
}

TEST_CASE("GenreService updates and activates genres") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Rock"));

    service.updateName(collection, "GEN001", "Alternative Rock");
    service.updateDescription(collection, "GEN001", "Guitar-based music");
    service.deactivateGenre(collection, "GEN001");

    REQUIRE(service.findGenre(collection, "GEN001")->getName()
            == "Alternative Rock");
    REQUIRE(service.findGenre(collection, "GEN001")->getDescription()
            == "Guitar-based music");
    REQUIRE_FALSE(service.findGenre(collection, "GEN001")->isActive());

    service.activateGenre(collection, "GEN001");

    REQUIRE(service.findGenre(collection, "GEN001")->isActive());
}

TEST_CASE("GenreService prevents removing referenced genres") {
    AudioCollection collection;
    GenreService service;

    collection.addGenre(Genre("GEN001", "Rock"));
    collection.addRecording(AudioRecording("REC001", "Song", 180));
    collection.findRecording("REC001")->addGenre("GEN001");

    REQUIRE_THROWS_AS(
        service.removeGenre(collection, "GEN001"),
        AudioCollectionException
    );

    REQUIRE(service.findGenre(collection, "GEN001") != nullptr);
}

TEST_CASE("GenreService removes unreferenced genres") {
    AudioCollection collection;
    GenreService service;

    service.addGenre(collection, Genre("GEN001", "Rock"));
    service.removeGenre(collection, "GEN001");

    REQUIRE(service.getGenreCount(collection) == 0);
    REQUIRE(service.findGenre(collection, "GEN001") == nullptr);
}

TEST_CASE("TagService adds and finds tags") {
    AudioCollection collection;
    TagService service;

    service.addTag(collection, Tag("TAG001", "Relaxing"));

    REQUIRE(service.getTagCount(collection) == 1);
    REQUIRE(service.findTag(collection, "TAG001") != nullptr);
    REQUIRE(service.findTag(collection, "TAG001")->getName() == "Relaxing");
    REQUIRE(service.findTag(collection, "MISSING") == nullptr);
}

TEST_CASE("TagService rejects duplicate tags") {
    AudioCollection collection;
    TagService service;

    service.addTag(collection, Tag("TAG001", "Relaxing"));

    REQUIRE_THROWS_AS(
        service.addTag(collection, Tag("TAG001", "Energetic")),
        AudioCollectionException
    );
    REQUIRE(service.getTagCount(collection) == 1);
}

TEST_CASE("TagService updates tag information") {
    AudioCollection collection;
    TagService service;

    service.addTag(collection, Tag("TAG001", "Old name"));

    service.updateName(collection, "TAG001", "New name");
    service.updateDescription(collection, "TAG001", "A mood tag");
    service.updateCategory(collection, "TAG001", "Mood");

    const Tag* tag = service.findTag(collection, "TAG001");

    REQUIRE(tag->getName() == "New name");
    REQUIRE(tag->getDescription() == "A mood tag");
    REQUIRE(tag->getCategory() == "Mood");
    REQUIRE(tag->belongsToCategory("Mood"));
}

TEST_CASE("TagService activates and deactivates tags") {
    AudioCollection collection;
    TagService service;

    service.addTag(collection, Tag("TAG001", "Relaxing"));

    service.deactivateTag(collection, "TAG001");
    REQUIRE_FALSE(service.findTag(collection, "TAG001")->isActive());

    service.activateTag(collection, "TAG001");
    REQUIRE(service.findTag(collection, "TAG001")->isActive());
}

TEST_CASE("TagService prevents removing referenced tags") {
    AudioCollection collection;
    TagService service;

    collection.addTag(Tag("TAG001", "Relaxing"));
    collection.addRecording(AudioRecording("REC001", "Song", 180));
    collection.findRecording("REC001")->addTag("TAG001");

    REQUIRE_THROWS_AS(
        service.removeTag(collection, "TAG001"),
        AudioCollectionException
    );

    REQUIRE(service.findTag(collection, "TAG001") != nullptr);
}

TEST_CASE("TagService removes unreferenced tags") {
    AudioCollection collection;
    TagService service;

    service.addTag(collection, Tag("TAG001", "Relaxing"));
    service.removeTag(collection, "TAG001");

    REQUIRE(service.getTagCount(collection) == 0);
    REQUIRE(service.findTag(collection, "TAG001") == nullptr);
}

TEST_CASE("CollectionGroupService adds and finds groups") {
    AudioCollection collection;
    CollectionGroupService service;

    service.addGroup(collection, CollectionGroup("GRP001", "Favourites"));

    REQUIRE(service.getGroupCount(collection) == 1);
    REQUIRE(service.findGroup(collection, "GRP001") != nullptr);
    REQUIRE(service.findGroup(collection, "GRP001")->getName()
            == "Favourites");
    REQUIRE(service.findGroup(collection, "MISSING") == nullptr);
    REQUIRE(service.getAllGroups(collection).size() == 1);
}

TEST_CASE("CollectionGroupService rejects duplicate group IDs") {
    AudioCollection collection;
    CollectionGroupService service;

    service.addGroup(collection, CollectionGroup("GRP001", "First"));

    REQUIRE_THROWS_AS(
        service.addGroup(collection, CollectionGroup("GRP001", "Second")),
        AudioCollectionException
    );
    REQUIRE(service.getGroupCount(collection) == 1);
}

TEST_CASE("CollectionGroupService removes groups") {
    AudioCollection collection;
    CollectionGroupService service;

    service.addGroup(collection, CollectionGroup("GRP001", "Favourites"));
    service.removeGroup(collection, "GRP001");

    REQUIRE(service.getGroupCount(collection) == 0);
    REQUIRE(service.findGroup(collection, "GRP001") == nullptr);
}

TEST_CASE("CollectionGroupService reports missing groups") {
    AudioCollection collection;
    CollectionGroupService service;

    REQUIRE_THROWS_AS(
        service.removeGroup(collection, "MISSING"),
        AudioCollectionException
    );
    REQUIRE_THROWS_AS(
        service.updateName(collection, "MISSING", "New name"),
        AudioCollectionException
    );
    REQUIRE_THROWS_AS(
        service.addRecording(collection, "MISSING", "REC001"),
        RecordingNotFoundException
    );
}

TEST_CASE("CollectionGroupService updates group information and status") {
    AudioCollection collection;
    CollectionGroupService service;

    service.addGroup(collection, CollectionGroup("GRP001", "Old name"));

    service.updateName(collection, "GRP001", "New name");
    service.updateDescription(
        collection, "GRP001", "A group of selected recordings"
    );
    service.deactivateGroup(collection, "GRP001");

    const CollectionGroup* group = service.findGroup(collection, "GRP001");

    REQUIRE(group->getName() == "New name");
    REQUIRE(group->getDescription() == "A group of selected recordings");
    REQUIRE_FALSE(group->isActive());

    service.activateGroup(collection, "GRP001");
    REQUIRE(service.findGroup(collection, "GRP001")->isActive());
}

TEST_CASE("CollectionGroupService adds and removes recordings") {
    AudioCollection collection;
    CollectionGroupService service;

    collection.addRecording(AudioRecording("REC001", "First recording", 180));
    collection.addRecording(AudioRecording("REC002", "Second recording", 200));
    service.addGroup(collection, CollectionGroup("GRP001", "Workout"));

    service.addRecording(collection, "GRP001", "REC001");
    service.addRecording(collection, "GRP001", "REC002");

    const CollectionGroup* group = service.findGroup(collection, "GRP001");

    REQUIRE(group->getRecordingCount() == 2);
    REQUIRE(group->containsRecording("REC001"));
    REQUIRE(group->containsRecording("REC002"));

    service.removeRecording(collection, "GRP001", "REC001");

    group = service.findGroup(collection, "GRP001");
    REQUIRE(group->getRecordingCount() == 1);
    REQUIRE_FALSE(group->containsRecording("REC001"));
    REQUIRE(group->containsRecording("REC002"));
}

TEST_CASE("CollectionGroupService rejects missing and duplicate recordings") {
    AudioCollection collection;
    CollectionGroupService service;

    collection.addRecording(AudioRecording("REC001", "First recording", 180));
    service.addGroup(collection, CollectionGroup("GRP001", "Workout"));

    REQUIRE_THROWS_AS(
        service.addRecording(collection, "GRP001", "MISSING"),
        RecordingNotFoundException
    );

    service.addRecording(collection, "GRP001", "REC001");

    REQUIRE_THROWS_AS(
        service.addRecording(collection, "GRP001", "REC001"),
        std::invalid_argument
    );

    REQUIRE(service.findGroup(collection, "GRP001")->getRecordingCount() == 1);
}

TEST_CASE("ListeningHistoryService adds and finds sessions") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));

    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );

    REQUIRE(service.getSessionCount(collection) == 1);
    REQUIRE(service.findSession(collection, "SES001") != nullptr);
    REQUIRE(service.findSession(collection, "SES001")->getRecordingId()
            == "REC001");
    REQUIRE(service.findSession(collection, "MISSING") == nullptr);
    REQUIRE(service.getAllSessions(collection).size() == 1);
}

TEST_CASE("ListeningHistoryService rejects missing recordings") {
    AudioCollection collection;
    ListeningHistoryService service;

    REQUIRE_THROWS_AS(
        service.addSession(
            collection,
            ListeningSession(
                "SES001", "MISSING", "2026-11-28T10:00:00", 240
            )
        ),
        RecordingNotFoundException
    );

    REQUIRE(service.getSessionCount(collection) == 0);
}

TEST_CASE("ListeningHistoryService rejects duplicate session IDs") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    collection.addRecording(AudioRecording("REC002", "Second", 200));

    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );

    REQUIRE_THROWS_AS(
        service.addSession(
            collection,
            ListeningSession("SES001", "REC002", "2026-11-28T11:00:00", 300)
        ),
        InvalidListeningSessionException
    );

    REQUIRE(service.getSessionCount(collection) == 1);
}

TEST_CASE("ListeningHistoryService finds sessions by recording") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    collection.addRecording(AudioRecording("REC002", "Second", 200));

    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );
    service.addSession(
        collection,
        ListeningSession("SES002", "REC002", "2026-11-28T11:00:00", 180)
    );
    service.addSession(
        collection,
        ListeningSession("SES003", "REC001", "2026-11-28T12:00:00", 300)
    );

    const auto results = service.findByRecording(collection, "REC001");

    REQUIRE(results.size() == 2);
    REQUIRE(results[0]->getSessionId() == "SES001");
    REQUIRE(results[1]->getSessionId() == "SES003");
    REQUIRE(service.findByRecording(collection, "REC002").size() == 1);
    REQUIRE(service.findByRecording(collection, "MISSING").empty());
}

TEST_CASE("ListeningHistoryService calculates listening durations") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    collection.addRecording(AudioRecording("REC002", "Second", 200));

    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );
    service.addSession(
        collection,
        ListeningSession("SES002", "REC002", "2026-11-28T11:00:00", 180)
    );
    service.addSession(
        collection,
        ListeningSession("SES003", "REC001", "2026-11-28T12:00:00", 300)
    );

    REQUIRE(service.getTotalListeningSeconds(collection) == 720);
    REQUIRE(service.getListeningSecondsForRecording(collection, "REC001")
            == 540);
    REQUIRE(service.getListeningSecondsForRecording(collection, "REC002")
            == 180);
}

TEST_CASE("ListeningHistoryService updates session details") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    service.addSession(
        collection,
        ListeningSession(
            "SES001", "REC001", "2026-11-28T10:00:00", 240, "Initial notes"
        )
    );

    service.updateListenedAt(
        collection, "SES001", "2026-11-28T12:30:00"
    );
    service.updateDuration(collection, "SES001", 360);
    service.updateNotes(collection, "SES001", "Updated notes");

    const ListeningSession* session =
        service.findSession(collection, "SES001");

    REQUIRE(session != nullptr);
    REQUIRE(session->getListenedAt() == "2026-11-28T12:30:00");
    REQUIRE(session->getDurationSeconds() == 360);
    REQUIRE(session->getNotes() == "Updated notes");
}

TEST_CASE("ListeningHistoryService preserves sessions after invalid updates") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );

    REQUIRE_THROWS_AS(
        service.updateListenedAt(collection, "SES001", "invalid-date"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        service.updateDuration(collection, "SES001", 0),
        std::invalid_argument
    );

    REQUIRE(service.findSession(collection, "SES001") != nullptr);
    REQUIRE(service.findSession(collection, "SES001")->getDurationSeconds()
            == 240);
    REQUIRE(service.getSessionCount(collection) == 1);
}

TEST_CASE("ListeningHistoryService removes and clears sessions") {
    AudioCollection collection;
    ListeningHistoryService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));

    service.addSession(
        collection,
        ListeningSession("SES001", "REC001", "2026-11-28T10:00:00", 240)
    );
    service.addSession(
        collection,
        ListeningSession("SES002", "REC001", "2026-11-28T11:00:00", 180)
    );

    service.removeSession(collection, "SES001");

    REQUIRE(service.getSessionCount(collection) == 1);
    REQUIRE(service.findSession(collection, "SES001") == nullptr);

    REQUIRE_THROWS_AS(
        service.removeSession(collection, "MISSING"),
        InvalidListeningSessionException
    );

    service.clearHistory(collection);

    REQUIRE(service.getSessionCount(collection) == 0);
    REQUIRE(service.getTotalListeningSeconds(collection) == 0);
}

// RATING_SERVICE_TESTS

TEST_CASE("Rating service adds and retrieves ratings") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addRating(collection, Rating("RT001", "R001", 4));

    REQUIRE(service.getRatingCount(collection) == 1);
    REQUIRE(service.findRating(collection, "RT001") != nullptr);
    REQUIRE(service.findRating(collection, "RT001")->getScore() == 4);
    REQUIRE(service.getAllRatings(collection).size() == 1);
}

TEST_CASE("Rating service rejects ratings for missing recordings") {
    AudioCollection collection;
    RatingService service;

    REQUIRE_THROWS_AS(
        service.addRating(collection, Rating("RT001", "MISSING", 4)),
        RecordingNotFoundException
    );

    REQUIRE(service.getRatingCount(collection) == 0);
}

TEST_CASE("Rating service rejects duplicate rating identifiers") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));
    service.addRating(collection, Rating("RT001", "R001", 3));

    REQUIRE_THROWS_AS(
        service.addRating(collection, Rating("RT001", "R001", 5)),
        InvalidRatingException
    );

    REQUIRE(service.getRatingCount(collection) == 1);
    REQUIRE(service.findRating(collection, "RT001")->getScore() == 3);
}

TEST_CASE("Rating service removes ratings") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));
    service.addRating(collection, Rating("RT001", "R001", 4));

    service.removeRating(collection, "RT001");

    REQUIRE(service.getRatingCount(collection) == 0);
    REQUIRE(service.findRating(collection, "RT001") == nullptr);
}

TEST_CASE("Rating service rejects removal of missing ratings") {
    AudioCollection collection;
    RatingService service;

    REQUIRE_THROWS_AS(
        service.removeRating(collection, "MISSING"),
        InvalidRatingException
    );
}

TEST_CASE("Rating service finds ratings for a recording") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "First Song", 180));
    collection.addRecording(AudioRecording("R002", "Second Song", 200));

    service.addRating(collection, Rating("RT001", "R001", 3));
    service.addRating(collection, Rating("RT002", "R001", 5));
    service.addRating(collection, Rating("RT003", "R002", 4));

    const std::vector<Rating> matching =
        service.findByRecording(collection, "R001");

    REQUIRE(matching.size() == 2);
    REQUIRE(matching[0].getScore() == 3);
    REQUIRE(matching[1].getScore() == 5);
}

TEST_CASE("Rating service calculates average rating for a recording") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "First Song", 180));
    collection.addRecording(AudioRecording("R002", "Second Song", 200));

    service.addRating(collection, Rating("RT001", "R001", 3));
    service.addRating(collection, Rating("RT002", "R001", 5));
    service.addRating(collection, Rating("RT003", "R002", 2));

    REQUIRE(service.getAverageRatingForRecording(collection, "R001") == 4.0);
    REQUIRE(service.getAverageRatingForRecording(collection, "R002") == 2.0);
    REQUIRE(service.getAverageRatingForRecording(collection, "MISSING") == 0.0);
}

TEST_CASE("Rating service updates rating fields") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));
    service.addRating(
        collection,
        Rating("RT001", "R001", 3, "2026-01-01T10:00:00", "Initial comment")
    );

    service.updateScore(collection, "RT001", 5);
    service.updateRatedAt(collection, "RT001", "2026-02-01T12:30:00");
    service.updateComment(collection, "RT001", "Updated comment");

    const Rating* rating = service.findRating(collection, "RT001");

    REQUIRE(rating != nullptr);
    REQUIRE(rating->getScore() == 5);
    REQUIRE(rating->getRatedAt() == "2026-02-01T12:30:00");
    REQUIRE(rating->getComment() == "Updated comment");
}

TEST_CASE("Rating service preserves rating when an update is invalid") {
    AudioCollection collection;
    RatingService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));
    service.addRating(collection, Rating("RT001", "R001", 4));

    REQUIRE_THROWS_AS(
        service.updateScore(collection, "RT001", 6),
        InvalidRatingException
    );

    REQUIRE(service.findRating(collection, "RT001")->getScore() == 4);

    REQUIRE_THROWS_AS(
        service.updateRatedAt(collection, "RT001", "invalid-date"),
        InvalidRatingException
    );

    REQUIRE(service.findRating(collection, "RT001")->getRatedAt().empty());
}

TEST_CASE("Rating service rejects updates to missing ratings") {
    AudioCollection collection;
    RatingService service;

    REQUIRE_THROWS_AS(
        service.updateScore(collection, "MISSING", 5),
        InvalidRatingException
    );

    REQUIRE_THROWS_AS(
        service.updateRatedAt(collection, "MISSING", "2026-01-01T10:00:00"),
        InvalidRatingException
    );

    REQUIRE_THROWS_AS(
        service.updateComment(collection, "MISSING", "Comment"),
        InvalidRatingException
    );
}

// REVIEW_SERVICE_TESTS

TEST_CASE("Review service adds and retrieves reviews") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Excellent", "A great song.",
               "2026-11-28T10:00:00")
    );

    REQUIRE(service.getReviewCount(collection) == 1);
    REQUIRE(service.findReview(collection, "REV001") != nullptr);
    REQUIRE(service.findReview(collection, "REV001")->getTitle() == "Excellent");
    REQUIRE(service.getAllReviews(collection).size() == 1);
}

TEST_CASE("Review service rejects reviews for missing recordings") {
    AudioCollection collection;
    ReviewService service;

    REQUIRE_THROWS_AS(
        service.addReview(
            collection,
            Review("REV001", "MISSING", "Title", "Content",
                   "2026-11-28T10:00:00")
        ),
        RecordingNotFoundException
    );

    REQUIRE(service.getReviewCount(collection) == 0);
}

TEST_CASE("Review service rejects duplicate review identifiers") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "First title", "Content",
               "2026-11-28T10:00:00")
    );

    REQUIRE_THROWS_AS(
        service.addReview(
            collection,
            Review("REV001", "R001", "Second title", "Content",
                   "2026-11-28T11:00:00")
        ),
        AudioCollectionException
    );

    REQUIRE(service.getReviewCount(collection) == 1);
    REQUIRE(service.findReview(collection, "REV001")->getTitle() ==
            "First title");
}

TEST_CASE("Review service removes reviews") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Title", "Content",
               "2026-11-28T10:00:00")
    );

    service.removeReview(collection, "REV001");

    REQUIRE(service.getReviewCount(collection) == 0);
    REQUIRE(service.findReview(collection, "REV001") == nullptr);
}

TEST_CASE("Review service rejects removal of missing reviews") {
    AudioCollection collection;
    ReviewService service;

    REQUIRE_THROWS_AS(
        service.removeReview(collection, "MISSING"),
        AudioCollectionException
    );
}

TEST_CASE("Review service finds reviews for a recording") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "First Song", 180));
    collection.addRecording(AudioRecording("R002", "Second Song", 200));

    service.addReview(
        collection,
        Review("REV001", "R001", "First review", "Content one",
               "2026-11-28T10:00:00")
    );
    service.addReview(
        collection,
        Review("REV002", "R001", "Second review", "Content two",
               "2026-11-28T11:00:00")
    );
    service.addReview(
        collection,
        Review("REV003", "R002", "Third review", "Content three",
               "2026-11-28T12:00:00")
    );

    const std::vector<Review> matching =
        service.findByRecording(collection, "R001");

    REQUIRE(matching.size() == 2);
    REQUIRE(matching[0].getReviewId() == "REV001");
    REQUIRE(matching[1].getReviewId() == "REV002");
}

TEST_CASE("Review service returns only active reviews") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Active review", "Content",
               "2026-11-28T10:00:00")
    );
    service.addReview(
        collection,
        Review("REV002", "R001", "Inactive review", "Content",
               "2026-11-28T11:00:00", false)
    );

    const std::vector<Review> active = service.getActiveReviews(collection);

    REQUIRE(active.size() == 1);
    REQUIRE(active[0].getReviewId() == "REV001");
}

TEST_CASE("Review service updates title and content") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Original title", "Original content",
               "2026-11-28T10:00:00")
    );

    service.updateTitle(collection, "REV001", "Updated title");
    service.updateContent(collection, "REV001", "Updated content");

    const Review* review = service.findReview(collection, "REV001");

    REQUIRE(review != nullptr);
    REQUIRE(review->getTitle() == "Updated title");
    REQUIRE(review->getContent() == "Updated content");
}

TEST_CASE("Review service updates the edit timestamp") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Title", "Content",
               "2026-11-28T10:00:00")
    );

    service.updateEditedAt(collection, "REV001", "2026-11-28T11:00:00");

    REQUIRE(
        service.findReview(collection, "REV001")->getUpdatedAt() ==
        "2026-11-28T11:00:00"
    );
    REQUIRE(service.findReview(collection, "REV001")->hasBeenEdited());
}

TEST_CASE("Review service preserves review after invalid updates") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Original title", "Original content",
               "2026-11-28T10:00:00")
    );

    REQUIRE_THROWS_AS(
        service.updateTitle(collection, "REV001", ""),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.updateEditedAt(collection, "REV001", "invalid-date"),
        AudioCollectionException
    );

    const Review* review = service.findReview(collection, "REV001");

    REQUIRE(review->getTitle() == "Original title");
    REQUIRE(review->getUpdatedAt() == "2026-11-28T10:00:00");
}

TEST_CASE("Review service activates and deactivates reviews") {
    AudioCollection collection;
    ReviewService service;

    collection.addRecording(AudioRecording("R001", "Example Song", 180));

    service.addReview(
        collection,
        Review("REV001", "R001", "Title", "Content",
               "2026-11-28T10:00:00")
    );

    service.deactivateReview(collection, "REV001");
    REQUIRE_FALSE(service.findReview(collection, "REV001")->isActive());

    service.activateReview(collection, "REV001");
    REQUIRE(service.findReview(collection, "REV001")->isActive());
}

TEST_CASE("Review service rejects updates to missing reviews") {
    AudioCollection collection;
    ReviewService service;

    REQUIRE_THROWS_AS(
        service.updateTitle(collection, "MISSING", "Title"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.updateContent(collection, "MISSING", "Content"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.updateEditedAt(
            collection, "MISSING", "2026-11-28T10:00:00"
        ),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.activateReview(collection, "MISSING"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.deactivateReview(collection, "MISSING"),
        AudioCollectionException
    );
}

// AUDIO_FILE_SERVICE_TESTS

TEST_CASE("Audio file service adds and retrieves audio files") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3, 5000)
    );

    REQUIRE(service.getAudioFileCount(collection) == 1);
    REQUIRE(service.findAudioFile(collection, "AF001") != nullptr);
    REQUIRE(
        service.findAudioFile(collection, "AF001")->getFileName() ==
        "song.mp3"
    );
}

TEST_CASE("Audio file service rejects duplicate file identifiers") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/first.mp3", AudioFormat::MP3)
    );

    REQUIRE_THROWS_AS(
        service.addAudioFile(
            collection,
            AudioFile("AF001", "music/second.mp3", AudioFormat::MP3)
        ),
        AudioCollectionException
    );

    REQUIRE(service.getAudioFileCount(collection) == 1);
}

TEST_CASE("Audio file service removes audio files") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3)
    );

    service.removeAudioFile(collection, "AF001");

    REQUIRE(service.getAudioFileCount(collection) == 0);
    REQUIRE(service.findAudioFile(collection, "AF001") == nullptr);
}

TEST_CASE("Audio file service rejects removal of missing files") {
    AudioCollection collection;
    AudioFileService service;

    REQUIRE_THROWS_AS(
        service.removeAudioFile(collection, "MISSING"),
        AudioCollectionException
    );
}

TEST_CASE("Audio file service finds files by format") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/first.mp3", AudioFormat::MP3)
    );
    service.addAudioFile(
        collection,
        AudioFile("AF002", "music/second.wav", AudioFormat::WAV)
    );
    service.addAudioFile(
        collection,
        AudioFile("AF003", "music/third.mp3", AudioFormat::MP3)
    );

    const std::vector<AudioFile> mp3Files =
        service.findByFormat(collection, AudioFormat::MP3);

    REQUIRE(mp3Files.size() == 2);
    REQUIRE(mp3Files[0].getFileId() == "AF001");
    REQUIRE(mp3Files[1].getFileId() == "AF003");
}

TEST_CASE("Audio file service updates file paths") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/old.mp3", AudioFormat::MP3)
    );

    service.updateFilePath(
        collection,
        "AF001",
        "archive/new-song.mp3"
    );

    const AudioFile* file = service.findAudioFile(collection, "AF001");

    REQUIRE(file != nullptr);
    REQUIRE(file->getFilePath() == std::filesystem::path("archive/new-song.mp3"));
    REQUIRE(file->getFileName() == "new-song.mp3");
}

TEST_CASE("Audio file service rejects invalid path updates") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3)
    );

    REQUIRE_THROWS_AS(
        service.updateFilePath(collection, "AF001", ""),
        AudioCollectionException
    );

    REQUIRE(
        service.findAudioFile(collection, "AF001")->getFileName() ==
        "song.mp3"
    );
}

TEST_CASE("Audio file service updates technical details") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3)
    );

    service.updateTechnicalDetails(
        collection,
        "AF001",
        9000,
        320,
        44100,
        2
    );

    const AudioFile* file = service.findAudioFile(collection, "AF001");

    REQUIRE(file->getFileSize() == 9000);
    REQUIRE(file->getBitrate() == 320);
    REQUIRE(file->getSampleRate() == 44100);
    REQUIRE(file->getChannels() == 2);
}

TEST_CASE("Audio file service preserves details after invalid update") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3, 5000, 192)
    );

    REQUIRE_THROWS_AS(
        service.updateTechnicalDetails(
            collection,
            "AF001",
            9000,
            -1,
            44100,
            2
        ),
        AudioCollectionException
    );

    const AudioFile* file = service.findAudioFile(collection, "AF001");

    REQUIRE(file->getFileSize() == 5000);
    REQUIRE(file->getBitrate() == 192);
}

TEST_CASE("Audio file service checks file existence and extension") {
    AudioCollection collection;
    AudioFileService service;

    service.addAudioFile(
        collection,
        AudioFile("AF001", "music/song.mp3", AudioFormat::MP3)
    );
    service.addAudioFile(
        collection,
        AudioFile("AF002", "music/song.wav", AudioFormat::MP3)
    );

    REQUIRE_FALSE(service.fileExists(collection, "AF001"));
    REQUIRE(service.extensionMatchesFormat(collection, "AF001"));
    REQUIRE_FALSE(service.extensionMatchesFormat(collection, "AF002"));
}

TEST_CASE("Audio file service rejects queries for missing files") {
    AudioCollection collection;
    AudioFileService service;

    REQUIRE_THROWS_AS(
        service.fileExists(collection, "MISSING"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.extensionMatchesFormat(collection, "MISSING"),
        AudioCollectionException
    );
}

TEST_CASE("Audio file service rejects updates to missing files") {
    AudioCollection collection;
    AudioFileService service;

    REQUIRE_THROWS_AS(
        service.updateFilePath(collection, "MISSING", "music/song.mp3"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.updateTechnicalDetails(
            collection,
            "MISSING",
            1000,
            128,
            44100,
            2
        ),
        AudioCollectionException
    );
}

// AUDIO_METADATA_SERVICE_TESTS

TEST_CASE("Audio metadata service adds and retrieves metadata") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song", "Live Version")
    );

    REQUIRE(service.getMetadataCount(collection) == 1);

    const AudioMetadata* metadata =
        service.findMetadata(collection, "META001");

    REQUIRE(metadata != nullptr);
    REQUIRE(metadata->getTitle() == "Example Song");
    REQUIRE(metadata->getSubtitle() == "Live Version");
}

TEST_CASE("Audio metadata service rejects duplicate identifiers") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "First Song")
    );

    REQUIRE_THROWS_AS(
        service.addMetadata(
            collection,
            AudioMetadata("META001", "Second Song")
        ),
        AudioCollectionException
    );

    REQUIRE(service.getMetadataCount(collection) == 1);
}

TEST_CASE("Audio metadata service removes metadata") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song")
    );

    service.removeMetadata(collection, "META001");

    REQUIRE(service.getMetadataCount(collection) == 0);
    REQUIRE(service.findMetadata(collection, "META001") == nullptr);
}

TEST_CASE("Audio metadata service rejects removal of missing metadata") {
    AudioCollection collection;
    AudioMetadataService service;

    REQUIRE_THROWS_AS(
        service.removeMetadata(collection, "MISSING"),
        AudioCollectionException
    );
}

TEST_CASE("Audio metadata service returns all metadata") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "First Song")
    );
    service.addMetadata(
        collection,
        AudioMetadata("META002", "Second Song")
    );

    const auto& metadata = service.getAllMetadata(collection);

    REQUIRE(metadata.size() == 2);
    REQUIRE(metadata[0].getMetadataId() == "META001");
    REQUIRE(metadata[1].getMetadataId() == "META002");
}

TEST_CASE("Audio metadata service updates title") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Old Title")
    );

    service.updateTitle(collection, "META001", "New Title");

    REQUIRE(
        service.findMetadata(collection, "META001")->getTitle() ==
        "New Title"
    );
}

TEST_CASE("Audio metadata service rejects empty title updates") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Original Title")
    );

    REQUIRE_THROWS_AS(
        service.updateTitle(collection, "META001", ""),
        AudioCollectionException
    );

    REQUIRE(
        service.findMetadata(collection, "META001")->getTitle() ==
        "Original Title"
    );
}

TEST_CASE("Audio metadata service updates optional descriptive fields") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song")
    );

    service.updateSubtitle(collection, "META001", "Acoustic Version");
    service.updateCopyright(collection, "META001", "Copyright 2026");
    service.updatePublisher(collection, "META001", "Example Records");
    service.updateComposer(collection, "META001", "Alex Composer");
    service.updateComments(collection, "META001", "Recorded live");

    const AudioMetadata* metadata =
        service.findMetadata(collection, "META001");

    REQUIRE(metadata->getSubtitle() == "Acoustic Version");
    REQUIRE(metadata->getCopyright() == "Copyright 2026");
    REQUIRE(metadata->getPublisher() == "Example Records");
    REQUIRE(metadata->getComposer() == "Alex Composer");
    REQUIRE(metadata->getComments() == "Recorded live");
}

TEST_CASE("Audio metadata service updates release year") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song")
    );

    service.updateYear(collection, "META001", 2024);

    REQUIRE(service.findMetadata(collection, "META001")->getYear() == 2024);
}

TEST_CASE("Audio metadata service allows clearing release year") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song", "", "", "", "", 2024)
    );

    service.updateYear(collection, "META001", 0);

    REQUIRE(service.findMetadata(collection, "META001")->getYear() == 0);
}

TEST_CASE("Audio metadata service rejects invalid release years") {
    AudioCollection collection;
    AudioMetadataService service;

    service.addMetadata(
        collection,
        AudioMetadata("META001", "Example Song", "", "", "", "", 2024)
    );

    REQUIRE_THROWS_AS(
        service.updateYear(collection, "META001", 999),
        AudioCollectionException
    );

    REQUIRE(
        service.findMetadata(collection, "META001")->getYear() == 2024
    );
}

TEST_CASE("Audio metadata service rejects updates to missing metadata") {
    AudioCollection collection;
    AudioMetadataService service;

    REQUIRE_THROWS_AS(
        service.updateTitle(collection, "MISSING", "New Title"),
        AudioCollectionException
    );

    REQUIRE_THROWS_AS(
        service.updateYear(collection, "MISSING", 2025),
        AudioCollectionException
    );
}


#include "ContributorService.h"
#include "ContributionService.h"

TEST_CASE("ContributorService adds and finds contributors") {
    AudioCollection collection;
    ContributorService service;

    service.addContributor(collection, Contributor("CON001", "Example Person"));

    REQUIRE(service.getContributorCount(collection) == 1);
    REQUIRE(service.findContributor(collection, "CON001") != nullptr);
    REQUIRE(service.findContributor(collection, "CON001")->getName()
            == "Example Person");
    REQUIRE(service.findContributor(collection, "MISSING") == nullptr);
}

TEST_CASE("ContributorService rejects duplicate contributor IDs") {
    AudioCollection collection;
    ContributorService service;

    service.addContributor(collection, Contributor("CON001", "First"));
    REQUIRE_THROWS_AS(
        service.addContributor(collection, Contributor("CON001", "Second")),
        AudioCollectionException
    );
    REQUIRE(service.getContributorCount(collection) == 1);
}

TEST_CASE("ContributorService removes an unreferenced contributor") {
    AudioCollection collection;
    ContributorService service;

    service.addContributor(collection, Contributor("CON001", "Example"));
    service.removeContributor(collection, "CON001");

    REQUIRE(service.getContributorCount(collection) == 0);
}

TEST_CASE("ContributorService prevents removing a referenced contributor") {
    AudioCollection collection;
    ContributorService service;

    service.addContributor(collection, Contributor("CON001", "Example"));
    collection.addRecording(AudioRecording("REC001", "Recording", 180));
    collection.addContribution(
        Contribution("CTR001", "REC001", "CON001", ContributionRole::Singer)
    );

    REQUIRE_THROWS_AS(
        service.removeContributor(collection, "CON001"),
        AudioCollectionException
    );
    REQUIRE(service.findContributor(collection, "CON001") != nullptr);
}

TEST_CASE("ContributorService updates contributor information") {
    AudioCollection collection;
    ContributorService service;

    service.addContributor(collection, Contributor("CON001", "Original"));
    service.updateName(collection, "CON001", "Updated");
    service.updateBiography(collection, "CON001", "Biography");
    service.updateContactInformation(collection, "CON001", "contact@example.com");
    service.updateCountry(collection, "CON001", "Canada");

    const Contributor* contributor = service.findContributor(collection, "CON001");

    REQUIRE(contributor->getName() == "Updated");
    REQUIRE(contributor->getBiography() == "Biography");
    REQUIRE(contributor->getContactInformation() == "contact@example.com");
    REQUIRE(contributor->getCountry() == "Canada");
}

TEST_CASE("ContributorService reports missing contributors") {
    AudioCollection collection;
    ContributorService service;

    REQUIRE_THROWS_AS(
        service.updateName(collection, "MISSING", "Name"),
        AudioCollectionException
    );
    REQUIRE_THROWS_AS(
        service.removeContributor(collection, "MISSING"),
        AudioCollectionException
    );
}

TEST_CASE("ContributionService adds and finds contributions") {
    AudioCollection collection;
    ContributorService contributors;
    ContributionService service;

    collection.addRecording(AudioRecording("REC001", "Recording", 180));
    contributors.addContributor(collection, Contributor("CON001", "Contributor"));

    service.addContribution(
        collection,
        Contribution("CTR001", "REC001", "CON001", ContributionRole::Singer)
    );

    REQUIRE(service.getContributionCount(collection) == 1);
    REQUIRE(service.findContribution(collection, "CTR001") != nullptr);
    REQUIRE(service.findContribution(collection, "MISSING") == nullptr);
}

TEST_CASE("ContributionService rejects duplicate contribution IDs") {
    AudioCollection collection;
    ContributorService contributors;
    ContributionService service;

    collection.addRecording(AudioRecording("REC001", "Recording", 180));
    contributors.addContributor(collection, Contributor("CON001", "Contributor"));

    Contribution contribution(
        "CTR001", "REC001", "CON001", ContributionRole::Singer
    );
    service.addContribution(collection, contribution);

    REQUIRE_THROWS_AS(
        service.addContribution(collection, contribution),
        AudioCollectionException
    );
    REQUIRE(service.getContributionCount(collection) == 1);
}

TEST_CASE("ContributionService rejects missing recording or contributor") {
    AudioCollection collection;
    ContributionService service;

    REQUIRE_THROWS_AS(
        service.addContribution(
            collection,
            Contribution("CTR001", "REC001", "CON001",
                         ContributionRole::Singer)
        ),
        AudioCollectionException
    );

    collection.addRecording(AudioRecording("REC001", "Recording", 180));

    REQUIRE_THROWS_AS(
        service.addContribution(
            collection,
            Contribution("CTR002", "REC001", "CON001",
                         ContributionRole::Singer)
        ),
        AudioCollectionException
    );
    REQUIRE(service.getContributionCount(collection) == 0);
}

TEST_CASE("ContributionService finds contributions by recording and contributor") {
    AudioCollection collection;
    ContributorService contributors;
    ContributionService service;

    collection.addRecording(AudioRecording("REC001", "First", 180));
    collection.addRecording(AudioRecording("REC002", "Second", 200));
    contributors.addContributor(collection, Contributor("CON001", "First Person"));
    contributors.addContributor(collection, Contributor("CON002", "Second Person"));

    service.addContribution(
        collection,
        Contribution("CTR001", "REC001", "CON001", ContributionRole::Singer)
    );
    service.addContribution(
        collection,
        Contribution("CTR002", "REC002", "CON001", ContributionRole::Composer)
    );
    service.addContribution(
        collection,
        Contribution("CTR003", "REC001", "CON002", ContributionRole::Producer)
    );

    REQUIRE(service.findByRecording(collection, "REC001").size() == 2);
    REQUIRE(service.findByContributor(collection, "CON001").size() == 2);
    REQUIRE(service.findByContributor(collection, "CON002").size() == 1);
    REQUIRE(service.getAllContributions(collection).size() == 3);
}

TEST_CASE("ContributionService updates role and description") {
    AudioCollection collection;
    ContributorService contributors;
    ContributionService service;

    collection.addRecording(AudioRecording("REC001", "Recording", 180));
    contributors.addContributor(collection, Contributor("CON001", "Contributor"));
    service.addContribution(
        collection,
        Contribution("CTR001", "REC001", "CON001", ContributionRole::Singer)
    );

    service.updateRole(collection, "CTR001", ContributionRole::Composer);
    service.updateDescription(collection, "CTR001", "Wrote the composition");

    const Contribution* contribution =
        service.findContribution(collection, "CTR001");

    REQUIRE(contribution->getRole() == ContributionRole::Composer);
    REQUIRE(contribution->getDescription() == "Wrote the composition");
}

TEST_CASE("ContributionService removes contributions") {
    AudioCollection collection;
    ContributorService contributors;
    ContributionService service;

    collection.addRecording(AudioRecording("REC001", "Recording", 180));
    contributors.addContributor(collection, Contributor("CON001", "Contributor"));
    service.addContribution(
        collection,
        Contribution("CTR001", "REC001", "CON001", ContributionRole::Singer)
    );

    service.removeContribution(collection, "CTR001");

    REQUIRE(service.getContributionCount(collection) == 0);
    REQUIRE(service.findContribution(collection, "CTR001") == nullptr);
}

TEST_CASE("ContributionService reports missing contributions") {
    AudioCollection collection;
    ContributionService service;

    REQUIRE_THROWS_AS(
        service.removeContribution(collection, "MISSING"),
        AudioCollectionException
    );
    REQUIRE_THROWS_AS(
        service.updateDescription(collection, "MISSING", "Description"),
        AudioCollectionException
    );
}
