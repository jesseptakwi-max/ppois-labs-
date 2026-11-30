#include "ListeningHistory.h"
#include <algorithm>
#include <stdexcept>

void ListeningHistory::addSession(const ListeningSession& session) {
    if (!session.isValid()) {
        throw std::invalid_argument("Cannot add an invalid session.");
    }

    if (containsSession(session.getSessionId())) {
        throw std::invalid_argument("Listening session already exists.");
    }

    sessions.push_back(session);
}

void ListeningHistory::removeSession(const EntityId& sessionId) {
    const auto position = std::find_if(
        sessions.begin(),
        sessions.end(),
        [&sessionId](const ListeningSession& session) {
            return session.getSessionId() == sessionId;
        });

    if (position == sessions.end()) {
        throw std::invalid_argument("Listening session was not found.");
    }

    sessions.erase(position);
}

void ListeningHistory::clear() {
    sessions.clear();
}

const ListeningSession* ListeningHistory::findSession(
    const EntityId& sessionId) const {
    const auto position = std::find_if(
        sessions.begin(),
        sessions.end(),
        [&sessionId](const ListeningSession& session) {
            return session.getSessionId() == sessionId;
        });

    return position == sessions.end() ? nullptr : &(*position);
}

std::vector<const ListeningSession*> ListeningHistory::findByRecording(
    const EntityId& recordingId) const {
    std::vector<const ListeningSession*> results;

    for (const auto& session : sessions) {
        if (session.matchesRecording(recordingId)) {
            results.push_back(&session);
        }
    }

    return results;
}

const std::vector<ListeningSession>& ListeningHistory::getSessions() const {
    return sessions;
}

std::size_t ListeningHistory::getSessionCount() const {
    return sessions.size();
}

std::int64_t ListeningHistory::getTotalListeningSeconds() const {
    std::int64_t total = 0;

    for (const auto& session : sessions) {
        total += session.getDurationSeconds();
    }

    return total;
}

bool ListeningHistory::containsSession(const EntityId& sessionId) const {
    return findSession(sessionId) != nullptr;
}

bool ListeningHistory::hasSessions() const {
    return !sessions.empty();
}

bool ListeningHistory::isValid() const {
    for (std::size_t index = 0; index < sessions.size(); ++index) {
        if (!sessions[index].isValid()) {
            return false;
        }

        for (std::size_t other = index + 1; other < sessions.size(); ++other) {
            if (sessions[index].getSessionId() ==
                sessions[other].getSessionId()) {
                return false;
            }
        }
    }

    return true;
}
