#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class AudioCollectionException : public std::runtime_error {
public:
    explicit AudioCollectionException(const std::string& message)
        : std::runtime_error(message) {}
};

class RecordingNotFoundException : public AudioCollectionException {
public:
    explicit RecordingNotFoundException(const std::string& message)
        : AudioCollectionException(message) {}
};

class ArtistNotFoundException : public AudioCollectionException {
public:
    explicit ArtistNotFoundException(const std::string& message)
        : AudioCollectionException(message) {}
};

class AlbumNotFoundException : public AudioCollectionException {
public:
    explicit AlbumNotFoundException(const std::string& message)
        : AudioCollectionException(message) {}
};

class PlaylistNotFoundException : public AudioCollectionException {
public:
    explicit PlaylistNotFoundException(const std::string& message)
        : AudioCollectionException(message) {}
};

class DuplicateRecordingException : public AudioCollectionException {
public:
    explicit DuplicateRecordingException(const std::string& message)
        : AudioCollectionException(message) {}
};

class InvalidMetadataException : public AudioCollectionException {
public:
    explicit InvalidMetadataException(const std::string& message)
        : AudioCollectionException(message) {}
};

class InvalidRatingException : public AudioCollectionException {
public:
    explicit InvalidRatingException(const std::string& message)
        : AudioCollectionException(message) {}
};

class InvalidListeningSessionException : public AudioCollectionException {
public:
    explicit InvalidListeningSessionException(const std::string& message)
        : AudioCollectionException(message) {}
};

class StorageException : public AudioCollectionException {
public:
    explicit StorageException(const std::string& message)
        : AudioCollectionException(message) {}
};

class ImportException : public AudioCollectionException {
public:
    explicit ImportException(const std::string& message)
        : AudioCollectionException(message) {}
};

class ExportException : public AudioCollectionException {
public:
    explicit ExportException(const std::string& message)
        : AudioCollectionException(message) {}
};

#endif
