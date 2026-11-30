#ifndef TAG_SERVICE_H
#define TAG_SERVICE_H

#include "AudioCollection.h"

#include <cstddef>
#include <string>
#include <vector>

class TagService {
public:
    void addTag(AudioCollection& collection, const Tag& tag) const;
    void removeTag(AudioCollection& collection, const EntityId& tagId) const;

    const Tag* findTag(
        const AudioCollection& collection,
        const EntityId& tagId
    ) const;

    const std::vector<Tag>& getAllTags(
        const AudioCollection& collection
    ) const;

    std::size_t getTagCount(const AudioCollection& collection) const;

    void updateName(
        AudioCollection& collection,
        const EntityId& tagId,
        const std::string& name
    ) const;

    void updateDescription(
        AudioCollection& collection,
        const EntityId& tagId,
        const std::string& description
    ) const;

    void updateCategory(
        AudioCollection& collection,
        const EntityId& tagId,
        const std::string& category
    ) const;

    void activateTag(AudioCollection& collection, const EntityId& tagId) const;
    void deactivateTag(AudioCollection& collection, const EntityId& tagId) const;

private:
    Tag& requireTag(AudioCollection& collection, const EntityId& tagId) const;
};

#endif
