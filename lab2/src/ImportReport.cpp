#include "ImportReport.h"

#include <stdexcept>

ImportReport::ImportReport(
    const std::filesystem::path& sourceFile,
    std::size_t importedEntityCount
) : sourceFile(sourceFile),
    importedEntityCount(importedEntityCount) {
    if (this->sourceFile.empty()) {
        throw std::invalid_argument("Import source file cannot be empty.");
    }
}

const std::filesystem::path& ImportReport::getSourceFile() const {
    return sourceFile;
}

std::size_t ImportReport::getImportedEntityCount() const {
    return importedEntityCount;
}

bool ImportReport::isSuccessful() const {
    return true;
}
