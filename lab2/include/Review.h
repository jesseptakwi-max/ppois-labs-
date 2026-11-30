#ifndef REVIEW_H
#define REVIEW_H

#include "Types.h"

#include <string>

class Review {
private:
    EntityId reviewId;
    EntityId recordingId;
    std::string title;
    std::string content;
    DateTime createdAt;
    DateTime updatedAt;
    bool active;

public:
    Review(
        const EntityId& reviewId,
        const EntityId& recordingId,
        const std::string& title,
        const std::string& content,
        const DateTime& createdAt,
        bool active = true
    );

    const EntityId& getReviewId() const;
    const EntityId& getRecordingId() const;
    const std::string& getTitle() const;
    const std::string& getContent() const;
    const DateTime& getCreatedAt() const;
    const DateTime& getUpdatedAt() const;
    bool isActive() const;

    void updateTitle(const std::string& newTitle);
    void updateContent(const std::string& newContent);
    void updateEditedAt(const DateTime& newUpdatedAt);

    void activate();
    void deactivate();

    bool matchesRecording(const EntityId& id) const;
    bool hasContent() const;
    bool hasBeenEdited() const;
    bool isValid() const;
};

#endif
