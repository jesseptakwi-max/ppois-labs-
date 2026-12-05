#ifndef LISTENING_HISTORY_H
#define LISTENING_HISTORY_H

#include "ListeningSession.h"
#include <cstdint>
#include <string>
#include <vector>

class ListeningHistory {
private:
    std::vector<ListeningSession> sessions;

public:
    void addSession(const ListeningSession& session);
    void removeSession(const EntityId& sessionId);
    void clear();

    const ListeningSession* findSession(
        const EntityId& sessionId) const;

    std::vector<const ListeningSession*> findByRecording(
        const EntityId& recordingId) const;

    const std::vector<ListeningSession>& getSessions() const;

    std::size_t getSessionCount() const;
    std::int64_t getTotalListeningSeconds() const;
    bool containsSession(const EntityId& sessionId) const;
    bool hasSessions() const;
    bool isValid() const;
};

#endif
