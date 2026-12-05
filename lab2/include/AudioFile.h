#ifndef AUDIO_FILE_H
#define AUDIO_FILE_H

#include "Types.h"

#include <filesystem>
#include <string>

class AudioFile {
private:
    EntityId fileId;
    std::filesystem::path filePath;
    std::string fileName;
    AudioFormat format;
    FileSize fileSize;
    int bitrate;
    int sampleRate;
    int channels;

    void updateFileName();

public:
    AudioFile(const EntityId& fileId,
              const std::filesystem::path& filePath,
              AudioFormat format,
              FileSize fileSize = 0,
              int bitrate = 0,
              int sampleRate = 0,
              int channels = 0);

    const EntityId& getFileId() const;
    const std::filesystem::path& getFilePath() const;
    const std::string& getFileName() const;
    AudioFormat getFormat() const;
    FileSize getFileSize() const;
    int getBitrate() const;
    int getSampleRate() const;
    int getChannels() const;

    void updateFilePath(const std::filesystem::path& newPath);
    void updateTechnicalDetails(FileSize newFileSize,
                                int newBitrate,
                                int newSampleRate,
                                int newChannels);

    bool fileExists() const;
    bool hasSupportedFormat() const;
    bool extensionMatchesFormat() const;
    bool isValid() const;
};

#endif
