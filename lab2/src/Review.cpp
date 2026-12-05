#include "Review.h"
#include "DateTimeUtility.h"

#include <stdexcept>

Review::Review(
    const EntityId& reviewId,
    const EntityId& recordingId,
    const std::string& title,
    const std::string& content,
    const DateTime& createdAt,
    bool active)
    : reviewId(reviewId),
      recordingId(recordingId),
      title(title),
      content(content),
      createdAt(createdAt),
      updatedAt(createdAt),
      active(active) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid review information.");
    }
}

const EntityId& Review::getReviewId() const {
    return reviewId;
}

const EntityId& Review::getRecordingId() const {
    return recordingId;
}

const std::string& Review::getTitle() const {
    return title;
}

const std::string& Review::getContent() const {
    return content;
}

const DateTime& Review::getCreatedAt() const {
    return createdAt;
}

const DateTime& Review::getUpdatedAt() const {
    return updatedAt;
}

bool Review::isActive() const {
    return active;
}

void Review::updateTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Review title cannot be empty.");
    }

    title = newTitle;
}

void Review::updateContent(const std::string& newContent) {
    content = newContent;
}

void Review::updateEditedAt(const DateTime& newUpdatedAt) {
    if (!DateTimeUtility::validateDateTime(newUpdatedAt) ||
        newUpdatedAt < createdAt) {
        throw std::invalid_argument("Invalid review update date and time.");
    }

    updatedAt = newUpdatedAt;
}

void Review::activate() {
    active = true;
}

void Review::deactivate() {
    active = false;
}

bool Review::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool Review::hasContent() const {
    return !content.empty();
}

bool Review::hasBeenEdited() const {
    return updatedAt != createdAt;
}

bool Review::isValid() const {
    return !reviewId.empty() &&
           !recordingId.empty() &&
           !title.empty() &&
           DateTimeUtility::validateDateTime(createdAt) &&
           DateTimeUtility::validateDateTime(updatedAt) &&
           updatedAt >= createdAt;
}
