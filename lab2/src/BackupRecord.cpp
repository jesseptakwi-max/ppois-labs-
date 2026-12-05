#include "BackupRecord.h"

#include "DateTimeUtility.h"

#include <stdexcept>

BackupRecord::BackupRecord(
    const EntityId& backupId,
    const std::filesystem::path& backupPath,
    const DateTime& createdAt,
    BackupStatus status
)
    : backupId(backupId),
      backupPath(backupPath),
      createdAt(createdAt),
      status(status) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid backup record.");
    }
}

const EntityId& BackupRecord::getBackupId() const {
    return backupId;
}

const std::filesystem::path& BackupRecord::getBackupPath() const {
    return backupPath;
}

const DateTime& BackupRecord::getCreatedAt() const {
    return createdAt;
}

BackupStatus BackupRecord::getStatus() const {
    return status;
}

bool BackupRecord::isSuccessful() const {
    return status == BackupStatus::Successful;
}

bool BackupRecord::isRestored() const {
    return status == BackupStatus::Restored;
}

void BackupRecord::markRestored() {
    status = BackupStatus::Restored;
}

bool BackupRecord::isValid() const {
    const bool validStatus =
        status == BackupStatus::Successful ||
        status == BackupStatus::Failed ||
        status == BackupStatus::Restored;

    return !backupId.empty() &&
           !backupPath.empty() &&
           DateTimeUtility::validateDateTime(createdAt) &&
           validStatus;
}
