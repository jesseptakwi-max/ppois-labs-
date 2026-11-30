#ifndef VALIDATION_SERVICE_H
#define VALIDATION_SERVICE_H

#include "AudioCollection.h"
#include "ValidationResult.h"

class ValidationService {
public:
    ValidationResult validate(const AudioCollection& collection) const;
};

#endif
