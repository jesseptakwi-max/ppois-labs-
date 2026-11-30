#ifndef IMPORT_SERVICE_H
#define IMPORT_SERVICE_H

#include "AudioCollection.h"
#include "ImportReport.h"

#include <filesystem>

class ImportService {
public:
    ImportReport importFromFile(
        AudioCollection& collection,
        const std::filesystem::path& sourceFile
    ) const;
};

#endif
