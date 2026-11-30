#ifndef EXPORT_SERVICE_H
#define EXPORT_SERVICE_H

#include "AudioCollection.h"
#include "ExportReport.h"

#include <filesystem>

class ExportService {
public:
    ExportReport exportToFile(
        const AudioCollection& collection,
        const std::filesystem::path& destinationFile
    ) const;
};

#endif
