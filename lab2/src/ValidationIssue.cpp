#include "ValidationIssue.h"

#include <stdexcept>

ValidationIssue::ValidationIssue(
    ValidationSeverity severity,
    const std::string& entityType,
    const EntityId& entityId,
    const std::string& message
)
    : severity(severity),
      entityType(entityType),
      entityId(entityId),
      message(message) {
    if (severity != ValidationSeverity::Error &&
        severity != ValidationSeverity::Warning) {
        throw std::invalid_argument("Invalid validation severity.");
    }

    if (entityType.empty()) {
        throw std::invalid_argument("Entity type cannot be empty.");
    }

    if (message.empty()) {
        throw std::invalid_argument("Validation message cannot be empty.");
    }
}

ValidationSeverity ValidationIssue::getSeverity() const {
    return severity;
}

const std::string& ValidationIssue::getEntityType() const {
    return entityType;
}

const EntityId& ValidationIssue::getEntityId() const {
    return entityId;
}

const std::string& ValidationIssue::getMessage() const {
    return message;
}

bool ValidationIssue::isError() const {
    return severity == ValidationSeverity::Error;
}

bool ValidationIssue::isWarning() const {
    return severity == ValidationSeverity::Warning;
}

bool ValidationIssue::isValid() const {
    return !entityType.empty() && !message.empty() &&
           (isError() || isWarning());
}
