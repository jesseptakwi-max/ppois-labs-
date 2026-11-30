#ifndef STATISTICS_H
#define STATISTICS_H

#include "Types.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class FormatStatistics {
private:
    AudioFormat format;
    std::size_t fileCount;
    std::size_t recordingCount;
    FileSize totalFileSize;

public:
    FormatStatistics(AudioFormat format,
                     std::size_t fileCount,
                     std::size_t recordingCount,
                     FileSize totalFileSize);

    AudioFormat getFormat() const;
    std::size_t getFileCount() const;
    std::size_t getRecordingCount() const;
    FileSize getTotalFileSize() const;
};

class ArtistStatistics {
private:
    EntityId artistId;
    std::string artistName;
    std::size_t recordingCount;
    std::int64_t totalDuration;

public:
    ArtistStatistics(const EntityId& artistId,
                     const std::string& artistName,
                     std::size_t recordingCount,
                     std::int64_t totalDuration);

    const EntityId& getArtistId() const;
    const std::string& getArtistName() const;
    std::size_t getRecordingCount() const;
    std::int64_t getTotalDuration() const;
};

class GenreStatistics {
private:
    EntityId genreId;
    std::string genreName;
    std::size_t recordingCount;
    std::int64_t totalDuration;

public:
    GenreStatistics(const EntityId& genreId,
                    const std::string& genreName,
                    std::size_t recordingCount,
                    std::int64_t totalDuration);

    const EntityId& getGenreId() const;
    const std::string& getGenreName() const;
    std::size_t getRecordingCount() const;
    std::int64_t getTotalDuration() const;
};

class CollectionStatistics {
private:
    std::size_t recordingCount;
    std::size_t artistCount;
    std::size_t albumCount;
    std::size_t favoriteCount;
    std::size_t archivedCount;
    std::int64_t totalRecordingDuration;
    std::int64_t totalListeningSeconds;
    std::size_t ratingCount;
    double averageRating;
    std::vector<FormatStatistics> formatStatistics;
    std::vector<ArtistStatistics> artistStatistics;
    std::vector<GenreStatistics> genreStatistics;

public:
    CollectionStatistics(
        std::size_t recordingCount,
        std::size_t artistCount,
        std::size_t albumCount,
        std::size_t favoriteCount,
        std::size_t archivedCount,
        std::int64_t totalRecordingDuration,
        std::int64_t totalListeningSeconds,
        std::size_t ratingCount,
        double averageRating,
        const std::vector<FormatStatistics>& formatStatistics,
        const std::vector<ArtistStatistics>& artistStatistics,
        const std::vector<GenreStatistics>& genreStatistics
    );

    std::size_t getRecordingCount() const;
    std::size_t getArtistCount() const;
    std::size_t getAlbumCount() const;
    std::size_t getFavoriteCount() const;
    std::size_t getArchivedCount() const;
    std::int64_t getTotalRecordingDuration() const;
    std::int64_t getTotalListeningSeconds() const;
    std::size_t getRatingCount() const;
    double getAverageRating() const;

    const std::vector<FormatStatistics>& getFormatStatistics() const;
    const std::vector<ArtistStatistics>& getArtistStatistics() const;
    const std::vector<GenreStatistics>& getGenreStatistics() const;
};

#endif
