#ifndef STATISTICS_SERVICE_H
#define STATISTICS_SERVICE_H

#include "AudioCollection.h"
#include "Statistics.h"

class StatisticsService {
public:
    CollectionStatistics generateStatistics(
        const AudioCollection& collection
    ) const;
};

#endif
