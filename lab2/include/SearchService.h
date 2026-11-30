#ifndef SEARCH_SERVICE_H
#define SEARCH_SERVICE_H

#include "AudioCollection.h"
#include "SearchCriteria.h"
#include "SearchResult.h"

class SearchService {
public:
    SearchResult search(
        const AudioCollection& collection,
        const SearchCriteria& criteria
    ) const;
};

#endif
