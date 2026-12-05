#include "AudioCollection.h"

#include <algorithm>
#include <stdexcept>

namespace {

template <typename T, typename IdGetter>
void addEntity(std::vector<T>& entities,
               const T& entity,
               IdGetter getId) {
    if (!entity.isValid()) {
        throw std::invalid_argument("Cannot add an invalid entity.");
    }

    const auto existing = std::find_if(
        entities.begin(),
        entities.end(),
        [&](const T& item) {
            return getId(item) == getId(entity);
        }
    );

    if (existing != entities.end()) {
        throw std::invalid_argument("An entity with this ID already exists.");
    }

    entities.push_back(entity);
}

template <typename T, typename IdGetter>
T* findEntity(std::vector<T>& entities,
              const EntityId& id,
              IdGetter getId) {
    const auto found = std::find_if(
        entities.begin(),
        entities.end(),
        [&](const T& item) {
            return getId(item) == id;
        }
    );

    return found == entities.end() ? nullptr : &(*found);
}

template <typename T, typename IdGetter>
const T* findEntity(const std::vector<T>& entities,
                    const EntityId& id,
                    IdGetter getId) {
    const auto found = std::find_if(
        entities.begin(),
        entities.end(),
        [&](const T& item) {
            return getId(item) == id;
        }
    );

    return found == entities.end() ? nullptr : &(*found);
}

template <typename T, typename IdGetter>
void removeEntity(std::vector<T>& entities,
                  const EntityId& id,
                  IdGetter getId) {
    const auto found = std::find_if(
        entities.begin(),
        entities.end(),
        [&](const T& item) {
            return getId(item) == id;
        }
    );

    if (found == entities.end()) {
        throw std::out_of_range("Cannot remove an entity that does not exist.");
    }

    entities.erase(found);
}

} // namespace

// Audio recordings

void AudioCollection::addRecording(const AudioRecording& recording) {
    addEntity(recordings, recording,
              [](const AudioRecording& item) {
                  return item.getRecordingId();
              });
}

void AudioCollection::removeRecording(const EntityId& id) {
    removeEntity(recordings, id,
                 [](const AudioRecording& item) {
                     return item.getRecordingId();
                 });
}

AudioRecording* AudioCollection::findRecording(const EntityId& id) {
    return findEntity(recordings, id,
                      [](const AudioRecording& item) {
                          return item.getRecordingId();
                      });
}

const AudioRecording* AudioCollection::findRecording(
    const EntityId& id) const {
    return findEntity(recordings, id,
                      [](const AudioRecording& item) {
                          return item.getRecordingId();
                      });
}

const std::vector<AudioRecording>& AudioCollection::getRecordings() const {
    return recordings;
}

// Audio files

void AudioCollection::addAudioFile(const AudioFile& file) {
    addEntity(audioFiles, file,
              [](const AudioFile& item) {
                  return item.getFileId();
              });
}

void AudioCollection::removeAudioFile(const EntityId& id) {
    removeEntity(audioFiles, id,
                 [](const AudioFile& item) {
                     return item.getFileId();
                 });
}

AudioFile* AudioCollection::findAudioFile(const EntityId& id) {
    return findEntity(audioFiles, id,
                      [](const AudioFile& item) {
                          return item.getFileId();
                      });
}

const AudioFile* AudioCollection::findAudioFile(const EntityId& id) const {
    return findEntity(audioFiles, id,
                      [](const AudioFile& item) {
                          return item.getFileId();
                      });
}

const std::vector<AudioFile>& AudioCollection::getAudioFiles() const {
    return audioFiles;
}

// Audio metadata

void AudioCollection::addMetadata(const AudioMetadata& item) {
    addEntity(metadata, item,
              [](const AudioMetadata& value) {
                  return value.getMetadataId();
              });
}

void AudioCollection::removeMetadata(const EntityId& id) {
    removeEntity(metadata, id,
                 [](const AudioMetadata& item) {
                     return item.getMetadataId();
                 });
}

AudioMetadata* AudioCollection::findMetadata(const EntityId& id) {
    return findEntity(metadata, id,
                      [](const AudioMetadata& item) {
                          return item.getMetadataId();
                      });
}

const AudioMetadata* AudioCollection::findMetadata(
    const EntityId& id) const {
    return findEntity(metadata, id,
                      [](const AudioMetadata& item) {
                          return item.getMetadataId();
                      });
}

const std::vector<AudioMetadata>& AudioCollection::getMetadata() const {
    return metadata;
}

// Artists

void AudioCollection::addArtist(const Artist& artist) {
    addEntity(artists, artist,
              [](const Artist& item) {
                  return item.getArtistId();
              });
}

void AudioCollection::removeArtist(const EntityId& id) {
    removeEntity(artists, id,
                 [](const Artist& item) {
                     return item.getArtistId();
                 });
}

Artist* AudioCollection::findArtist(const EntityId& id) {
    return findEntity(artists, id,
                      [](const Artist& item) {
                          return item.getArtistId();
                      });
}

const Artist* AudioCollection::findArtist(const EntityId& id) const {
    return findEntity(artists, id,
                      [](const Artist& item) {
                          return item.getArtistId();
                      });
}

const std::vector<Artist>& AudioCollection::getArtists() const {
    return artists;
}

// Contributors

void AudioCollection::addContributor(const Contributor& contributor) {
    addEntity(contributors, contributor,
              [](const Contributor& item) {
                  return item.getContributorId();
              });
}

void AudioCollection::removeContributor(const EntityId& id) {
    removeEntity(contributors, id,
                 [](const Contributor& item) {
                     return item.getContributorId();
                 });
}

Contributor* AudioCollection::findContributor(const EntityId& id) {
    return findEntity(contributors, id,
                      [](const Contributor& item) {
                          return item.getContributorId();
                      });
}

const Contributor* AudioCollection::findContributor(
    const EntityId& id) const {
    return findEntity(contributors, id,
                      [](const Contributor& item) {
                          return item.getContributorId();
                      });
}

const std::vector<Contributor>& AudioCollection::getContributors() const {
    return contributors;
}

// Contributions

void AudioCollection::addContribution(const Contribution& contribution) {
    addEntity(contributions, contribution,
              [](const Contribution& item) {
                  return item.getContributionId();
              });
}

void AudioCollection::removeContribution(const EntityId& id) {
    removeEntity(contributions, id,
                 [](const Contribution& item) {
                     return item.getContributionId();
                 });
}

Contribution* AudioCollection::findContribution(const EntityId& id) {
    return findEntity(contributions, id,
                      [](const Contribution& item) {
                          return item.getContributionId();
                      });
}

const Contribution* AudioCollection::findContribution(
    const EntityId& id) const {
    return findEntity(contributions, id,
                      [](const Contribution& item) {
                          return item.getContributionId();
                      });
}

const std::vector<Contribution>& AudioCollection::getContributions() const {
    return contributions;
}

// Albums

void AudioCollection::addAlbum(const Album& album) {
    addEntity(albums, album,
              [](const Album& item) {
                  return item.getAlbumId();
              });
}

void AudioCollection::removeAlbum(const EntityId& id) {
    removeEntity(albums, id,
                 [](const Album& item) {
                     return item.getAlbumId();
                 });
}

Album* AudioCollection::findAlbum(const EntityId& id) {
    return findEntity(albums, id,
                      [](const Album& item) {
                          return item.getAlbumId();
                      });
}

const Album* AudioCollection::findAlbum(const EntityId& id) const {
    return findEntity(albums, id,
                      [](const Album& item) {
                          return item.getAlbumId();
                      });
}

const std::vector<Album>& AudioCollection::getAlbums() const {
    return albums;
}

// Genres

void AudioCollection::addGenre(const Genre& genre) {
    addEntity(genres, genre,
              [](const Genre& item) {
                  return item.getGenreId();
              });
}

void AudioCollection::removeGenre(const EntityId& id) {
    removeEntity(genres, id,
                 [](const Genre& item) {
                     return item.getGenreId();
                 });
}

Genre* AudioCollection::findGenre(const EntityId& id) {
    return findEntity(genres, id,
                      [](const Genre& item) {
                          return item.getGenreId();
                      });
}

const Genre* AudioCollection::findGenre(const EntityId& id) const {
    return findEntity(genres, id,
                      [](const Genre& item) {
                          return item.getGenreId();
                      });
}

const std::vector<Genre>& AudioCollection::getGenres() const {
    return genres;
}

// Tags

void AudioCollection::addTag(const Tag& tag) {
    addEntity(tags, tag,
              [](const Tag& item) {
                  return item.getTagId();
              });
}

void AudioCollection::removeTag(const EntityId& id) {
    removeEntity(tags, id,
                 [](const Tag& item) {
                     return item.getTagId();
                 });
}

Tag* AudioCollection::findTag(const EntityId& id) {
    return findEntity(tags, id,
                      [](const Tag& item) {
                          return item.getTagId();
                      });
}

const Tag* AudioCollection::findTag(const EntityId& id) const {
    return findEntity(tags, id,
                      [](const Tag& item) {
                          return item.getTagId();
                      });
}

const std::vector<Tag>& AudioCollection::getTags() const {
    return tags;
}

// Collection groups

void AudioCollection::addCollectionGroup(const CollectionGroup& group) {
    addEntity(collectionGroups, group,
              [](const CollectionGroup& item) {
                  return item.getGroupId();
              });
}

void AudioCollection::removeCollectionGroup(const EntityId& id) {
    removeEntity(collectionGroups, id,
                 [](const CollectionGroup& item) {
                     return item.getGroupId();
                 });
}

CollectionGroup* AudioCollection::findCollectionGroup(const EntityId& id) {
    return findEntity(collectionGroups, id,
                      [](const CollectionGroup& item) {
                          return item.getGroupId();
                      });
}

const CollectionGroup* AudioCollection::findCollectionGroup(
    const EntityId& id) const {
    return findEntity(collectionGroups, id,
                      [](const CollectionGroup& item) {
                          return item.getGroupId();
                      });
}

const std::vector<CollectionGroup>&
AudioCollection::getCollectionGroups() const {
    return collectionGroups;
}

// Playlists

void AudioCollection::addPlaylist(const Playlist& playlist) {
    addEntity(playlists, playlist,
              [](const Playlist& item) {
                  return item.getPlaylistId();
              });
}

void AudioCollection::removePlaylist(const EntityId& id) {
    removeEntity(playlists, id,
                 [](const Playlist& item) {
                     return item.getPlaylistId();
                 });
}

Playlist* AudioCollection::findPlaylist(const EntityId& id) {
    return findEntity(playlists, id,
                      [](const Playlist& item) {
                          return item.getPlaylistId();
                      });
}

const Playlist* AudioCollection::findPlaylist(const EntityId& id) const {
    return findEntity(playlists, id,
                      [](const Playlist& item) {
                          return item.getPlaylistId();
                      });
}

const std::vector<Playlist>& AudioCollection::getPlaylists() const {
    return playlists;
}

// Ratings

void AudioCollection::addRating(const Rating& rating) {
    addEntity(ratings, rating,
              [](const Rating& item) {
                  return item.getRatingId();
              });
}

void AudioCollection::removeRating(const EntityId& id) {
    removeEntity(ratings, id,
                 [](const Rating& item) {
                     return item.getRatingId();
                 });
}

Rating* AudioCollection::findRating(const EntityId& id) {
    return findEntity(ratings, id,
                      [](const Rating& item) {
                          return item.getRatingId();
                      });
}

const Rating* AudioCollection::findRating(const EntityId& id) const {
    return findEntity(ratings, id,
                      [](const Rating& item) {
                          return item.getRatingId();
                      });
}

const std::vector<Rating>& AudioCollection::getRatings() const {
    return ratings;
}

// Reviews

void AudioCollection::addReview(const Review& review) {
    addEntity(reviews, review,
              [](const Review& item) {
                  return item.getReviewId();
              });
}

void AudioCollection::removeReview(const EntityId& id) {
    removeEntity(reviews, id,
                 [](const Review& item) {
                     return item.getReviewId();
                 });
}

Review* AudioCollection::findReview(const EntityId& id) {
    return findEntity(reviews, id,
                      [](const Review& item) {
                          return item.getReviewId();
                      });
}

const Review* AudioCollection::findReview(const EntityId& id) const {
    return findEntity(reviews, id,
                      [](const Review& item) {
                          return item.getReviewId();
                      });
}

const std::vector<Review>& AudioCollection::getReviews() const {
    return reviews;
}

// Owned objects

ListeningHistory& AudioCollection::getListeningHistory() {
    return listeningHistory;
}

const ListeningHistory& AudioCollection::getListeningHistory() const {
    return listeningHistory;
}

LibrarySettings& AudioCollection::getLibrarySettings() {
    return librarySettings;
}

const LibrarySettings& AudioCollection::getLibrarySettings() const {
    return librarySettings;
}

// Collection information

std::size_t AudioCollection::getRecordingCount() const {
    return recordings.size();
}

std::size_t AudioCollection::getArtistCount() const {
    return artists.size();
}

std::size_t AudioCollection::getAlbumCount() const {
    return albums.size();
}

bool AudioCollection::isEmpty() const {
    return recordings.empty() &&
           audioFiles.empty() &&
           metadata.empty() &&
           artists.empty() &&
           contributors.empty() &&
           contributions.empty() &&
           albums.empty() &&
           genres.empty() &&
           tags.empty() &&
           collectionGroups.empty() &&
           playlists.empty() &&
           ratings.empty() &&
           reviews.empty() &&
           !listeningHistory.hasSessions();
}

bool AudioCollection::isValid() const {
    if (!librarySettings.isValid() || !listeningHistory.isValid()) {
        return false;
    }

    const auto allValid = [](const auto& entities) {
        return std::all_of(
            entities.begin(),
            entities.end(),
            [](const auto& entity) {
                return entity.isValid();
            }
        );
    };

    return allValid(recordings) &&
           allValid(audioFiles) &&
           allValid(metadata) &&
           allValid(artists) &&
           allValid(contributors) &&
           allValid(contributions) &&
           allValid(albums) &&
           allValid(genres) &&
           allValid(tags) &&
           allValid(collectionGroups) &&
           allValid(playlists) &&
           allValid(ratings) &&
           allValid(reviews);
}
