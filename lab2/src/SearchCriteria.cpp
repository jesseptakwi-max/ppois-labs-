#include "SearchCriteria.h"

#include <stdexcept>

namespace {
bool isSupportedFormat(AudioFormat format) {
    switch (format) {
        case AudioFormat::MP3:
        case AudioFormat::WAV:
        case AudioFormat::FLAC:
        case AudioFormat::AAC:
        case AudioFormat::OGG:
        case AudioFormat::M4A:
        case AudioFormat::WMA:
        case AudioFormat::Unknown:
            return true;
    }
    return false;
}
}

const std::string& SearchCriteria::getTextQuery() const {
    return textQuery;
}

const EntityId& SearchCriteria::getArtistId() const {
    return artistId;
}

const EntityId& SearchCriteria::getGenreId() const {
    return genreId;
}

const EntityId& SearchCriteria::getTagId() const {
    return tagId;
}

AudioFormat SearchCriteria::getFormat() const {
    return format;
}

bool SearchCriteria::isFavoritesOnly() const {
    return favoritesOnly;
}

bool SearchCriteria::includesArchived() const {
    return includeArchived;
}

Duration SearchCriteria::getMinimumDuration() const {
    return minimumDuration;
}

Duration SearchCriteria::getMaximumDuration() const {
    return maximumDuration;
}

void SearchCriteria::setTextQuery(const std::string& value) {
    textQuery = value;
}

void SearchCriteria::setArtistId(const EntityId& value) {
    artistId = value;
}

void SearchCriteria::setGenreId(const EntityId& value) {
    genreId = value;
}

void SearchCriteria::setTagId(const EntityId& value) {
    tagId = value;
}

void SearchCriteria::setFormat(AudioFormat value) {
    if (!isSupportedFormat(value)) {
        throw std::invalid_argument("Unsupported audio format filter.");
    }
    format = value;
}

void SearchCriteria::setFavoritesOnly(bool value) {
    favoritesOnly = value;
}

void SearchCriteria::setIncludeArchived(bool value) {
    includeArchived = value;
}

void SearchCriteria::setDurationRange(Duration minimum, Duration maximum) {
    if (minimum < 0 || maximum < 0) {
        throw std::invalid_argument("Duration limits cannot be negative.");
    }
    if (maximum > 0 && minimum > maximum) {
        throw std::invalid_argument("Minimum duration cannot exceed maximum duration.");
    }
    minimumDuration = minimum;
    maximumDuration = maximum;
}

bool SearchCriteria::hasTextQuery() const {
    return !textQuery.empty();
}

bool SearchCriteria::hasArtistFilter() const {
    return !artistId.empty();
}

bool SearchCriteria::hasGenreFilter() const {
    return !genreId.empty();
}

bool SearchCriteria::hasTagFilter() const {
    return !tagId.empty();
}

bool SearchCriteria::hasFormatFilter() const {
    return format != AudioFormat::Unknown;
}

bool SearchCriteria::hasDurationFilter() const {
    return minimumDuration > 0 || maximumDuration > 0;
}

bool SearchCriteria::isEmpty() const {
    return !hasTextQuery() &&
           !hasArtistFilter() &&
           !hasGenreFilter() &&
           !hasTagFilter() &&
           !hasFormatFilter() &&
           !favoritesOnly &&
           !includeArchived &&
           !hasDurationFilter();
}

bool SearchCriteria::isValid() const {
    if (!isSupportedFormat(format)) {
        return false;
    }
    if (minimumDuration < 0 || maximumDuration < 0) {
        return false;
    }
    return maximumDuration == 0 || minimumDuration <= maximumDuration;
}

void SearchCriteria::clear() {
    textQuery.clear();
    artistId.clear();
    genreId.clear();
    tagId.clear();
    format = AudioFormat::Unknown;
    favoritesOnly = false;
    includeArchived = false;
    minimumDuration = 0;
    maximumDuration = 0;
}
