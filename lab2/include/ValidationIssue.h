#ifndef VALIDATION_ISSUE_H
#define VALIDATION_ISSUE_H

#include "Types.h"

#include <string>

class ValidationIssue {
private:
    ValidationSeverity severity;
    std::string entityType;
    EntityId entityId;
    std::string message;

public:
    ValidationIssue(
        ValidationSeverity severity,
        const std::string& entityType,
        const EntityId& entityId,
        const std::string& message
    );

    ValidationSeverity getSeverity() const;
    const std::string& getEntityType() const;
    const EntityId& getEntityId() const;
    const std::string& getMessage() const;

    bool isError() const;
    bool isWarning() const;
    bool isValid() const;
};

#endif
