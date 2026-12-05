#include "AudioMetadata.h"

#include <stdexcept>

AudioMetadata::AudioMetadata(const EntityId& metadataId,
                             const std::string& title,
                             const std::string& subtitle,
                             const std::string& copyright,
                             const std::string& publisher,
                             const std::string& composer,
                             int year,
                             const std::string& comments)
    : metadataId(metadataId),
      title(title),
      subtitle(subtitle),
      copyright(copyright),
      publisher(publisher),
      composer(composer),
      year(year),
      comments(comments) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid audio metadata.");
    }
}

const EntityId& AudioMetadata::getMetadataId() const {
    return metadataId;
}

const std::string& AudioMetadata::getTitle() const {
    return title;
}

const std::string& AudioMetadata::getSubtitle() const {
    return subtitle;
}

const std::string& AudioMetadata::getCopyright() const {
    return copyright;
}

const std::string& AudioMetadata::getPublisher() const {
    return publisher;
}

const std::string& AudioMetadata::getComposer() const {
    return composer;
}

int AudioMetadata::getYear() const {
    return year;
}

const std::string& AudioMetadata::getComments() const {
    return comments;
}

void AudioMetadata::updateTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Metadata title cannot be empty.");
    }

    title = newTitle;
}

void AudioMetadata::updateSubtitle(const std::string& newSubtitle) {
    subtitle = newSubtitle;
}

void AudioMetadata::updateCopyright(const std::string& newCopyright) {
    copyright = newCopyright;
}

void AudioMetadata::updatePublisher(const std::string& newPublisher) {
    publisher = newPublisher;
}

void AudioMetadata::updateComposer(const std::string& newComposer) {
    composer = newComposer;
}

void AudioMetadata::updateYear(int newYear) {
    if (newYear != 0 && (newYear < 1000 || newYear > 9999)) {
        throw std::invalid_argument("Metadata year must be valid.");
    }

    year = newYear;
}

void AudioMetadata::updateComments(const std::string& newComments) {
    comments = newComments;
}

bool AudioMetadata::hasPublisher() const {
    return !publisher.empty();
}

bool AudioMetadata::hasComposer() const {
    return !composer.empty();
}

bool AudioMetadata::hasCopyright() const {
    return !copyright.empty();
}

bool AudioMetadata::hasReleaseYear() const {
    return year != 0;
}

bool AudioMetadata::isValid() const {
    return !metadataId.empty() &&
           !title.empty() &&
           (year == 0 || (year >= 1000 && year <= 9999));
}
