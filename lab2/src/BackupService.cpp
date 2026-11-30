#include "BackupService.h"

#include "DateTimeUtility.h"
#include "Exceptions.h"
#include "TextFileStorage.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <string>
#include <system_error>

namespace {

bool isBackupFile(const std::filesystem::path& path) {
    const std::string filename = path.filename().string();

    return path.extension() == ".acdb" &&
           filename.rfind("audio_collection_BKP-", 0) == 0;
}

}

BackupRecord BackupService::createBackup(
    const AudioCollection& collection,
    const std::filesystem::path& backupDirectory
) const {
    if (backupDirectory.empty()) {
        throw StorageException("Backup directory cannot be empty.");
    }

    std::error_code error;
    std::filesystem::create_directories(backupDirectory, error);

    if (error) {
        throw StorageException("Could not create the backup directory.");
    }

    const auto timestamp =
        std::chrono::high_resolution_clock::now()
            .time_since_epoch()
            .count();

    const EntityId backupId = "BKP-" + std::to_string(timestamp);

    const std::filesystem::path backupPath =
        backupDirectory /
        ("audio_collection_" + backupId + ".acdb");

    const DateTime createdAt = DateTimeUtility::currentDateTime();

    TextFileStorage().save(collection, backupPath);

    BackupRecord record(
        backupId,
        backupPath,
        createdAt,
        BackupStatus::Successful
    );

    enforceRetention(
        backupDirectory,
        collection.getLibrarySettings().getMaximumBackupCount()
    );

    return record;
}

std::vector<std::filesystem::path> BackupService::listBackups(
    const std::filesystem::path& backupDirectory
) const {
    std::vector<std::filesystem::path> backups;

    if (!std::filesystem::exists(backupDirectory)) {
        return backups;
    }

    std::error_code error;

    for (const auto& entry :
         std::filesystem::directory_iterator(backupDirectory, error)) {
        if (error) {
            throw StorageException("Could not read the backup directory.");
        }

        if (entry.is_regular_file() && isBackupFile(entry.path())) {
            backups.push_back(entry.path());
        }
    }

    std::sort(
        backups.begin(),
        backups.end(),
        [](const auto& left, const auto& right) {
            return std::filesystem::last_write_time(left) >
                   std::filesystem::last_write_time(right);
        }
    );

    return backups;
}

BackupRecord BackupService::restoreBackup(
    AudioCollection& collection,
    const std::filesystem::path& backupPath
) const {
    if (backupPath.empty() || !std::filesystem::is_regular_file(backupPath)) {
        throw StorageException("The requested backup file does not exist.");
    }

    TextFileStorage().load(collection, backupPath);

    const std::string filename = backupPath.stem().string();
    const std::string prefix = "audio_collection_";

    const EntityId backupId = filename.substr(prefix.size());

    return BackupRecord(
        backupId,
        backupPath,
        DateTimeUtility::currentDateTime(),
        BackupStatus::Restored
    );
}

void BackupService::enforceRetention(
    const std::filesystem::path& backupDirectory,
    std::size_t maximumCount
) const {
    if (maximumCount == 0) {
        throw StorageException("Backup retention count must be positive.");
    }

    const auto backups = listBackups(backupDirectory);

    for (std::size_t index = maximumCount; index < backups.size(); ++index) {
        std::error_code error;
        std::filesystem::remove(backups[index], error);

        if (error) {
            throw StorageException("Could not remove an old backup.");
        }
    }
}
