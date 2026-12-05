#ifndef LIBRARY_SETTINGS_H
#define LIBRARY_SETTINGS_H

#include "Types.h"
#include <cstddef>
#include <string>

class LibrarySettings {
private:
    std::string libraryName;
    std::string storageFilePath;
    bool automaticBackupEnabled;
    std::size_t maximumBackupCount;
    bool archivedRecordingsVisible;
    AudioFormat defaultAudioFormat;

public:
    static constexpr std::size_t DEFAULT_BACKUP_COUNT = 5;
    static constexpr std::size_t MAXIMUM_BACKUP_COUNT = 100;

    explicit LibrarySettings(
        const std::string& libraryName = "My Audio Collection",
        const std::string& storageFilePath = "audio_collection.acdb");

    const std::string& getLibraryName() const;
    const std::string& getStorageFilePath() const;
    bool isAutomaticBackupEnabled() const;
    std::size_t getMaximumBackupCount() const;
    bool shouldShowArchivedRecordings() const;
    AudioFormat getDefaultAudioFormat() const;

    void updateLibraryName(const std::string& newName);
    void updateStorageFilePath(const std::string& newPath);
    void enableAutomaticBackup();
    void disableAutomaticBackup();
    void updateMaximumBackupCount(std::size_t newCount);
    void showArchivedRecordings();
    void hideArchivedRecordings();
    void updateDefaultAudioFormat(AudioFormat newFormat);

    bool isValid() const;
};

#endif
