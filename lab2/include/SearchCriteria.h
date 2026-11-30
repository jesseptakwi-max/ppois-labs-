#ifndef SEARCH_CRITERIA_H
#define SEARCH_CRITERIA_H

#include "Types.h"

#include <string>

class SearchCriteria {
private:
    std::string textQuery;
    EntityId artistId;
    EntityId genreId;
    EntityId tagId;
    AudioFormat format = AudioFormat::Unknown;
    bool favoritesOnly = false;
    bool includeArchived = false;
    Duration minimumDuration = 0;
    Duration maximumDuration = 0;

public:
    const std::string& getTextQuery() const;
    const EntityId& getArtistId() const;
    const EntityId& getGenreId() const;
    const EntityId& getTagId() const;
    AudioFormat getFormat() const;
    bool isFavoritesOnly() const;
    bool includesArchived() const;
    Duration getMinimumDuration() const;
    Duration getMaximumDuration() const;

    void setTextQuery(const std::string& value);
    void setArtistId(const EntityId& value);
    void setGenreId(const EntityId& value);
    void setTagId(const EntityId& value);
    void setFormat(AudioFormat value);
    void setFavoritesOnly(bool value);
    void setIncludeArchived(bool value);
    void setDurationRange(Duration minimum, Duration maximum);

    bool hasTextQuery() const;
    bool hasArtistFilter() const;
    bool hasGenreFilter() const;
    bool hasTagFilter() const;
    bool hasFormatFilter() const;
    bool hasDurationFilter() const;
    bool isEmpty() const;
    bool isValid() const;

    void clear();
};

#endif
