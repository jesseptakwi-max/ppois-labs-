#ifndef TEXT_FILE_STORAGE_H
#define TEXT_FILE_STORAGE_H

#include "AudioCollection.h"

#include <filesystem>

class TextFileStorage {
public:
    void save(
        const AudioCollection& collection,
        const std::filesystem::path& filePath
    ) const;

    void load(
        AudioCollection& collection,
        const std::filesystem::path& filePath
    ) const;
};

#endif
