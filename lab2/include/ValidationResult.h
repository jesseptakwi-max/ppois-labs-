#ifndef VALIDATION_RESULT_H
#define VALIDATION_RESULT_H

#include "ValidationIssue.h"

#include <cstddef>
#include <string>
#include <vector>

class ValidationResult {
private:
    std::vector<ValidationIssue> issues;

public:
    void addIssue(const ValidationIssue& issue);

    void addError(
        const std::string& entityType,
        const EntityId& entityId,
        const std::string& message
    );

    void addWarning(
        const std::string& entityType,
        const EntityId& entityId,
        const std::string& message
    );

    const std::vector<ValidationIssue>& getIssues() const;

    std::size_t getErrorCount() const;
    std::size_t getWarningCount() const;
    std::size_t getIssueCount() const;

    bool hasErrors() const;
    bool hasWarnings() const;
    bool isValid() const;

    void clear();
};

#endif
