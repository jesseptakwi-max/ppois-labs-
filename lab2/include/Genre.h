#ifndef GENRE_H
#define GENRE_H

#include "Types.h"

#include <string>

class Genre {
private:
    EntityId genreId;
    std::string name;
    std::string description;
    EntityId parentGenreId;
    bool active;

public:
    Genre(const EntityId& genreId,
          const std::string& name,
          const std::string& description = "",
          const EntityId& parentGenreId = "",
          bool active = true);

    const EntityId& getGenreId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const EntityId& getParentGenreId() const;
    bool isActive() const;

    void updateName(const std::string& newName);
    void updateDescription(const std::string& newDescription);
    void setParentGenre(const EntityId& newParentGenreId);
    void removeParentGenre();

    void activate();
    void deactivate();

    bool hasParentGenre() const;
    bool isChildOf(const EntityId& id) const;
    bool isValid() const;
};

#endif
