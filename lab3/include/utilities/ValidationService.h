#pragma once

#include <string>
#include <vector>

struct ValidationIssue {
    std::string field;
    std::string message;
};

class ValidationResult {
public:
    void addIssue(const std::string& field, const std::string& message);
    bool isValid() const;
    const std::vector<ValidationIssue>& getIssues() const;
    std::string getSummary() const;

private:
    std::vector<ValidationIssue> issues;
};

class ValidationService {
public:
    static bool isNotEmpty(const std::string& value);
    static bool isPositive(double value);
    static bool isValidEmail(const std::string& email);
    static bool isValidPhone(const std::string& phone);
    static ValidationResult validateRequired(
        const std::vector<std::pair<std::string, std::string>>& fields
    );
};
