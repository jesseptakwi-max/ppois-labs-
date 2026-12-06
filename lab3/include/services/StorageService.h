#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class StorageException : public std::runtime_error {
public:
    explicit StorageException(const std::string& message);
};

struct StoredRecord {
    std::string entityType;
    std::string id;
    std::vector<std::pair<std::string, std::string>> fields;

    bool hasField(const std::string& name) const;
    std::string getField(const std::string& name) const;
    void setField(const std::string& name, const std::string& value);
};

class StorageService {
public:
    explicit StorageService(const std::filesystem::path& filePath);

    void save(const std::vector<StoredRecord>& records) const;
    std::vector<StoredRecord> load() const;

    bool fileExists() const;
    const std::filesystem::path& getFilePath() const;

private:
    std::filesystem::path filePath;

    static std::string encode(const std::string& value);
    static std::string decode(const std::string& value);
};
