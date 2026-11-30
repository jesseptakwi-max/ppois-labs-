#include "ListeningSession.h"
#include "DateTimeUtility.h"
#include <stdexcept>

ListeningSession::ListeningSession(
    const EntityId& sessionId,
    const EntityId& recordingId,
    const DateTime& listenedAt,
    Duration durationSeconds,
    const std::string& notes)
    : sessionId(sessionId),
      recordingId(recordingId),
      listenedAt(listenedAt),
      durationSeconds(durationSeconds),
      notes(notes) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid listening session information.");
    }
}

const EntityId& ListeningSession::getSessionId() const {
    return sessionId;
}

const EntityId& ListeningSession::getRecordingId() const {
    return recordingId;
}

const DateTime& ListeningSession::getListenedAt() const {
    return listenedAt;
}

Duration ListeningSession::getDurationSeconds() const {
    return durationSeconds;
}

const std::string& ListeningSession::getNotes() const {
    return notes;
}

void ListeningSession::updateListenedAt(
    const DateTime& newListenedAt) {
    if (!DateTimeUtility::validateDateTime(newListenedAt)) {
        throw std::invalid_argument("Invalid listening date and time.");
    }
    listenedAt = newListenedAt;
}

void ListeningSession::updateDuration(Duration newDuration) {
    if (newDuration <= 0) {
        throw std::invalid_argument("Listening duration must be positive.");
    }
    durationSeconds = newDuration;
}

void ListeningSession::updateNotes(const std::string& newNotes) {
    notes = newNotes;
}

bool ListeningSession::matchesRecording(const EntityId& id) const {
    return recordingId == id;
}

bool ListeningSession::hasNotes() const {
    return !notes.empty();
}

bool ListeningSession::isValid() const {
    return !sessionId.empty() &&
           !recordingId.empty() &&
           DateTimeUtility::validateDateTime(listenedAt) &&
           durationSeconds > 0;
}
