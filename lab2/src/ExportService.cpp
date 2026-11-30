#include "ExportService.h"

#include "Exceptions.h"
#include "TextFileStorage.h"

#include <exception>
#include <string>

namespace {
std::size_t countEntities(const AudioCollection& collection) {
    return collection.getRecordings().size()
        + collection.getAudioFiles().size()
        + collection.getMetadata().size()
        + collection.getArtists().size()
        + collection.getContributors().size()
        + collection.getContributions().size()
        + collection.getAlbums().size()
        + collection.getGenres().size()
        + collection.getTags().size()
        + collection.getCollectionGroups().size()
        + collection.getPlaylists().size()
        + collection.getRatings().size()
        + collection.getReviews().size()
        + collection.getListeningHistory().getSessionCount();
}
}

ExportReport ExportService::exportToFile(
    const AudioCollection& collection,
    const std::filesystem::path& destinationFile
) const {
    if (destinationFile.empty()) {
        throw ExportException("Export destination cannot be empty.");
    }

    try {
        TextFileStorage().save(collection, destinationFile);

        return ExportReport(
            destinationFile,
            countEntities(collection)
        );
    } catch (const std::exception& error) {
        throw ExportException(
            std::string("Export failed: ") + error.what()
        );
    }
}
