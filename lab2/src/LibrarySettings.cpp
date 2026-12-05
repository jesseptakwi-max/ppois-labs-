#include "LibrarySettings.h"
#include <stdexcept>

LibrarySettings::LibrarySettings(
    const std::string& libraryName,
    const std::string& storageFilePath)
    : libraryName(libraryName),
      storageFilePath(storageFilePath),
      automaticBackupEnabled(false),
      maximumBackupCount(DEFAULT_BACKUP_COUNT),
      archivedRecordingsVisible(false),
      defaultAudioFormat(AudioFormat::MP3) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid library settings.");
    }
}

const std::string& LibrarySettings::getLibraryName() const {
    return libraryName;
}

const std::string& LibrarySettings::getStorageFilePath() const {
    return storageFilePath;
}

bool LibrarySettings::isAutomaticBackupEnabled() const {
    return automaticBackupEnabled;
}

std::size_t LibrarySettings::getMaximumBackupCount() const {
    return maximumBackupCount;
}

bool LibrarySettings::shouldShowArchivedRecordings() const {
    return archivedRecordingsVisible;
}

AudioFormat LibrarySettings::getDefaultAudioFormat() const {
    return defaultAudioFormat;
}

void LibrarySettings::updateLibraryName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Library name cannot be empty.");
    }
    libraryName = newName;
}

void LibrarySettings::updateStorageFilePath(const std::string& newPath) {
    if (newPath.empty()) {
        throw std::invalid_argument("Storage file path cannot be empty.");
    }
    storageFilePath = newPath;
}

void LibrarySettings::enableAutomaticBackup() {
    automaticBackupEnabled = true;
}

void LibrarySettings::disableAutomaticBackup() {
    automaticBackupEnabled = false;
}

void LibrarySettings::updateMaximumBackupCount(std::size_t newCount) {
    if (newCount == 0 || newCount > MAXIMUM_BACKUP_COUNT) {
        throw std::invalid_argument("Backup count is outside the allowed range.");
    }
    maximumBackupCount = newCount;
}

void LibrarySettings::showArchivedRecordings() {
    archivedRecordingsVisible = true;
}

void LibrarySettings::hideArchivedRecordings() {
    archivedRecordingsVisible = false;
}

void LibrarySettings::updateDefaultAudioFormat(AudioFormat newFormat) {
    if (newFormat == AudioFormat::Unknown) {
        throw std::invalid_argument("Default audio format must be supported.");
    }
    defaultAudioFormat = newFormat;
}

bool LibrarySettings::isValid() const {
    return !libraryName.empty() &&
           !storageFilePath.empty() &&
           maximumBackupCount > 0 &&
           maximumBackupCount <= MAXIMUM_BACKUP_COUNT &&
           defaultAudioFormat != AudioFormat::Unknown;
}
