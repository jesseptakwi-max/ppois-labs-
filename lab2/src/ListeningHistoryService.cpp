#include "ListeningHistoryService.h"

#include "Exceptions.h"

#include <stdexcept>

void ListeningHistoryService::addSession(
    AudioCollection& collection,
    const ListeningSession& session
) const {
    if (!session.isValid()) {
        throw InvalidListeningSessionException(
            "Cannot add an invalid listening session."
        );
    }

    if (collection.findRecording(session.getRecordingId()) == nullptr) {
        throw RecordingNotFoundException(
            "The recording for this listening session does not exist."
        );
    }

    if (findSession(collection, session.getSessionId()) != nullptr) {
        throw InvalidListeningSessionException(
            "A listening session with this ID already exists."
        );
    }

    collection.getListeningHistory().addSession(session);
}

void ListeningHistoryService::removeSession(
    AudioCollection& collection,
    const EntityId& sessionId
) const {
    if (findSession(collection, sessionId) == nullptr) {
        throw InvalidListeningSessionException(
            "Listening session was not found."
        );
    }

    collection.getListeningHistory().removeSession(sessionId);
}

const ListeningSession* ListeningHistoryService::findSession(
    const AudioCollection& collection,
    const EntityId& sessionId
) const {
    return collection.getListeningHistory().findSession(sessionId);
}

std::vector<const ListeningSession*>
ListeningHistoryService::findByRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    return collection.getListeningHistory().findByRecording(recordingId);
}

const std::vector<ListeningSession>&
ListeningHistoryService::getAllSessions(
    const AudioCollection& collection
) const {
    return collection.getListeningHistory().getSessions();
}

std::size_t ListeningHistoryService::getSessionCount(
    const AudioCollection& collection
) const {
    return collection.getListeningHistory().getSessionCount();
}

std::int64_t ListeningHistoryService::getTotalListeningSeconds(
    const AudioCollection& collection
) const {
    return collection.getListeningHistory().getTotalListeningSeconds();
}

std::int64_t ListeningHistoryService::getListeningSecondsForRecording(
    const AudioCollection& collection,
    const EntityId& recordingId
) const {
    std::int64_t total = 0;

    for (const ListeningSession* session :
         findByRecording(collection, recordingId)) {
        total += session->getDurationSeconds();
    }

    return total;
}

void ListeningHistoryService::updateListenedAt(
    AudioCollection& collection,
    const EntityId& sessionId,
    const DateTime& listenedAt
) const {
    ListeningSession updated = requireSession(collection, sessionId);
    updated.updateListenedAt(listenedAt);
    replaceSession(collection, updated);
}

void ListeningHistoryService::updateDuration(
    AudioCollection& collection,
    const EntityId& sessionId,
    Duration durationSeconds
) const {
    ListeningSession updated = requireSession(collection, sessionId);
    updated.updateDuration(durationSeconds);
    replaceSession(collection, updated);
}

void ListeningHistoryService::updateNotes(
    AudioCollection& collection,
    const EntityId& sessionId,
    const std::string& notes
) const {
    ListeningSession updated = requireSession(collection, sessionId);
    updated.updateNotes(notes);
    replaceSession(collection, updated);
}

void ListeningHistoryService::clearHistory(
    AudioCollection& collection
) const {
    collection.getListeningHistory().clear();
}

ListeningSession ListeningHistoryService::requireSession(
    const AudioCollection& collection,
    const EntityId& sessionId
) const {
    const ListeningSession* session = findSession(collection, sessionId);

    if (session == nullptr) {
        throw InvalidListeningSessionException(
            "Listening session was not found."
        );
    }

    return *session;
}

void ListeningHistoryService::replaceSession(
    AudioCollection& collection,
    const ListeningSession& updatedSession
) const {
    ListeningHistory& history = collection.getListeningHistory();

    history.removeSession(updatedSession.getSessionId());
    history.addSession(updatedSession);
}
