#include "TagService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void TagService::addTag(
    AudioCollection& collection,
    const Tag& tag
) const {
    if (!tag.isValid()) {
        throw std::invalid_argument("Cannot add an invalid tag.");
    }

    if (collection.findTag(tag.getTagId()) != nullptr) {
        throw AudioCollectionException("A tag with this ID already exists.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.addTag(tag);

    if (!ValidationService().validate(updatedCollection).isValid()) {
        throw AudioCollectionException(
            "Adding this tag would make the collection invalid."
        );
    }

    collection.addTag(tag);
}

void TagService::removeTag(
    AudioCollection& collection,
    const EntityId& tagId
) const {
    if (collection.findTag(tagId) == nullptr) {
        throw AudioCollectionException("Tag was not found.");
    }

    AudioCollection updatedCollection = collection;
    updatedCollection.removeTag(tagId);

    if (!ValidationService().validate(updatedCollection).isValid()) {
        throw AudioCollectionException(
            "Tag cannot be removed because it is still referenced."
        );
    }

    collection.removeTag(tagId);
}

const Tag* TagService::findTag(
    const AudioCollection& collection,
    const EntityId& tagId
) const {
    return collection.findTag(tagId);
}

const std::vector<Tag>& TagService::getAllTags(
    const AudioCollection& collection
) const {
    return collection.getTags();
}

std::size_t TagService::getTagCount(
    const AudioCollection& collection
) const {
    return collection.getTags().size();
}

Tag& TagService::requireTag(
    AudioCollection& collection,
    const EntityId& tagId
) const {
    Tag* tag = collection.findTag(tagId);

    if (tag == nullptr) {
        throw AudioCollectionException("Tag was not found.");
    }

    return *tag;
}

void TagService::updateName(
    AudioCollection& collection,
    const EntityId& tagId,
    const std::string& name
) const {
    requireTag(collection, tagId).updateName(name);
}

void TagService::updateDescription(
    AudioCollection& collection,
    const EntityId& tagId,
    const std::string& description
) const {
    requireTag(collection, tagId).updateDescription(description);
}

void TagService::updateCategory(
    AudioCollection& collection,
    const EntityId& tagId,
    const std::string& category
) const {
    requireTag(collection, tagId).updateCategory(category);
}

void TagService::activateTag(
    AudioCollection& collection,
    const EntityId& tagId
) const {
    requireTag(collection, tagId).activate();
}

void TagService::deactivateTag(
    AudioCollection& collection,
    const EntityId& tagId
) const {
    requireTag(collection, tagId).deactivate();
}
