#ifndef LISTENING_HISTORY_SERVICE_H
#define LISTENING_HISTORY_SERVICE_H

#include "AudioCollection.h"
#include "ListeningSession.h"

#include <cstddef>
#include <cstdint>
#include <vector>

class ListeningHistoryService {
public:
    void addSession(
        AudioCollection& collection,
        const ListeningSession& session
    ) const;

    void removeSession(
        AudioCollection& collection,
        const EntityId& sessionId
    ) const;

    const ListeningSession* findSession(
        const AudioCollection& collection,
        const EntityId& sessionId
    ) const;

    std::vector<const ListeningSession*> findByRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    const std::vector<ListeningSession>& getAllSessions(
        const AudioCollection& collection
    ) const;

    std::size_t getSessionCount(const AudioCollection& collection) const;

    std::int64_t getTotalListeningSeconds(
        const AudioCollection& collection
    ) const;

    std::int64_t getListeningSecondsForRecording(
        const AudioCollection& collection,
        const EntityId& recordingId
    ) const;

    void updateListenedAt(
        AudioCollection& collection,
        const EntityId& sessionId,
        const DateTime& listenedAt
    ) const;

    void updateDuration(
        AudioCollection& collection,
        const EntityId& sessionId,
        Duration durationSeconds
    ) const;

    void updateNotes(
        AudioCollection& collection,
        const EntityId& sessionId,
        const std::string& notes
    ) const;

    void clearHistory(AudioCollection& collection) const;

private:
    ListeningSession requireSession(
        const AudioCollection& collection,
        const EntityId& sessionId
    ) const;

    void replaceSession(
        AudioCollection& collection,
        const ListeningSession& updatedSession
    ) const;
};

#endif
