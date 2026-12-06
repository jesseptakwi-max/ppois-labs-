#include "utilities/ValidationService.h"

#include <cctype>
#include <sstream>

void ValidationResult::addIssue(
    const std::string& field,
    const std::string& message
) {
    issues.push_back({field, message});
}

bool ValidationResult::isValid() const {
    return issues.empty();
}

const std::vector<ValidationIssue>& ValidationResult::getIssues() const {
    return issues;
}

std::string ValidationResult::getSummary() const {
    if (isValid()) {
        return "Validation successful.";
    }

    std::ostringstream summary;
    for (std::size_t index = 0; index < issues.size(); ++index) {
        summary << issues[index].field << ": " << issues[index].message;
        if (index + 1 < issues.size()) {
            summary << '\n';
        }
    }
    return summary.str();
}

bool ValidationService::isNotEmpty(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") != std::string::npos;
}

bool ValidationService::isPositive(double value) {
    return value > 0.0;
}

bool ValidationService::isValidEmail(const std::string& email) {
    const auto at = email.find('@');
    if (at == std::string::npos || at == 0 || at == email.size() - 1) {
        return false;
    }

    const auto dot = email.find('.', at + 1);
    return dot != std::string::npos &&
           dot > at + 1 &&
           dot < email.size() - 1;
}

bool ValidationService::isValidPhone(const std::string& phone) {
    int digits = 0;

    for (const char character : phone) {
        if (std::isdigit(static_cast<unsigned char>(character))) {
            ++digits;
        } else if (character != '+' && character != '-' &&
                   character != '(' && character != ')' &&
                   character != ' ') {
            return false;
        }
    }

    return digits >= 7 && digits <= 15;
}

ValidationResult ValidationService::validateRequired(
    const std::vector<std::pair<std::string, std::string>>& fields
) {
    ValidationResult result;

    for (const auto& field : fields) {
        if (!isNotEmpty(field.second)) {
            result.addIssue(field.first, "This field is required.");
        }
    }

    return result;
}
