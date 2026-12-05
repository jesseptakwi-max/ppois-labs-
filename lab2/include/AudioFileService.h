#ifndef AUDIO_FILE_SERVICE_H
#define AUDIO_FILE_SERVICE_H

#include "AudioCollection.h"
#include "AudioFile.h"

#include <cstddef>
#include <vector>

class AudioFileService {
public:
    void addAudioFile(AudioCollection& collection, const AudioFile& file) const;
    void removeAudioFile(AudioCollection& collection, const EntityId& fileId) const;

    AudioFile* findAudioFile(
        AudioCollection& collection,
        const EntityId& fileId
    ) const;

    const std::vector<AudioFile>& getAllAudioFiles(
        const AudioCollection& collection
    ) const;

    std::vector<AudioFile> findByFormat(
        const AudioCollection& collection,
        AudioFormat format
    ) const;

    std::size_t getAudioFileCount(
        const AudioCollection& collection
    ) const;

    void updateFilePath(
        AudioCollection& collection,
        const EntityId& fileId,
        const std::filesystem::path& newPath
    ) const;

    void updateTechnicalDetails(
        AudioCollection& collection,
        const EntityId& fileId,
        FileSize fileSize,
        int bitrate,
        int sampleRate,
        int channels
    ) const;

    bool fileExists(
        const AudioCollection& collection,
        const EntityId& fileId
    ) const;

    bool extensionMatchesFormat(
        const AudioCollection& collection,
        const EntityId& fileId
    ) const;

private:
    AudioFile& requireAudioFile(
        AudioCollection& collection,
        const EntityId& fileId
    ) const;

    void replaceAudioFile(
        AudioCollection& collection,
        const AudioFile& file
    ) const;
};

#endif
