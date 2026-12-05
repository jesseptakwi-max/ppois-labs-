#include "ImportService.h"

#include "Exceptions.h"
#include "TextFileStorage.h"
#include "ValidationService.h"

#include <exception>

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

void mergeCollections(
    AudioCollection& destination,
    const AudioCollection& source
) {
    for (const auto& item : source.getAudioFiles()) {
        destination.addAudioFile(item);
    }
    for (const auto& item : source.getMetadata()) {
        destination.addMetadata(item);
    }
    for (const auto& item : source.getArtists()) {
        destination.addArtist(item);
    }
    for (const auto& item : source.getContributors()) {
        destination.addContributor(item);
    }
    for (const auto& item : source.getRecordings()) {
        destination.addRecording(item);
    }
    for (const auto& item : source.getContributions()) {
        destination.addContribution(item);
    }
    for (const auto& item : source.getAlbums()) {
        destination.addAlbum(item);
    }
    for (const auto& item : source.getGenres()) {
        destination.addGenre(item);
    }
    for (const auto& item : source.getTags()) {
        destination.addTag(item);
    }
    for (const auto& item : source.getCollectionGroups()) {
        destination.addCollectionGroup(item);
    }
    for (const auto& item : source.getPlaylists()) {
        destination.addPlaylist(item);
    }
    for (const auto& item : source.getRatings()) {
        destination.addRating(item);
    }
    for (const auto& item : source.getReviews()) {
        destination.addReview(item);
    }
    for (const auto& item : source.getListeningHistory().getSessions()) {
        destination.getListeningHistory().addSession(item);
    }
}
}

ImportReport ImportService::importFromFile(
    AudioCollection& collection,
    const std::filesystem::path& sourceFile
) const {
    if (sourceFile.empty()) {
        throw ImportException("Import source file cannot be empty.");
    }

    try {
        AudioCollection imported;
        TextFileStorage storage;
        storage.load(imported, sourceFile);

        AudioCollection merged = collection;
        mergeCollections(merged, imported);

        ValidationResult validation =
            ValidationService().validate(merged);

        if (validation.hasErrors()) {
            throw ImportException(
                "Import rejected because merged collection has invalid relationships."
            );
        }

        const std::size_t importedCount = countEntities(imported);
        collection = std::move(merged);

        return ImportReport(sourceFile, importedCount);
    } catch (const ImportException&) {
        throw;
    } catch (const std::exception& error) {
        throw ImportException(
            std::string("Import failed: ") + error.what()
        );
    }
}
