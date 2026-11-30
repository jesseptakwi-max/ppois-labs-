#include "ValidationResult.h"

#include <stdexcept>

void ValidationResult::addIssue(const ValidationIssue& issue) {
    if (!issue.isValid()) {
        throw std::invalid_argument("Cannot add an invalid validation issue.");
    }

    issues.push_back(issue);
}

void ValidationResult::addError(
    const std::string& entityType,
    const EntityId& entityId,
    const std::string& message
) {
    addIssue(ValidationIssue(
        ValidationSeverity::Error,
        entityType,
        entityId,
        message
    ));
}

void ValidationResult::addWarning(
    const std::string& entityType,
    const EntityId& entityId,
    const std::string& message
) {
    addIssue(ValidationIssue(
        ValidationSeverity::Warning,
        entityType,
        entityId,
        message
    ));
}

const std::vector<ValidationIssue>& ValidationResult::getIssues() const {
    return issues;
}

std::size_t ValidationResult::getErrorCount() const {
    std::size_t count = 0;

    for (const ValidationIssue& issue : issues) {
        if (issue.isError()) {
            ++count;
        }
    }

    return count;
}

std::size_t ValidationResult::getWarningCount() const {
    std::size_t count = 0;

    for (const ValidationIssue& issue : issues) {
        if (issue.isWarning()) {
            ++count;
        }
    }

    return count;
}

std::size_t ValidationResult::getIssueCount() const {
    return issues.size();
}

bool ValidationResult::hasErrors() const {
    return getErrorCount() > 0;
}

bool ValidationResult::hasWarnings() const {
    return getWarningCount() > 0;
}

bool ValidationResult::isValid() const {
    return !hasErrors();
}

void ValidationResult::clear() {
    issues.clear();
}
