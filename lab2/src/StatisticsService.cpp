#include "StatisticsService.h"

#include <array>
#include <map>
#include <utility>

namespace {
struct CategoryTotals {
    std::size_t recordingCount = 0;
    std::int64_t totalDuration = 0;
};

struct FormatTotals {
    std::size_t fileCount = 0;
    std::size_t recordingCount = 0;
    FileSize totalFileSize = 0;
};

const std::array<AudioFormat, 8> AUDIO_FORMATS = {
    AudioFormat::MP3,
    AudioFormat::WAV,
    AudioFormat::FLAC,
    AudioFormat::AAC,
    AudioFormat::OGG,
    AudioFormat::M4A,
    AudioFormat::WMA,
    AudioFormat::Unknown
};
}

CollectionStatistics StatisticsService::generateStatistics(
    const AudioCollection& collection
) const {
    std::size_t favorites = 0;
    std::size_t archived = 0;
    std::int64_t recordingDuration = 0;
    std::int64_t ratingTotal = 0;

    std::map<EntityId, CategoryTotals> artistTotals;
    std::map<EntityId, CategoryTotals> genreTotals;
    std::map<int, FormatTotals> formatTotals;

    for (AudioFormat format : AUDIO_FORMATS) {
        formatTotals.emplace(static_cast<int>(format), FormatTotals{});
    }

    for (const AudioFile& file : collection.getAudioFiles()) {
        FormatTotals& totals =
            formatTotals.at(static_cast<int>(file.getFormat()));

        ++totals.fileCount;
        totals.totalFileSize += file.getFileSize();
    }

    for (const AudioRecording& recording : collection.getRecordings()) {
        recordingDuration += recording.getDuration();

        if (recording.isFavorite()) {
            ++favorites;
        }

        if (recording.isArchived()) {
            ++archived;
        }

        for (const EntityId& artistId : recording.getArtistIds()) {
            CategoryTotals& totals = artistTotals[artistId];
            ++totals.recordingCount;
            totals.totalDuration += recording.getDuration();
        }

        for (const EntityId& genreId : recording.getGenreIds()) {
            CategoryTotals& totals = genreTotals[genreId];
            ++totals.recordingCount;
            totals.totalDuration += recording.getDuration();
        }

        if (recording.hasFile()) {
            const AudioFile* file =
                collection.findAudioFile(recording.getFileId());

            if (file != nullptr) {
                ++formatTotals.at(
                    static_cast<int>(file->getFormat())
                ).recordingCount;
            }
        }
    }

    std::vector<FormatStatistics> formats;

    for (AudioFormat format : AUDIO_FORMATS) {
        const FormatTotals& totals =
            formatTotals.at(static_cast<int>(format));

        formats.emplace_back(
            format,
            totals.fileCount,
            totals.recordingCount,
            totals.totalFileSize
        );
    }

    std::vector<ArtistStatistics> artists;

    for (const Artist& artist : collection.getArtists()) {
        const CategoryTotals& totals = artistTotals[artist.getArtistId()];

        artists.emplace_back(
            artist.getArtistId(),
            artist.getName(),
            totals.recordingCount,
            totals.totalDuration
        );
    }

    std::vector<GenreStatistics> genres;

    for (const Genre& genre : collection.getGenres()) {
        const CategoryTotals& totals = genreTotals[genre.getGenreId()];

        genres.emplace_back(
            genre.getGenreId(),
            genre.getName(),
            totals.recordingCount,
            totals.totalDuration
        );
    }

    for (const Rating& rating : collection.getRatings()) {
        ratingTotal += rating.getScore();
    }

    const std::size_t ratingCount = collection.getRatings().size();
    const double averageRating = ratingCount == 0
        ? 0.0
        : static_cast<double>(ratingTotal) /
          static_cast<double>(ratingCount);

    return CollectionStatistics(
        collection.getRecordingCount(),
        collection.getArtistCount(),
        collection.getAlbumCount(),
        favorites,
        archived,
        recordingDuration,
        collection.getListeningHistory().getTotalListeningSeconds(),
        ratingCount,
        averageRating,
        formats,
        artists,
        genres
    );
}
