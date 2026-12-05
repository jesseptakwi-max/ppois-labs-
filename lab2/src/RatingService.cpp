#include "RatingService.h"

#include "Exceptions.h"

#include <stdexcept>

void RatingService::addRating(
    AudioCollection& collection,
    const Rating& rating
) const {
    if (!rating.isValid()) {
        throw InvalidRatingException("Cannot add an invalid rating.");
    }

    if (!collection.findRecording(rating.getRecordingId())) {
        throw RecordingNotFoundException(
            "Recording " + rating.getRecordingId() + " not found."
        );
    }

    if (collection.findRating(rating.getRatingId())) {
        throw InvalidRatingException(
            "Rating " + rating.getRatingId() + " already exists."
        );
    }

    collection.addRating(rating);
}

void RatingService::removeRating(
    AudioCollection& collection,
    const EntityId& ratingId
) const {
    if (!collection.findRating(ratingId)) {
        throw InvalidRatingException("Rating " + ratingId + " not found.");
    }

    collection.removeRating(ratingId);
}

Rating* RatingService::findRating(
    AudioCollection& collection,
    const EntityId& ratingId
) const {
    return collection.findRating(ratingId);
}

const std::vector<Rating>& RatingService::getAllRatings(
    const AudioCollection& collection
) const {
    return collection.getRatings();
}

std::vector<Rating> RatingService::findByRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    std::vector<Rating> matchingRatings;

    for (const Rating& rating : collection.getRatings()) {
        if (rating.matchesRecording(recordingId)) {
            matchingRatings.push_back(rating);
        }
    }

    return matchingRatings;
}

std::size_t RatingService::getRatingCount(
    const AudioCollection& collection
) const {
    return collection.getRatings().size();
}

double RatingService::getAverageRatingForRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    const std::vector<Rating> matchingRatings =
        findByRecording(collection, recordingId);

    if (matchingRatings.empty()) {
        return 0.0;
    }

    int totalScore = 0;

    for (const Rating& rating : matchingRatings) {
        totalScore += rating.getScore();
    }

    return static_cast<double>(totalScore) /
           static_cast<double>(matchingRatings.size());
}

Rating& RatingService::requireRating(
    AudioCollection& collection,
    const EntityId& ratingId
) const {
    Rating* rating = collection.findRating(ratingId);

    if (!rating) {
        throw InvalidRatingException("Rating " + ratingId + " not found.");
    }

    return *rating;
}

void RatingService::replaceRating(
    AudioCollection& collection,
    const Rating& rating
) const {
    collection.removeRating(rating.getRatingId());
    collection.addRating(rating);
}

void RatingService::updateScore(
    AudioCollection& collection,
    const EntityId& ratingId,
    RatingScore newScore
) const {
    Rating updatedRating = requireRating(collection, ratingId);

    try {
        updatedRating.updateScore(newScore);
    } catch (const std::exception& error) {
        throw InvalidRatingException(error.what());
    }

    replaceRating(collection, updatedRating);
}

void RatingService::updateRatedAt(
    AudioCollection& collection,
    const EntityId& ratingId,
    const DateTime& newRatedAt
) const {
    Rating updatedRating = requireRating(collection, ratingId);

    try {
        updatedRating.updateRatedAt(newRatedAt);
    } catch (const std::exception& error) {
        throw InvalidRatingException(error.what());
    }

    replaceRating(collection, updatedRating);
}

void RatingService::updateComment(
    AudioCollection& collection,
    const EntityId& ratingId,
    const std::string& newComment
) const {
    Rating updatedRating = requireRating(collection, ratingId);
    updatedRating.updateComment(newComment);
    replaceRating(collection, updatedRating);
}
