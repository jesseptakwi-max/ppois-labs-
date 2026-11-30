#ifndef AUDIO_COLLECTION_H
#define AUDIO_COLLECTION_H

#include "Album.h"
#include "Artist.h"
#include "AudioFile.h"
#include "AudioMetadata.h"
#include "AudioRecording.h"
#include "CollectionGroup.h"
#include "Contribution.h"
#include "Contributor.h"
#include "Genre.h"
#include "LibrarySettings.h"
#include "ListeningHistory.h"
#include "Playlist.h"
#include "Rating.h"
#include "Review.h"
#include "Tag.h"

#include <string>
#include <vector>

class AudioCollection {
private:
    std::vector<AudioRecording> recordings;
    std::vector<AudioFile> audioFiles;
    std::vector<AudioMetadata> metadata;
    std::vector<Artist> artists;
    std::vector<Contributor> contributors;
    std::vector<Contribution> contributions;
    std::vector<Album> albums;
    std::vector<Genre> genres;
    std::vector<Tag> tags;
    std::vector<CollectionGroup> collectionGroups;
    std::vector<Playlist> playlists;
    std::vector<Rating> ratings;
    std::vector<Review> reviews;

    ListeningHistory listeningHistory;
    LibrarySettings librarySettings;

public:
    AudioCollection() = default;

    // Audio recordings
    void addRecording(const AudioRecording& recording);
    void removeRecording(const EntityId& id);
    AudioRecording* findRecording(const EntityId& id);
    const AudioRecording* findRecording(const EntityId& id) const;
    const std::vector<AudioRecording>& getRecordings() const;

    // Audio files
    void addAudioFile(const AudioFile& file);
    void removeAudioFile(const EntityId& id);
    AudioFile* findAudioFile(const EntityId& id);
    const AudioFile* findAudioFile(const EntityId& id) const;
    const std::vector<AudioFile>& getAudioFiles() const;

    // Audio metadata
    void addMetadata(const AudioMetadata& item);
    void removeMetadata(const EntityId& id);
    AudioMetadata* findMetadata(const EntityId& id);
    const AudioMetadata* findMetadata(const EntityId& id) const;
    const std::vector<AudioMetadata>& getMetadata() const;

    // Artists
    void addArtist(const Artist& artist);
    void removeArtist(const EntityId& id);
    Artist* findArtist(const EntityId& id);
    const Artist* findArtist(const EntityId& id) const;
    const std::vector<Artist>& getArtists() const;

    // Contributors
    void addContributor(const Contributor& contributor);
    void removeContributor(const EntityId& id);
    Contributor* findContributor(const EntityId& id);
    const Contributor* findContributor(const EntityId& id) const;
    const std::vector<Contributor>& getContributors() const;

    // Contributions
    void addContribution(const Contribution& contribution);
    void removeContribution(const EntityId& id);
    Contribution* findContribution(const EntityId& id);
    const Contribution* findContribution(const EntityId& id) const;
    const std::vector<Contribution>& getContributions() const;

    // Albums
    void addAlbum(const Album& album);
    void removeAlbum(const EntityId& id);
    Album* findAlbum(const EntityId& id);
    const Album* findAlbum(const EntityId& id) const;
    const std::vector<Album>& getAlbums() const;

    // Genres
    void addGenre(const Genre& genre);
    void removeGenre(const EntityId& id);
    Genre* findGenre(const EntityId& id);
    const Genre* findGenre(const EntityId& id) const;
    const std::vector<Genre>& getGenres() const;

    // Tags
    void addTag(const Tag& tag);
    void removeTag(const EntityId& id);
    Tag* findTag(const EntityId& id);
    const Tag* findTag(const EntityId& id) const;
    const std::vector<Tag>& getTags() const;

    // Collection groups
    void addCollectionGroup(const CollectionGroup& group);
    void removeCollectionGroup(const EntityId& id);
    CollectionGroup* findCollectionGroup(const EntityId& id);
    const CollectionGroup* findCollectionGroup(const EntityId& id) const;
    const std::vector<CollectionGroup>& getCollectionGroups() const;

    // Playlists
    void addPlaylist(const Playlist& playlist);
    void removePlaylist(const EntityId& id);
    Playlist* findPlaylist(const EntityId& id);
    const Playlist* findPlaylist(const EntityId& id) const;
    const std::vector<Playlist>& getPlaylists() const;

    // Ratings
    void addRating(const Rating& rating);
    void removeRating(const EntityId& id);
    Rating* findRating(const EntityId& id);
    const Rating* findRating(const EntityId& id) const;
    const std::vector<Rating>& getRatings() const;

    // Reviews
    void addReview(const Review& review);
    void removeReview(const EntityId& id);
    Review* findReview(const EntityId& id);
    const Review* findReview(const EntityId& id) const;
    const std::vector<Review>& getReviews() const;

    // Owned objects
    ListeningHistory& getListeningHistory();
    const ListeningHistory& getListeningHistory() const;

    LibrarySettings& getLibrarySettings();
    const LibrarySettings& getLibrarySettings() const;

    // Collection information
    std::size_t getRecordingCount() const;
    std::size_t getArtistCount() const;
    std::size_t getAlbumCount() const;
    bool isEmpty() const;
    bool isValid() const;
};

#endif
