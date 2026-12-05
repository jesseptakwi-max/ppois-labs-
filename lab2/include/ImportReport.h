#ifndef IMPORT_REPORT_H
#define IMPORT_REPORT_H

#include <cstddef>
#include <filesystem>

class ImportReport {
private:
    std::filesystem::path sourceFile;
    std::size_t importedEntityCount;

public:
    ImportReport(
        const std::filesystem::path& sourceFile,
        std::size_t importedEntityCount
    );

    const std::filesystem::path& getSourceFile() const;
    std::size_t getImportedEntityCount() const;
    bool isSuccessful() const;
};

#endif
