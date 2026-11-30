#ifndef BACKUP_SERVICE_H
#define BACKUP_SERVICE_H

#include "AudioCollection.h"
#include "BackupRecord.h"

#include <cstddef>
#include <filesystem>
#include <vector>

class BackupService {
public:
    BackupRecord createBackup(
        const AudioCollection& collection,
        const std::filesystem::path& backupDirectory
    ) const;

    std::vector<std::filesystem::path> listBackups(
        const std::filesystem::path& backupDirectory
    ) const;

    BackupRecord restoreBackup(
        AudioCollection& collection,
        const std::filesystem::path& backupPath
    ) const;

    void enforceRetention(
        const std::filesystem::path& backupDirectory,
        std::size_t maximumCount
    ) const;
};

#endif
