#ifndef ALBUM_TRACK_H
#define ALBUM_TRACK_H

#include "Types.h"

class AlbumTrack {
private:
    EntityId trackId;
    EntityId recordingId;
    int trackNumber;
    int discNumber;

public:
    AlbumTrack(const EntityId& trackId,
               const EntityId& recordingId,
               int trackNumber,
               int discNumber = 1);

    const EntityId& getTrackId() const;
    const EntityId& getRecordingId() const;
    int getTrackNumber() const;
    int getDiscNumber() const;

    void updateTrackNumber(int newTrackNumber);
    void updateDiscNumber(int newDiscNumber);

    bool matchesRecording(const EntityId& id) const;
    bool occupiesPosition(int disc, int track) const;
    bool isValid() const;
};

#endif
