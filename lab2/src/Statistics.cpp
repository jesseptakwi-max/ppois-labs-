#include "Statistics.h"

FormatStatistics::FormatStatistics(
    AudioFormat formatValue,
    std::size_t files,
    std::size_t recordings,
    FileSize bytes
) : format(formatValue),
    fileCount(files),
    recordingCount(recordings),
    totalFileSize(bytes) {}

AudioFormat FormatStatistics::getFormat() const {
    return format;
}

std::size_t FormatStatistics::getFileCount() const {
    return fileCount;
}

std::size_t FormatStatistics::getRecordingCount() const {
    return recordingCount;
}

FileSize FormatStatistics::getTotalFileSize() const {
    return totalFileSize;
}

ArtistStatistics::ArtistStatistics(
    const EntityId& id,
    const std::string& name,
    std::size_t recordings,
    std::int64_t duration
) : artistId(id),
    artistName(name),
    recordingCount(recordings),
    totalDuration(duration) {}

const EntityId& ArtistStatistics::getArtistId() const {
    return artistId;
}

const std::string& ArtistStatistics::getArtistName() const {
    return artistName;
}

std::size_t ArtistStatistics::getRecordingCount() const {
    return recordingCount;
}

std::int64_t ArtistStatistics::getTotalDuration() const {
    return totalDuration;
}

GenreStatistics::GenreStatistics(
    const EntityId& id,
    const std::string& name,
    std::size_t recordings,
    std::int64_t duration
) : genreId(id),
    genreName(name),
    recordingCount(recordings),
    totalDuration(duration) {}

const EntityId& GenreStatistics::getGenreId() const {
    return genreId;
}

const std::string& GenreStatistics::getGenreName() const {
    return genreName;
}

std::size_t GenreStatistics::getRecordingCount() const {
    return recordingCount;
}

std::int64_t GenreStatistics::getTotalDuration() const {
    return totalDuration;
}

CollectionStatistics::CollectionStatistics(
    std::size_t recordings,
    std::size_t artists,
    std::size_t albums,
    std::size_t favorites,
    std::size_t archived,
    std::int64_t recordingDuration,
    std::int64_t listeningSeconds,
    std::size_t ratings,
    double ratingAverage,
    const std::vector<FormatStatistics>& formats,
    const std::vector<ArtistStatistics>& artistResults,
    const std::vector<GenreStatistics>& genreResults
) : recordingCount(recordings),
    artistCount(artists),
    albumCount(albums),
    favoriteCount(favorites),
    archivedCount(archived),
    totalRecordingDuration(recordingDuration),
    totalListeningSeconds(listeningSeconds),
    ratingCount(ratings),
    averageRating(ratingAverage),
    formatStatistics(formats),
    artistStatistics(artistResults),
    genreStatistics(genreResults) {}

std::size_t CollectionStatistics::getRecordingCount() const {
    return recordingCount;
}

std::size_t CollectionStatistics::getArtistCount() const {
    return artistCount;
}

std::size_t CollectionStatistics::getAlbumCount() const {
    return albumCount;
}

std::size_t CollectionStatistics::getFavoriteCount() const {
    return favoriteCount;
}

std::size_t CollectionStatistics::getArchivedCount() const {
    return archivedCount;
}

std::int64_t CollectionStatistics::getTotalRecordingDuration() const {
    return totalRecordingDuration;
}

std::int64_t CollectionStatistics::getTotalListeningSeconds() const {
    return totalListeningSeconds;
}

std::size_t CollectionStatistics::getRatingCount() const {
    return ratingCount;
}

double CollectionStatistics::getAverageRating() const {
    return averageRating;
}

const std::vector<FormatStatistics>&
CollectionStatistics::getFormatStatistics() const {
    return formatStatistics;
}

const std::vector<ArtistStatistics>&
CollectionStatistics::getArtistStatistics() const {
    return artistStatistics;
}

const std::vector<GenreStatistics>&
CollectionStatistics::getGenreStatistics() const {
    return genreStatistics;
}
