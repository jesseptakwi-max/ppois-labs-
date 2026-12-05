#include "Tag.h"

#include <stdexcept>

Tag::Tag(
    const EntityId& tagId,
    const std::string& name,
    const std::string& description,
    const std::string& category,
    bool active)
    : tagId(tagId),
      name(name),
      description(description),
      category(category),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid tag information.");
    }
}

const EntityId& Tag::getTagId() const {
    return tagId;
}

const std::string& Tag::getName() const {
    return name;
}

const std::string& Tag::getDescription() const {
    return description;
}

const std::string& Tag::getCategory() const {
    return category;
}

bool Tag::isActive() const {
    return active;
}

void Tag::updateName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Tag name cannot be empty.");
    }

    name = newName;
}

void Tag::updateDescription(const std::string& newDescription) {
    description = newDescription;
}

void Tag::updateCategory(const std::string& newCategory) {
    category = newCategory;
}

void Tag::activate() {
    active = true;
}

void Tag::deactivate() {
    active = false;
}

bool Tag::hasDescription() const {
    return !description.empty();
}

bool Tag::hasCategory() const {
    return !category.empty();
}

bool Tag::belongsToCategory(const std::string& value) const {
    return category == value;
}

bool Tag::isValid() const {
    return !tagId.empty() && !name.empty();
}
