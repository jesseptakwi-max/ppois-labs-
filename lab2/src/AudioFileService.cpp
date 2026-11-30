#include "AudioFileService.h"

#include "Exceptions.h"
#include "ValidationService.h"

#include <stdexcept>

void AudioFileService::addAudioFile(
    AudioCollection& collection,
    const AudioFile& file
) const {
    if (!file.isValid()) {
        throw AudioCollectionException("Cannot add an invalid audio file.");
    }

    if (collection.findAudioFile(file.getFileId())) {
        throw AudioCollectionException(
            "Audio file " + file.getFileId() + " already exists."
        );
    }

    collection.addAudioFile(file);
}

void AudioFileService::removeAudioFile(
    AudioCollection& collection,
    const EntityId& fileId
) const {
    if (!collection.findAudioFile(fileId)) {
        throw AudioCollectionException(
            "Audio file " + fileId + " not found."
        );
    }

    AudioCollection candidate = collection;
    candidate.removeAudioFile(fileId);

    ValidationService validator;
    const ValidationResult result = validator.validate(candidate);

    if (!result.isValid()) {
        throw AudioCollectionException(
            "Cannot remove audio file because it is still referenced."
        );
    }

    collection.removeAudioFile(fileId);
}

AudioFile* AudioFileService::findAudioFile(
    AudioCollection& collection,
    const EntityId& fileId
) const {
    return collection.findAudioFile(fileId);
}

const std::vector<AudioFile>& AudioFileService::getAllAudioFiles(
    const AudioCollection& collection
) const {
    return collection.getAudioFiles();
}

std::vector<AudioFile> AudioFileService::findByFormat(
    const AudioCollection& collection,
    AudioFormat format
) const {
    std::vector<AudioFile> matchingFiles;

    for (const AudioFile& file : collection.getAudioFiles()) {
        if (file.getFormat() == format) {
            matchingFiles.push_back(file);
        }
    }

    return matchingFiles;
}

std::size_t AudioFileService::getAudioFileCount(
    const AudioCollection& collection
) const {
    return collection.getAudioFiles().size();
}

AudioFile& AudioFileService::requireAudioFile(
    AudioCollection& collection,
    const EntityId& fileId
) const {
    AudioFile* file = collection.findAudioFile(fileId);

    if (!file) {
        throw AudioCollectionException(
            "Audio file " + fileId + " not found."
        );
    }

    return *file;
}

void AudioFileService::replaceAudioFile(
    AudioCollection& collection,
    const AudioFile& file
) const {
    collection.removeAudioFile(file.getFileId());
    collection.addAudioFile(file);
}

void AudioFileService::updateFilePath(
    AudioCollection& collection,
    const EntityId& fileId,
    const std::filesystem::path& newPath
) const {
    AudioFile updatedFile = requireAudioFile(collection, fileId);

    try {
        updatedFile.updateFilePath(newPath);
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceAudioFile(collection, updatedFile);
}

void AudioFileService::updateTechnicalDetails(
    AudioCollection& collection,
    const EntityId& fileId,
    FileSize fileSize,
    int bitrate,
    int sampleRate,
    int channels
) const {
    AudioFile updatedFile = requireAudioFile(collection, fileId);

    try {
        updatedFile.updateTechnicalDetails(
            fileSize,
            bitrate,
            sampleRate,
            channels
        );
    } catch (const std::exception& error) {
        throw AudioCollectionException(error.what());
    }

    replaceAudioFile(collection, updatedFile);
}

bool AudioFileService::fileExists(
    const AudioCollection& collection,
    const EntityId& fileId
) const {
    const AudioFile* file = collection.findAudioFile(fileId);

    if (!file) {
        throw AudioCollectionException(
            "Audio file " + fileId + " not found."
        );
    }

    return file->fileExists();
}

bool AudioFileService::extensionMatchesFormat(
    const AudioCollection& collection,
    const EntityId& fileId
) const {
    const AudioFile* file = collection.findAudioFile(fileId);

    if (!file) {
        throw AudioCollectionException(
            "Audio file " + fileId + " not found."
        );
    }

    return file->extensionMatchesFormat();
}
