#include "Genre.h"

#include <stdexcept>

Genre::Genre(
    const EntityId& genreId,
    const std::string& name,
    const std::string& description,
    const EntityId& parentGenreId,
    bool active)
    : genreId(genreId),
      name(name),
      description(description),
      parentGenreId(parentGenreId),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid genre information.");
    }
}

const EntityId& Genre::getGenreId() const {
    return genreId;
}

const std::string& Genre::getName() const {
    return name;
}

const std::string& Genre::getDescription() const {
    return description;
}

const EntityId& Genre::getParentGenreId() const {
    return parentGenreId;
}

bool Genre::isActive() const {
    return active;
}

void Genre::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Genre name cannot be empty.");
    }

    name = newName;
}

void Genre::updateDescription(const std::string& newDescription) {
    description = newDescription;
}

void Genre::setParentGenre(const EntityId& newParentGenreId) {
    if (newParentGenreId.empty() || newParentGenreId == genreId) {
        throw std::invalid_argument("Invalid parent genre ID.");
    }

    parentGenreId = newParentGenreId;
}

void Genre::removeParentGenre() {
    parentGenreId.clear();
}

void Genre::activate() {
    active = true;
}

void Genre::deactivate() {
    active = false;
}

bool Genre::hasParentGenre() const {
    return !parentGenreId.empty();
}

bool Genre::isChildOf(const EntityId& id) const {
    return parentGenreId == id;
}

bool Genre::isValid() const {
    return !genreId.empty() &&
           !name.empty() &&
           (parentGenreId.empty() || parentGenreId != genreId);
}
