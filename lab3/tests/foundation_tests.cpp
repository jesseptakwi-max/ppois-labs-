#include <catch2/catch_test_macros.hpp>

#include "exceptions/RestaurantExceptions.h"
#include "utilities/DateTimeUtility.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

TEST_CASE("ID generator creates prefixed unique identifiers") {
    const auto first = IDGenerator::generate("BR");
    const auto second = IDGenerator::generate("BR");

    REQUIRE(first.rfind("BR", 0) == 0);
    REQUIRE(second.rfind("BR", 0) == 0);
    REQUIRE(first != second);
}

TEST_CASE("ID generator rejects an empty prefix") {
    REQUIRE_THROWS_AS(IDGenerator::generate(""), std::invalid_argument);
}

TEST_CASE("Date utility validates calendar dates") {
    REQUIRE(DateTimeUtility::isValidDate("2024-02-29"));
    REQUIRE(DateTimeUtility::isValidDate("2026-12-06"));
    REQUIRE_FALSE(DateTimeUtility::isValidDate("2025-02-29"));
    REQUIRE_FALSE(DateTimeUtility::isValidDate("2026-13-01"));
    REQUIRE_FALSE(DateTimeUtility::isValidDate("06-12-2026"));
    REQUIRE_FALSE(DateTimeUtility::isValidDate("not-a-date"));
}

TEST_CASE("Date utility validates times") {
    REQUIRE(DateTimeUtility::isValidTime("00:00"));
    REQUIRE(DateTimeUtility::isValidTime("23:59"));
    REQUIRE_FALSE(DateTimeUtility::isValidTime("24:00"));
    REQUIRE_FALSE(DateTimeUtility::isValidTime("12:60"));
    REQUIRE_FALSE(DateTimeUtility::isValidTime("12.30"));
}

TEST_CASE("Date utility returns a formatted current date") {
    const auto date = DateTimeUtility::currentDate();
    REQUIRE(DateTimeUtility::isValidDate(date));
}

TEST_CASE("Validation service checks required text") {
    REQUIRE(ValidationService::isNotEmpty("Restaurant"));
    REQUIRE_FALSE(ValidationService::isNotEmpty(""));
    REQUIRE_FALSE(ValidationService::isNotEmpty("   "));
}

TEST_CASE("Validation service checks positive numbers") {
    REQUIRE(ValidationService::isPositive(0.01));
    REQUIRE_FALSE(ValidationService::isPositive(0.0));
    REQUIRE_FALSE(ValidationService::isPositive(-5.0));
}

TEST_CASE("Validation service checks email addresses") {
    REQUIRE(ValidationService::isValidEmail("manager@example.com"));
    REQUIRE_FALSE(ValidationService::isValidEmail("manager.example.com"));
    REQUIRE_FALSE(ValidationService::isValidEmail("@example.com"));
    REQUIRE_FALSE(ValidationService::isValidEmail("manager@"));
}

TEST_CASE("Validation service checks phone numbers") {
    REQUIRE(ValidationService::isValidPhone("+44 20 1234 5678"));
    REQUIRE(ValidationService::isValidPhone("(020) 1234-5678"));
    REQUIRE_FALSE(ValidationService::isValidPhone("123"));
    REQUIRE_FALSE(ValidationService::isValidPhone("phone-number"));
}

TEST_CASE("Validation result collects required-field issues") {
    const auto result = ValidationService::validateRequired({
        {"name", "Central Restaurant"},
        {"address", ""},
        {"phone", "   "}
    });

    REQUIRE_FALSE(result.isValid());
    REQUIRE(result.getIssues().size() == 2);
    REQUIRE(result.getSummary().find("address") != std::string::npos);
    REQUIRE(result.getSummary().find("phone") != std::string::npos);
}

TEST_CASE("Valid validation result has a success summary") {
    const auto result = ValidationService::validateRequired({
        {"name", "Central Restaurant"},
        {"address", "London"}
    });

    REQUIRE(result.isValid());
    REQUIRE(result.getIssues().empty());
    REQUIRE(result.getSummary() == "Validation successful.");
}

TEST_CASE("Restaurant exceptions preserve their messages") {
    try {
        throw BranchNotFoundException("Branch not found.");
    } catch (const BranchNotFoundException& error) {
        REQUIRE(std::string(error.what()) == "Branch not found.");
    }

    try {
        throw StorageException("Unable to save data.");
    } catch (const StorageException& error) {
        REQUIRE(std::string(error.what()) == "Unable to save data.");
    }
}
