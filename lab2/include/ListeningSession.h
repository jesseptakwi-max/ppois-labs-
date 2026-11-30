#ifndef LISTENING_SESSION_H
#define LISTENING_SESSION_H

#include "Types.h"
#include <string>

class ListeningSession {
private:
    EntityId sessionId;
    EntityId recordingId;
    DateTime listenedAt;
    Duration durationSeconds;
    std::string notes;

public:
    ListeningSession(const EntityId& sessionId,
                     const EntityId& recordingId,
                     const DateTime& listenedAt,
                     Duration durationSeconds,
                     const std::string& notes = "");

    const EntityId& getSessionId() const;
    const EntityId& getRecordingId() const;
    const DateTime& getListenedAt() const;
    Duration getDurationSeconds() const;
    const std::string& getNotes() const;

    void updateListenedAt(const DateTime& newListenedAt);
    void updateDuration(Duration newDuration);
    void updateNotes(const std::string& newNotes);

    bool matchesRecording(const EntityId& id) const;
    bool hasNotes() const;
    bool isValid() const;
};

#endif
