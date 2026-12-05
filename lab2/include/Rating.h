#ifndef RATING_H
#define RATING_H

#include "Types.h"

#include <string>

class Rating {
private:
    EntityId ratingId;
    EntityId recordingId;
    RatingScore score;
    DateTime ratedAt;
    std::string comment;

public:
    static constexpr RatingScore MIN_SCORE = 1;
    static constexpr RatingScore MAX_SCORE = 5;

    Rating(
        const EntityId& ratingId,
        const EntityId& recordingId,
        RatingScore score,
        const DateTime& ratedAt = "",
        const std::string& comment = ""
    );

    const EntityId& getRatingId() const;
    const EntityId& getRecordingId() const;
    RatingScore getScore() const;
    const DateTime& getRatedAt() const;
    const std::string& getComment() const;

    void updateScore(RatingScore newScore);
    void updateRatedAt(const DateTime& newRatedAt);
    void updateComment(const std::string& newComment);

    bool matchesRecording(const EntityId& id) const;
    bool hasComment() const;
    bool isValid() const;
};

#endif
