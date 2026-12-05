#ifndef GENRE_SERVICE_H
#define GENRE_SERVICE_H

#include "AudioCollection.h"

#include <cstddef>
#include <string>
#include <vector>

class GenreService {
public:
    void addGenre(AudioCollection& collection, const Genre& genre) const;
    void removeGenre(AudioCollection& collection, const EntityId& genreId) const;

    const Genre* findGenre(
        const AudioCollection& collection,
        const EntityId& genreId
    ) const;

    const std::vector<Genre>& getAllGenres(
        const AudioCollection& collection
    ) const;

    std::size_t getGenreCount(const AudioCollection& collection) const;

    void updateName(
        AudioCollection& collection,
        const EntityId& genreId,
        const std::string& name
    ) const;

    void updateDescription(
        AudioCollection& collection,
        const EntityId& genreId,
        const std::string& description
    ) const;

    void setParentGenre(
        AudioCollection& collection,
        const EntityId& genreId,
        const EntityId& parentGenreId
    ) const;

    void removeParentGenre(
        AudioCollection& collection,
        const EntityId& genreId
    ) const;

    void activateGenre(AudioCollection& collection, const EntityId& genreId) const;
    void deactivateGenre(AudioCollection& collection, const EntityId& genreId) const;

private:
    Genre& requireGenre(AudioCollection& collection, const EntityId& genreId) const;
};

#endif
