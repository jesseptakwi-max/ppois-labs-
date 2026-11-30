#include "ArtistService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <algorithm>
#include <utility>

void ArtistService::addArtist(
    AudioCollection& collection,
    const Artist& artist
) const {
    if (!artist.isValid()) {
        throw std::invalid_argument("Cannot add an invalid artist.");
    }

    if (collection.findArtist(artist.getArtistId()) != nullptr) {
        throw AudioCollectionException("An artist with this ID already exists.");
    }

    collection.addArtist(artist);
}

void ArtistService::removeArtist(
    AudioCollection& collection,
    const EntityId& artistId
) const {
    if (collection.findArtist(artistId) == nullptr) {
        throw ArtistNotFoundException("Artist was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.removeArtist(artistId);

    const ValidationResult result =
        ValidationService().validate(updatedCollection);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Artist cannot be removed because other entities reference it."
        );
    }

    collection.removeArtist(artistId);
}

const Artist* ArtistService::findArtist(
    const AudioCollection& collection,
    const EntityId& artistId
) const {
    return collection.findArtist(artistId);
}

std::vector<Artist> ArtistService::getActiveArtists(
    const AudioCollection& collection
) const {
    std::vector<Artist> activeArtists;

    for (const Artist& artist : collection.getArtists()) {
        if (artist.isActive()) {
            activeArtists.push_back(artist);
        }
    }

    return activeArtists;
}

const std::vector<Artist>& ArtistService::getAllArtists(
    const AudioCollection& collection
) const {
    return collection.getArtists();
}

std::size_t ArtistService::getArtistCount(
    const AudioCollection& collection
) const {
    return collection.getArtistCount();
}

Artist& ArtistService::requireArtist(
    AudioCollection& collection,
    const EntityId& artistId
) const {
    Artist* artist = collection.findArtist(artistId);

    if (artist == nullptr) {
        throw ArtistNotFoundException("Artist was not found.");
    }

    return *artist;
}

void ArtistService::updateName(
    AudioCollection& collection,
    const EntityId& artistId,
    const std::string& name
) const {
    requireArtist(collection, artistId).updateName(name);
}

void ArtistService::updateBiography(
    AudioCollection& collection,
    const EntityId& artistId,
    const std::string& biography
) const {
    requireArtist(collection, artistId).updateBiography(biography);
}

void ArtistService::updateCountry(
    AudioCollection& collection,
    const EntityId& artistId,
    const std::string& country
) const {
    requireArtist(collection, artistId).updateCountry(country);
}

void ArtistService::updateBirthDate(
    AudioCollection& collection,
    const EntityId& artistId,
    const Date& birthDate
) const {
    requireArtist(collection, artistId).updateBirthDate(birthDate);
}

void ArtistService::updateWebsite(
    AudioCollection& collection,
    const EntityId& artistId,
    const std::string& website
) const {
    requireArtist(collection, artistId).updateWebsite(website);
}

void ArtistService::activateArtist(
    AudioCollection& collection,
    const EntityId& artistId
) const {
    requireArtist(collection, artistId).activate();
}

void ArtistService::deactivateArtist(
    AudioCollection& collection,
    const EntityId& artistId
) const {
    requireArtist(collection, artistId).deactivate();
}
