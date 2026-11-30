#ifndef REVIEW_SERVICE_H
#define REVIEW_SERVICE_H

#include "AudioCollection.h"
#include "Review.h"

#include <cstddef>
#include <vector>

class ReviewService {
public:
    void addReview(AudioCollection& collection, const Review& review) const;
    void removeReview(AudioCollection& collection, const EntityId& reviewId) const;

    Review* findReview(
        AudioCollection& collection,
        const EntityId& reviewId
    ) const;

    const std::vector<Review>& getAllReviews(
        const AudioCollection& collection
    ) const;

    std::vector<Review> findByRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    std::vector<Review> getActiveReviews(
        const AudioCollection& collection
    ) const;

    std::size_t getReviewCount(const AudioCollection& collection) const;

    void updateTitle(
        AudioCollection& collection,
        const EntityId& reviewId,
        const std::string& newTitle
    ) const;

    void updateContent(
        AudioCollection& collection,
        const EntityId& reviewId,
        const std::string& newContent
    ) const;

    void updateEditedAt(
        AudioCollection& collection,
        const EntityId& reviewId,
        const DateTime& newUpdatedAt
    ) const;

    void activateReview(
        AudioCollection& collection,
        const EntityId& reviewId
    ) const;

    void deactivateReview(
        AudioCollection& collection,
        const EntityId& reviewId
    ) const;

private:
    Review& requireReview(
        AudioCollection& collection,
        const EntityId& reviewId
    ) const;

    void replaceReview(
        AudioCollection& collection,
        const Review& review
    ) const;
};

#endif
