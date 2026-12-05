#ifndef AUDIO_METADATA_H
#define AUDIO_METADATA_H

#include "Types.h"

#include <string>

class AudioMetadata {
private:
    EntityId metadataId;
    std::string title;
    std::string subtitle;
    std::string copyright;
    std::string publisher;
    std::string composer;
    int year;
    std::string comments;

public:
    AudioMetadata(const EntityId& metadataId,
                  const std::string& title,
                  const std::string& subtitle = "",
                  const std::string& copyright = "",
                  const std::string& publisher = "",
                  const std::string& composer = "",
                  int year = 0,
                  const std::string& comments = "");

    const EntityId& getMetadataId() const;
    const std::string& getTitle() const;
    const std::string& getSubtitle() const;
    const std::string& getCopyright() const;
    const std::string& getPublisher() const;
    const std::string& getComposer() const;
    int getYear() const;
    const std::string& getComments() const;

    void updateTitle(const std::string& newTitle);
    void updateSubtitle(const std::string& newSubtitle);
    void updateCopyright(const std::string& newCopyright);
    void updatePublisher(const std::string& newPublisher);
    void updateComposer(const std::string& newComposer);
    void updateYear(int newYear);
    void updateComments(const std::string& newComments);

    bool hasPublisher() const;
    bool hasComposer() const;
    bool hasCopyright() const;
    bool hasReleaseYear() const;
    bool isValid() const;
};

#endif
