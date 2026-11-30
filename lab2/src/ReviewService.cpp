#include "ReviewService.h"

#include "Exceptions.h"

#include <stdexcept>

void ReviewService::addReview(
    AudioCollection& collection,
    const Review& review
) const {
    if (!review.isValid()) {
        throw AudioCollectionException("Cannot add an invalid review.");
    }

    if (!collection.findRecording(review.getRecordingId())) {
        throw RecordingNotFoundException(
            "Recording " + review.getRecordingId() + " not found."
        );
    }

    if (collection.findReview(review.getReviewId())) {
        throw AudioCollectionException(
            "Review " + review.getReviewId() + " already exists."
        );
    }

    collection.addReview(review);
}

void ReviewService::removeReview(
    AudioCollection& collection,
    const EntityId& reviewId
) const {
    if (!collection.findReview(reviewId)) {
        throw AudioCollectionException(
            "Review " + reviewId + " not found."
        );
    }

    collection.removeReview(reviewId);
}

Review* ReviewService::findReview(
    AudioCollection& collection,
    const EntityId& reviewId
) const {
    return collection.findReview(reviewId);
}

const std::vector<Review>& ReviewService::getAllReviews(
    const AudioCollection& collection
) const {
    return collection.getReviews();
}

std::vector<Review> ReviewService::findByRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    std::vector<Review> matchingReviews;

    for (const Review& review : collection.getReviews()) {
        if (review.matchesRecording(recordingId)) {
            matchingReviews.push_back(review);
        }
    }

    return matchingReviews;
}

std::vector<Review> ReviewService::getActiveReviews(
    const AudioCollection& collection
) const {
    std::vector<Review> activeReviews;

    for (const Review& review : collection.getReviews()) {
        if (review.isActive()) {
            activeReviews.push_back(review);
        }
    }

    return activeReviews;
}

std::size_t ReviewService::getReviewCount(
    const AudioCollection& collection
) const {
    return collection.getReviews().size();
}

Review& ReviewService::requireReview(
    AudioCollection& collection,
    const EntityId& reviewId
) const {
    Review* review = collection.findReview(reviewId);

    if (!review) {
        throw AudioCollectionException(
            "Review " + reviewId + " not found."
        );
    }

    return *review;
}

void ReviewService::replaceReview(
    AudioCollection& collection,
    const Review& review
) const {
    collection.removeReview(review.getReviewId());
    collection.addReview(review);
}

void ReviewService::updateTitle(
    AudioCollection& collection,
    const EntityId& reviewId,
    const std::string& newTitle
) const {
    Review updatedReview = requireReview(collection, reviewId);

    try {
        updatedReview.updateTitle(newTitle);
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceReview(collection, updatedReview);
}

void ReviewService::updateContent(
    AudioCollection& collection,
    const EntityId& reviewId,
    const std::string& newContent
) const {
    Review updatedReview = requireReview(collection, reviewId);
    updatedReview.updateContent(newContent);
    replaceReview(collection, updatedReview);
}

void ReviewService::updateEditedAt(
    AudioCollection& collection,
    const EntityId& reviewId,
    const DateTime& newUpdatedAt
) const {
    Review updatedReview = requireReview(collection, reviewId);

    try {
        updatedReview.updateEditedAt(newUpdatedAt);
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceReview(collection, updatedReview);
}

void ReviewService::activateReview(
    AudioCollection& collection,
    const EntityId& reviewId
) const {
    Review updatedReview = requireReview(collection, reviewId);
    updatedReview.activate();
    replaceReview(collection, updatedReview);
}

void ReviewService::deactivateReview(
    AudioCollection& collection,
    const EntityId& reviewId
) const {
    Review updatedReview = requireReview(collection, reviewId);
    updatedReview.deactivate();
    replaceReview(collection, updatedReview);
}
