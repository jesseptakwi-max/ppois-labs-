#include <catch2/catch_test_macros.hpp>

#include "services/StorageService.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {
std::filesystem::path testStoragePath(const std::string& name) {
    return std::filesystem::temp_directory_path() /
           ("restaurant_" + name + "_storage_test.db");
}

void removeTestFiles(const std::filesystem::path& path) {
    std::filesystem::remove(path);
    std::filesystem::path temporary = path;
    temporary += ".tmp";
    std::filesystem::remove(temporary);
}

StoredRecord makeBranchRecord() {
    StoredRecord record{"RestaurantBranch", "BR1", {}};
    record.setField("name", "Central Branch");
    record.setField("capacity", "80");
    return record;
}
}

TEST_CASE("Storage saves and loads multiple records") {
    const auto path = testStoragePath("multiple");
    removeTestFiles(path);
    StorageService storage(path);

    StoredRecord branch = makeBranchRecord();
    StoredRecord customer{"Customer", "CUS1", {{"name", "Alex"}}};

    storage.save({branch, customer});
    const auto loaded = storage.load();

    REQUIRE(loaded.size() == 2);
    REQUIRE(loaded[0].entityType == "RestaurantBranch");
    REQUIRE(loaded[0].id == "BR1");
    REQUIRE(loaded[1].entityType == "Customer");
    REQUIRE(loaded[1].getField("name") == "Alex");

    removeTestFiles(path);
}

TEST_CASE("Storage preserves special characters in field values") {
    const auto path = testStoragePath("special");
    removeTestFiles(path);
    StorageService storage(path);

    StoredRecord record{"Customer", "CUS2", {}};
    const std::string value = "Alice\tSmith\nRoom 4, \"VIP\" %";
    record.setField("notes", value);

    storage.save({record});
    const auto loaded = storage.load();

    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded[0].getField("notes") == value);

    removeTestFiles(path);
}

TEST_CASE("Storage preserves empty fields and empty values") {
    const auto path = testStoragePath("empty");
    removeTestFiles(path);
    StorageService storage(path);

    StoredRecord record{"MenuDish", "DISH1", {{"description", ""}}};
    storage.save({record});

    const auto loaded = storage.load();
    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded[0].hasField("description"));
    REQUIRE(loaded[0].getField("description").empty());

    removeTestFiles(path);
}

TEST_CASE("Storage creates missing parent directories") {
    const auto path = testStoragePath("nested") / "data" / "restaurant.db";
    std::filesystem::remove_all(testStoragePath("nested"));
    StorageService storage(path);

    storage.save({makeBranchRecord()});

    REQUIRE(storage.fileExists());
    REQUIRE(storage.load().size() == 1);

    std::filesystem::remove_all(testStoragePath("nested"));
}

TEST_CASE("Storage overwrites existing data") {
    const auto path = testStoragePath("overwrite");
    removeTestFiles(path);
    StorageService storage(path);

    storage.save({makeBranchRecord()});
    storage.save({StoredRecord{"Customer", "CUS3", {{"name", "Sam"}}}});

    const auto loaded = storage.load();
    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded[0].entityType == "Customer");

    removeTestFiles(path);
}

TEST_CASE("Storage rejects duplicate record identifiers") {
    const auto path = testStoragePath("duplicate");
    StorageService storage(path);
    const StoredRecord first{"Customer", "CUS1", {}};
    const StoredRecord second{"Customer", "CUS1", {}};

    REQUIRE_THROWS_AS(storage.save({first, second}), StorageException);
    removeTestFiles(path);
}

TEST_CASE("Storage rejects empty record type or ID") {
    const auto path = testStoragePath("invalid");
    StorageService storage(path);

    REQUIRE_THROWS_AS(
        storage.save({StoredRecord{"", "ID1", {}}}),
        StorageException
    );
    REQUIRE_THROWS_AS(
        storage.save({StoredRecord{"Customer", "", {}}}),
        StorageException
    );
}

TEST_CASE("Stored record updates an existing field") {
    StoredRecord record{"Customer", "CUS4", {{"name", "Alex"}}};

    record.setField("name", "Jordan");

    REQUIRE(record.fields.size() == 1);
    REQUIRE(record.getField("name") == "Jordan");
}

TEST_CASE("Stored record throws when a field is missing") {
    StoredRecord record{"Customer", "CUS5", {}};

    REQUIRE_FALSE(record.hasField("email"));
    REQUIRE_THROWS_AS(record.getField("email"), StorageException);
}

TEST_CASE("Storage rejects duplicate field names") {
    const auto path = testStoragePath("duplicate_fields");
    StorageService storage(path);
    StoredRecord record{
        "Customer", "CUS6", {{"name", "Alex"}, {"name", "Sam"}}
    };

    REQUIRE_THROWS_AS(storage.save({record}), StorageException);
}

TEST_CASE("Storage rejects unsupported file versions") {
    const auto path = testStoragePath("version");
    removeTestFiles(path);

    {
        std::ofstream output(path);
        output << "RESTAURANT_DB\t99\n";
    }

    StorageService storage(path);
    REQUIRE_THROWS_AS(storage.load(), StorageException);

    removeTestFiles(path);
}

TEST_CASE("Storage rejects malformed record lines") {
    const auto path = testStoragePath("malformed");
    removeTestFiles(path);

    {
        std::ofstream output(path);
        output << "RESTAURANT_DB\t1\n";
        output << "INVALID\tRECORD\n";
    }

    StorageService storage(path);
    REQUIRE_THROWS_AS(storage.load(), StorageException);

    removeTestFiles(path);
}

TEST_CASE("Storage rejects missing files") {
    const auto path = testStoragePath("missing");
    removeTestFiles(path);
    StorageService storage(path);

    REQUIRE_FALSE(storage.fileExists());
    REQUIRE_THROWS_AS(storage.load(), StorageException);
}

TEST_CASE("Storage rejects invalid percent encoding") {
    const auto path = testStoragePath("encoding");
    removeTestFiles(path);

    {
        std::ofstream output(path);
        output << "RESTAURANT_DB\t1\n";
        output << "R\tCustomer\tCUS1\t1\tname\t%XZ\n";
    }

    StorageService storage(path);
    REQUIRE_THROWS_AS(storage.load(), StorageException);

    removeTestFiles(path);
}

TEST_CASE("Storage supports an empty database") {
    const auto path = testStoragePath("empty_database");
    removeTestFiles(path);
    StorageService storage(path);

    storage.save({});

    REQUIRE(storage.fileExists());
    REQUIRE(storage.load().empty());

    removeTestFiles(path);
}
