#include "AudioFile.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                   });
    return value;
}

std::string expectedExtension(AudioFormat format) {
    switch (format) {
        case AudioFormat::MP3: return ".mp3";
        case AudioFormat::WAV: return ".wav";
        case AudioFormat::FLAC: return ".flac";
        case AudioFormat::AAC: return ".aac";
        case AudioFormat::OGG: return ".ogg";
        case AudioFormat::M4A: return ".m4a";
        case AudioFormat::WMA: return ".wma";
        case AudioFormat::Unknown: return "";
    }

    return "";
}
}

AudioFile::AudioFile(const EntityId& fileId,
                     const std::filesystem::path& filePath,
                     AudioFormat format,
                     FileSize fileSize,
                     int bitrate,
                     int sampleRate,
                     int channels)
    : fileId(fileId),
      filePath(filePath),
      format(format),
      fileSize(fileSize),
      bitrate(bitrate),
      sampleRate(sampleRate),
      channels(channels) {
    updateFileName();

    if (!isValid()) {
        throw std::invalid_argument("Invalid audio file information.");
    }
}

const EntityId& AudioFile::getFileId() const {
    return fileId;
}

const std::filesystem::path& AudioFile::getFilePath() const {
    return filePath;
}

const std::string& AudioFile::getFileName() const {
    return fileName;
}

AudioFormat AudioFile::getFormat() const {
    return format;
}

FileSize AudioFile::getFileSize() const {
    return fileSize;
}

int AudioFile::getBitrate() const {
    return bitrate;
}

int AudioFile::getSampleRate() const {
    return sampleRate;
}

int AudioFile::getChannels() const {
    return channels;
}

void AudioFile::updateFileName() {
    fileName = filePath.filename().string();
}

void AudioFile::updateFilePath(const std::filesystem::path& newPath) {
    if (newPath.empty() || newPath.filename().empty()) {
        throw std::invalid_argument("Audio file path cannot be empty.");
    }

    filePath = newPath;
    updateFileName();
}

void AudioFile::updateTechnicalDetails(FileSize newFileSize,
                                       int newBitrate,
                                       int newSampleRate,
                                       int newChannels) {
    if (newBitrate < 0 || newSampleRate < 0 || newChannels < 0) {
        throw std::invalid_argument(
            "Audio technical details cannot be negative."
        );
    }

    fileSize = newFileSize;
    bitrate = newBitrate;
    sampleRate = newSampleRate;
    channels = newChannels;
}

bool AudioFile::fileExists() const {
    return std::filesystem::exists(filePath) &&
           std::filesystem::is_regular_file(filePath);
}

bool AudioFile::hasSupportedFormat() const {
    return format != AudioFormat::Unknown;
}

bool AudioFile::extensionMatchesFormat() const {
    return lowercase(filePath.extension().string()) ==
           expectedExtension(format);
}

bool AudioFile::isValid() const {
    return !fileId.empty() &&
           !filePath.empty() &&
           !filePath.filename().empty() &&
           hasSupportedFormat() &&
           bitrate >= 0 &&
           sampleRate >= 0 &&
           channels >= 0;
}
