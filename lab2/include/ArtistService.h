#ifndef ARTIST_SERVICE_H
#define ARTIST_SERVICE_H

#include "Artist.h"
#include "AudioCollection.h"

#include <cstddef>
#include <vector>

class ArtistService {
public:
    void addArtist(AudioCollection& collection, const Artist& artist) const;
    void removeArtist(AudioCollection& collection, const EntityId& artistId) const;

    const Artist* findArtist(
        const AudioCollection& collection,
        const EntityId& artistId
    ) const;

    std::vector<Artist> getActiveArtists(
        const AudioCollection& collection
    ) const;

    const std::vector<Artist>& getAllArtists(
        const AudioCollection& collection
    ) const;

    std::size_t getArtistCount(const AudioCollection& collection) const;

    void updateName(
        AudioCollection& collection,
        const EntityId& artistId,
        const std::string& name
    ) const;

    void updateBiography(
        AudioCollection& collection,
        const EntityId& artistId,
        const std::string& biography
    ) const;

    void updateCountry(
        AudioCollection& collection,
        const EntityId& artistId,
        const std::string& country
    ) const;

    void updateBirthDate(
        AudioCollection& collection,
        const EntityId& artistId,
        const Date& birthDate
    ) const;

    void updateWebsite(
        AudioCollection& collection,
        const EntityId& artistId,
        const std::string& website
    ) const;

    void activateArtist(
        AudioCollection& collection,
        const EntityId& artistId
    ) const;

    void deactivateArtist(
        AudioCollection& collection,
        const EntityId& artistId
    ) const;

private:
    Artist& requireArtist(
        AudioCollection& collection,
        const EntityId& artistId
    ) const;
};

#endif
