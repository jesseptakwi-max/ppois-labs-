#include "ExportReport.h"

#include <stdexcept>

ExportReport::ExportReport(
    const std::filesystem::path& destinationFile,
    std::size_t exportedEntityCount
) : destinationFile(destinationFile),
    exportedEntityCount(exportedEntityCount) {
    if (this->destinationFile.empty()) {
        throw std::invalid_argument("Export destination cannot be empty.");
    }
}

const std::filesystem::path& ExportReport::getDestinationFile() const {
    return destinationFile;
}

std::size_t ExportReport::getExportedEntityCount() const {
    return exportedEntityCount;
}

bool ExportReport::isSuccessful() const {
    return true;
}
