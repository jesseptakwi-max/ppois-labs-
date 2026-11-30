#ifndef BACKUP_RECORD_H
#define BACKUP_RECORD_H

#include "Types.h"

#include <filesystem>
#include <string>

class BackupRecord {
private:
    EntityId backupId;
    std::filesystem::path backupPath;
    DateTime createdAt;
    BackupStatus status;

public:
    BackupRecord(
        const EntityId& backupId,
        const std::filesystem::path& backupPath,
        const DateTime& createdAt,
        BackupStatus status = BackupStatus::Successful
    );

    const EntityId& getBackupId() const;
    const std::filesystem::path& getBackupPath() const;
    const DateTime& getCreatedAt() const;
    BackupStatus getStatus() const;

    bool isSuccessful() const;
    bool isRestored() const;
    void markRestored();

    bool isValid() const;
};

#endif
