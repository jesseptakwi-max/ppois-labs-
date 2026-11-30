#ifndef TYPES_H
#define TYPES_H

#include <cstdint>
#include <cstddef>
#include <string>

using EntityId = std::string;
using Date = std::string;
using DateTime = std::string;
using Duration = int;
using FileSize = std::uintmax_t;
using RatingScore = int;

enum class AudioFormat {
    MP3,
    WAV,
    FLAC,
    AAC,
    OGG,
    M4A,
    WMA,
    Unknown
};

enum class ContributionRole {
    Singer,
    Composer,
    Songwriter,
    Producer,
    Instrumentalist,
    Arranger,
    Other
};

enum class ValidationSeverity {
    Warning,
    Error
};

enum class BackupStatus {
    Successful,
    Failed,
    Restored
};

#endif
