#include "GenreService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void GenreService::addGenre(
    AudioCollection& collection,
    const Genre& genre
) const {
    if (!genre.isValid()) {
        throw std::invalid_argument("Cannot add an invalid genre.");
    }

    if (collection.findGenre(genre.getGenreId()) != nullptr) {
        throw AudioCollectionException("A genre with this ID already exists.");
    }

    if (genre.hasParentGenre()
        && collection.findGenre(genre.getParentGenreId()) == nullptr) {
        throw AudioCollectionException("Parent genre was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.addGenre(genre);

    if (!ValidationService().validate(updatedCollection).isValid()) {
        throw AudioCollectionException(
            "Adding this genre would make the collection invalid."
        );
    }

    collection.addGenre(genre);
}

void GenreService::removeGenre(
    AudioCollection& collection,
    const EntityId& genreId
) const {
    if (collection.findGenre(genreId) == nullptr) {
        throw AudioCollectionException("Genre was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.removeGenre(genreId);

    if (!ValidationService().validate(updatedCollection).isValid()) {
        throw AudioCollectionException(
            "Genre cannot be removed because it is still referenced."
        );
    }

    collection.removeGenre(genreId);
}

const Genre* GenreService::findGenre(
    const AudioCollection& collection,
    const EntityId& genreId
) const {
    return collection.findGenre(genreId);
}

const std::vector<Genre>& GenreService::getAllGenres(
    const AudioCollection& collection
) const {
    return collection.getGenres();
}

std::size_t GenreService::getGenreCount(
    const AudioCollection& collection
) const {
    return collection.getGenres().size();
}

Genre& GenreService::requireGenre(
    AudioCollection& collection,
    const EntityId& genreId
) const {
    Genre* genre = collection.findGenre(genreId);

    if (genre == nullptr) {
        throw AudioCollectionException("Genre was not found.");
    }

    return *genre;
}

void GenreService::updateName(
    AudioCollection& collection,
    const EntityId& genreId,
    const std::string& name
) const {
    requireGenre(collection, genreId).updateName(name);
}

void GenreService::updateDescription(
    AudioCollection& collection,
    const EntityId& genreId,
    const std::string& description
) const {
    requireGenre(collection, genreId).updateDescription(description);
}

void GenreService::setParentGenre(
    AudioCollection& collection,
    const EntityId& genreId,
    const EntityId& parentGenreId
) const {
    if (collection.findGenre(parentGenreId) == nullptr) {
        throw AudioCollectionException("Parent genre was not found.");
    }

    AudioCollection updatedCollection = collection;
    Genre* genre = updatedCollection.findGenre(genreId);

    if (genre == nullptr) {
        throw AudioCollectionException("Genre was not found.");
    }

    genre->setParentGenre(parentGenreId);

    if (!ValidationService().validate(updatedCollection).isValid()) {
        throw AudioCollectionException(
            "This parent relationship would make the genre hierarchy invalid."
        );
    }

    requireGenre(collection, genreId).setParentGenre(parentGenreId);
}

void GenreService::removeParentGenre(
    AudioCollection& collection,
    const EntityId& genreId
) const {
    requireGenre(collection, genreId).removeParentGenre();
}

void GenreService::activateGenre(
    AudioCollection& collection,
    const EntityId& genreId
) const {
    requireGenre(collection, genreId).activate();
}

void GenreService::deactivateGenre(
    AudioCollection& collection,
    const EntityId& genreId
) const {
    requireGenre(collection, genreId).deactivate();
}
