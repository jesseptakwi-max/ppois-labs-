#ifndef EXPORT_REPORT_H
#define EXPORT_REPORT_H

#include <cstddef>
#include <filesystem>

class ExportReport {
private:
    std::filesystem::path destinationFile;
    std::size_t exportedEntityCount;

public:
    ExportReport(
        const std::filesystem::path& destinationFile,
        std::size_t exportedEntityCount
    );

    const std::filesystem::path& getDestinationFile() const;
    std::size_t getExportedEntityCount() const;
    bool isSuccessful() const;
};

#endif
