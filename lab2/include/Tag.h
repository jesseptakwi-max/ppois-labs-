#ifndef TAG_H
#define TAG_H

#include "Types.h"

#include <string>

class Tag {
private:
    EntityId tagId;
    std::string name;
    std::string description;
    std::string category;
    bool active;

public:
    Tag(const EntityId& tagId,
        const std::string& name,
        const std::string& description = "",
        const std::string& category = "",
        bool active = true);

    const EntityId& getTagId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::string& getCategory() const;
    bool isActive() const;

    void updateName(const std::string& newName);
    void updateDescription(const std::string& newDescription);
    void updateCategory(const std::string& newCategory);

    void activate();
    void deactivate();

    bool hasDescription() const;
    bool hasCategory() const;
    bool belongsToCategory(const std::string& value) const;
    bool isValid() const;
};

#endif
