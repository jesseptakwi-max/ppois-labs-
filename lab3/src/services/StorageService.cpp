#include "services/StorageService.h"

#include <cctype>
#include <fstream>
#include <set>
#include <sstream>

namespace {
constexpr char FILE_HEADER[] = "RESTAURANT_DB\t1";
const char HEX_DIGITS[] = "0123456789ABCDEF";

int hexValue(char character) {
    if (character >= '0' && character <= '9') {
        return character - '0';
    }
    if (character >= 'A' && character <= 'F') {
        return character - 'A' + 10;
    }
    if (character >= 'a' && character <= 'f') {
        return character - 'a' + 10;
    }
    return -1;
}

std::vector<std::string> splitTabs(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;

    while (std::getline(stream, part, '\t')) {
        parts.push_back(part);
    }

    if (!line.empty() && line.back() == '\t') {
        parts.emplace_back();
    }

    return parts;
}

void validateRecords(const std::vector<StoredRecord>& records) {
    std::set<std::pair<std::string, std::string>> identifiers;

    for (const auto& record : records) {
        if (record.entityType.empty() || record.id.empty()) {
            throw StorageException("Record type and ID are required.");
        }

        if (!identifiers.emplace(record.entityType, record.id).second) {
            throw StorageException("Duplicate record type and ID.");
        }

        std::set<std::string> fieldNames;
        for (const auto& field : record.fields) {
            if (field.first.empty()) {
                throw StorageException("Field names cannot be empty.");
            }
            if (!fieldNames.insert(field.first).second) {
                throw StorageException("Duplicate field name in record.");
            }
        }
    }
}
}

bool StoredRecord::hasField(const std::string& name) const {
    for (const auto& field : fields) {
        if (field.first == name) {
            return true;
        }
    }
    return false;
}

std::string StoredRecord::getField(const std::string& name) const {
    for (const auto& field : fields) {
        if (field.first == name) {
            return field.second;
        }
    }
    throw StorageException("Stored field was not found: " + name);
}

void StoredRecord::setField(const std::string& name,
                            const std::string& value) {
    if (name.empty()) {
        throw StorageException("Field names cannot be empty.");
    }

    for (auto& field : fields) {
        if (field.first == name) {
            field.second = value;
            return;
        }
    }

    fields.emplace_back(name, value);
}

StorageService::StorageService(const std::filesystem::path& path)
    : filePath(path) {
    if (filePath.empty()) {
        throw StorageException("Storage file path cannot be empty.");
    }
}

void StorageService::save(
    const std::vector<StoredRecord>& records
) const {
    validateRecords(records);

    const std::filesystem::path parent = filePath.parent_path();
    if (!parent.empty()) {
        std::error_code directoryError;
        std::filesystem::create_directories(parent, directoryError);
        if (directoryError) {
            throw StorageException("Unable to create storage directory.");
        }
    }

    std::filesystem::path temporaryPath = filePath;
    temporaryPath += ".tmp";

    {
        std::ofstream output(temporaryPath, std::ios::binary | std::ios::trunc);
        if (!output) {
            throw StorageException("Unable to open temporary storage file.");
        }

        output << FILE_HEADER << '\n';

        for (const auto& record : records) {
            output << "R\t" << encode(record.entityType)
                   << '\t' << encode(record.id)
                   << '\t' << record.fields.size();

            for (const auto& field : record.fields) {
                output << '\t' << encode(field.first)
                       << '\t' << encode(field.second);
            }
            output << '\n';
        }

        output.flush();
        if (!output) {
            output.close();
            std::filesystem::remove(temporaryPath);
            throw StorageException("Unable to write storage file.");
        }
    }

    std::error_code renameError;
    std::filesystem::rename(temporaryPath, filePath, renameError);

    if (renameError) {
        std::error_code removeError;
        std::filesystem::remove(filePath, removeError);
        renameError.clear();
        std::filesystem::rename(temporaryPath, filePath, renameError);
    }

    if (renameError) {
        std::filesystem::remove(temporaryPath);
        throw StorageException("Unable to replace storage file.");
    }
}

std::vector<StoredRecord> StorageService::load() const {
    std::ifstream input(filePath, std::ios::binary);
    if (!input) {
        throw StorageException("Unable to open storage file.");
    }

    std::string line;
    if (!std::getline(input, line) || line != FILE_HEADER) {
        throw StorageException("Invalid or unsupported storage file header.");
    }

    std::vector<StoredRecord> records;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        const auto parts = splitTabs(line);
        if (parts.size() < 4 || parts[0] != "R") {
            throw StorageException("Malformed storage record.");
        }

        StoredRecord record;
        record.entityType = decode(parts[1]);
        record.id = decode(parts[2]);

        std::size_t fieldCount = 0;
        try {
            std::size_t parsed = 0;
            fieldCount = std::stoul(parts[3], &parsed);
            if (parsed != parts[3].size()) {
                throw StorageException("Invalid stored field count.");
            }
        } catch (const std::exception&) {
            throw StorageException("Invalid stored field count.");
        }

        if (parts.size() != 4 + fieldCount * 2) {
            throw StorageException("Stored field count does not match data.");
        }

        for (std::size_t index = 0; index < fieldCount; ++index) {
            record.fields.emplace_back(
                decode(parts[4 + index * 2]),
                decode(parts[5 + index * 2])
            );
        }

        records.push_back(std::move(record));
    }

    if (input.bad()) {
        throw StorageException("Error while reading storage file.");
    }

    validateRecords(records);
    return records;
}

bool StorageService::fileExists() const {
    return std::filesystem::exists(filePath);
}

const std::filesystem::path& StorageService::getFilePath() const {
    return filePath;
}

std::string StorageService::encode(const std::string& value) {
    std::string result;

    for (const unsigned char character : value) {
        if (std::isalnum(character) || character == '_' ||
            character == '-' || character == '.') {
            result += static_cast<char>(character);
        } else {
            result += '%';
            const unsigned int byte = static_cast<unsigned int>(character);
            result += HEX_DIGITS[byte >> 4U];
            result += HEX_DIGITS[byte & 0x0FU];
        }
    }

    return result;
}

std::string StorageService::decode(const std::string& value) {
    std::string result;

    for (std::size_t index = 0; index < value.size(); ++index) {
        if (value[index] != '%') {
            result += value[index];
            continue;
        }

        if (index + 2 >= value.size()) {
            throw StorageException("Invalid encoded value in storage file.");
        }

        const int high = hexValue(value[index + 1]);
        const int low = hexValue(value[index + 2]);
        if (high < 0 || low < 0) {
            throw StorageException("Invalid encoded value in storage file.");
        }

        const unsigned int decodedByte =
            (static_cast<unsigned int>(high) << 4U) |
            static_cast<unsigned int>(low);
        result += static_cast<char>(decodedByte);
        index += 2;
    }

    return result;
}
