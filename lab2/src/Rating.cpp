#include "Rating.h"
#include "DateTimeUtility.h"

#include <stdexcept>

Rating::Rating(
    const EntityId& ratingId,
    const EntityId& recordingId,
    RatingScore score,
    const DateTime& ratedAt,
    const std::string& comment)
    : ratingId(ratingId),
      recordingId(recordingId),
      score(score),
      ratedAt(ratedAt),
      comment(comment) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid rating information.");
    }
}

const EntityId& Rating::getRatingId() const {
    return ratingId;
}

const EntityId& Rating::getRecordingId() const {
    return recordingId;
}

RatingScore Rating::getScore() const {
    return score;
}

const DateTime& Rating::getRatedAt() const {
    return ratedAt;
}

const std::string& Rating::getComment() const {
    return comment;
}

void Rating::updateScore(RatingScore newScore) {
    if (newScore < MIN_SCORE || newScore > MAX_SCORE) {
        throw std::invalid_argument("Rating must be between 1 and 5.");
    }

    score = newScore;
}

void Rating::updateRatedAt(const DateTime& newRatedAt) {
    if (!newRatedAt.empty() &&
        !DateTimeUtility::validateDateTime(newRatedAt)) {
        throw std::invalid_argument("Invalid rating date and time.");
    }

    ratedAt = newRatedAt;
}

void Rating::updateComment(const std::string& newComment) {
    comment = newComment;
}

bool Rating::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool Rating::hasComment() const {
    return !comment.empty();
}

bool Rating::isValid() const {
    return !ratingId.empty() &&
           !recordingId.empty() &&
           score >= MIN_SCORE &&
           score <= MAX_SCORE &&
           (ratedAt.empty() ||
            DateTimeUtility::validateDateTime(ratedAt));
}
