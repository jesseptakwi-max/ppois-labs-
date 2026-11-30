cmake_minimum_required(VERSION 3.16)

project(AudioCollectionManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Catch2 3 REQUIRED)

add_library(audio_collection_core
    src/CollectionService.cpp
    src/AudioCollection.cpp
    src/ValidationIssue.cpp
    src/ValidationResult.cpp
    src/ValidationService.cpp
    src/SearchCriteria.cpp
    src/SearchResult.cpp
    src/SearchService.cpp
    src/IDGenerator.cpp
    src/DateTimeUtility.cpp
    src/AudioFile.cpp
    src/AudioMetadata.cpp
    src/Artist.cpp
    src/ArtistService.cpp
    src/Contributor.cpp
    src/Contribution.cpp
    src/AudioRecording.cpp
    src/AlbumTrack.cpp
    src/Album.cpp
    src/AlbumService.cpp
    src/PlaylistService.cpp
    src/GenreService.cpp
    src/TagService.cpp
    src/CollectionGroupService.cpp
    src/ListeningHistoryService.cpp
    src/RatingService.cpp
    src/AudioFileService.cpp
    src/AudioMetadataService.cpp
    src/ContributorService.cpp
    src/ContributionService.cpp
    src/ReviewService.cpp
    src/Genre.cpp
    src/Tag.cpp
    src/CollectionGroup.cpp
    src/PlaylistEntry.cpp
    src/Playlist.cpp
    src/Rating.cpp
    src/Review.cpp
    src/ListeningSession.cpp
    src/ListeningHistory.cpp
    src/LibrarySettings.cpp
    src/Statistics.cpp
    src/StatisticsService.cpp
    src/TextFileSerializer.cpp
    src/TextFileParser.cpp
    src/TextFileStorage.cpp
    src/BackupService.cpp
    src/BackupRecord.cpp
    src/ExportService.cpp
    src/DuplicateMatch.cpp
    src/DuplicateDetectionService.cpp
    src/ImportService.cpp
    src/ExportReport.cpp
    src/ImportReport.cpp
)

target_include_directories(audio_collection_core PUBLIC include)

add_executable(audio_collection
    src/main.cpp
)

target_link_libraries(audio_collection PRIVATE audio_collection_core)

enable_testing()

add_executable(audio_collection_tests
    tests/test_main.cpp
)

target_link_libraries(audio_collection_tests
    PRIVATE audio_collection_core Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(audio_collection_tests)
