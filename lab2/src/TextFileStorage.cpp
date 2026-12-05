#include "TextFileStorage.h"

#include "Exceptions.h"
#include "TextFileParser.h"
#include "TextFileSerializer.h"
#include "ValidationService.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>

namespace {

void removeTemporaryFile(const std::filesystem::path& path) {
    std::error_code error;
    std::filesystem::remove(path, error);
}

std::string readFile(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);

    if (!input) {
        throw StorageException("Could not open storage file for reading.");
    }

    std::string content(
        (std::istreambuf_iterator<char>(input)),
        std::istreambuf_iterator<char>()
    );

    if (input.bad()) {
        throw StorageException("Failed while reading storage file.");
    }

    return content;
}

void replaceDestination(
    const std::filesystem::path& temporaryPath,
    const std::filesystem::path& destinationPath
) {
    std::error_code error;
    std::filesystem::rename(temporaryPath, destinationPath, error);

    if (!error) {
        return;
    }

    if (!std::filesystem::exists(destinationPath)) {
        throw StorageException("Could not replace the storage file.");
    }

    std::filesystem::path backupPath = destinationPath;
    backupPath += ".bak";

    std::error_code backupError;
    std::filesystem::remove(backupPath, backupError);

    backupError.clear();
    std::filesystem::rename(destinationPath, backupPath, backupError);

    if (backupError) {
        throw StorageException("Could not protect the existing storage file.");
    }

    error.clear();
    std::filesystem::rename(temporaryPath, destinationPath, error);

    if (error) {
        std::error_code restoreError;
        std::filesystem::rename(backupPath, destinationPath, restoreError);

        throw StorageException("Could not install the new storage file.");
    }

    std::error_code cleanupError;
    std::filesystem::remove(backupPath, cleanupError);
}

}

void TextFileStorage::save(
    const AudioCollection& collection,
    const std::filesystem::path& filePath
) const {
    if (filePath.empty()) {
        throw StorageException("Storage file path cannot be empty.");
    }

    if (!collection.isValid()) {
        throw StorageException("Cannot save an invalid audio collection.");
    }

    const ValidationResult validation =
        ValidationService().validate(collection);

    if (validation.hasErrors()) {
        throw StorageException(
            "Cannot save a collection with invalid relationships."
        );
    }

    std::filesystem::path temporaryPath = filePath;
    temporaryPath += ".tmp";

    try {
        const std::string content =
            TextFileSerializer().serialize(collection);

        {
            std::ofstream output(
                temporaryPath,
                std::ios::binary | std::ios::trunc
            );

            if (!output) {
                throw StorageException(
                    "Could not open temporary storage file for writing."
                );
            }

            output.write(
                content.data(),
                static_cast<std::streamsize>(content.size())
            );

            output.flush();

            if (!output) {
                throw StorageException(
                    "Failed while writing temporary storage file."
                );
            }

            output.close();

            if (!output) {
                throw StorageException(
                    "Could not close temporary storage file."
                );
            }
        }

        const std::string verificationContent = readFile(temporaryPath);
        TextFileParser().parse(verificationContent);

        replaceDestination(temporaryPath, filePath);
    } catch (const StorageException&) {
        removeTemporaryFile(temporaryPath);
        throw;
    } catch (const std::exception& error) {
        removeTemporaryFile(temporaryPath);
        throw StorageException(
            std::string("Storage operation failed: ") + error.what()
        );
    }
}

void TextFileStorage::load(
    AudioCollection& collection,
    const std::filesystem::path& filePath
) const {
    if (filePath.empty()) {
        throw StorageException("Storage file path cannot be empty.");
    }

    const std::string content = readFile(filePath);
    AudioCollection restored = TextFileParser().parse(content);

    collection = std::move(restored);
}
