#ifndef RATING_SERVICE_H
#define RATING_SERVICE_H

#include "AudioCollection.h"
#include "Rating.h"

#include <cstddef>
#include <vector>

class RatingService {
public:
    void addRating(AudioCollection& collection, const Rating& rating) const;
    void removeRating(AudioCollection& collection, const EntityId& ratingId) const;

    Rating* findRating(AudioCollection& collection, const EntityId& ratingId) const;
    const std::vector<Rating>& getAllRatings(
        const AudioCollection& collection
    ) const;

    std::vector<Rating> findByRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    std::size_t getRatingCount(const AudioCollection& collection) const;
    double getAverageRatingForRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    void updateScore(
        AudioCollection& collection,
        const EntityId& ratingId,
        RatingScore newScore
    ) const;

    void updateRatedAt(
        AudioCollection& collection,
        const EntityId& ratingId,
        const DateTime& newRatedAt
    ) const;

    void updateComment(
        AudioCollection& collection,
        const EntityId& ratingId,
        const std::string& newComment
    ) const;

private:
    Rating& requireRating(
        AudioCollection& collection,
        const EntityId& ratingId
    ) const;

    void replaceRating(
        AudioCollection& collection,
        const Rating& rating
    ) const;
};

#endif
