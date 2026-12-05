# Class Reference

This reference is generated from the C++ header declarations in `include/`.
Fields are taken from private/protected sections. Public declarations are
listed as declared in the headers; implementation details are in `src/`.

## `Album`

*Declared in `include/Album.h`.*

### Data members

- `EntityId albumId;`
- `std::string title;`
- `Date releaseDate;`
- `std::string description;`
- `std::string recordLabel;`
- `std::vector<EntityId> artistIds;`
- `std::vector<AlbumTrack> tracks;`

### Public declarations

- `Album(const EntityId& albumId, const std::string& title, const Date& releaseDate = "", const std::string& description = "", const std::string& recordLabel = "");`
- `const EntityId& getAlbumId() const;`
- `const std::string& getTitle() const;`
- `const Date& getReleaseDate() const;`
- `const std::string& getDescription() const;`
- `const std::string& getRecordLabel() const;`
- `const std::vector<EntityId>& getArtistIds() const;`
- `const std::vector<AlbumTrack>& getTracks() const;`
- `void updateTitle(const std::string& newTitle);`
- `void updateReleaseDate(const Date& newReleaseDate);`
- `void updateDescription(const std::string& newDescription);`
- `void updateRecordLabel(const std::string& newRecordLabel);`
- `void addArtist(const EntityId& artistId);`
- `void removeArtist(const EntityId& artistId);`
- `void addTrack(const AlbumTrack& track);`
- `void removeTrack(const EntityId& trackId);`
- `void updateTrackPosition( const EntityId& trackId, int newDiscNumber, int newTrackNumber );`
- `const AlbumTrack* findTrack(const EntityId& trackId) const;`
- `bool containsRecording(const EntityId& recordingId) const;`
- `bool hasArtist(const EntityId& artistId) const;`
- `bool hasTracks() const;`
- `std::size_t getTrackCount() const;`
- `bool isValid() const;`

## `AlbumService`

*Declared in `include/AlbumService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addAlbum(AudioCollection& collection, const Album& album) const;`
- `void removeAlbum(AudioCollection& collection, const EntityId& albumId) const;`
- `const Album* findAlbum( const AudioCollection& collection, const EntityId& albumId ) const;`
- `const std::vector<Album>& getAllAlbums( const AudioCollection& collection ) const;`
- `std::size_t getAlbumCount(const AudioCollection& collection) const;`
- `void updateTitle( AudioCollection& collection, const EntityId& albumId, const std::string& title ) const;`
- `void updateReleaseDate( AudioCollection& collection, const EntityId& albumId, const Date& releaseDate ) const;`
- `void updateDescription( AudioCollection& collection, const EntityId& albumId, const std::string& description ) const;`
- `void updateRecordLabel( AudioCollection& collection, const EntityId& albumId, const std::string& recordLabel ) const;`
- `void addArtist( AudioCollection& collection, const EntityId& albumId, const EntityId& artistId ) const;`
- `void removeArtist( AudioCollection& collection, const EntityId& albumId, const EntityId& artistId ) const;`
- `void addTrack( AudioCollection& collection, const EntityId& albumId, const AlbumTrack& track ) const;`
- `void removeTrack( AudioCollection& collection, const EntityId& albumId, const EntityId& trackId ) const;`
- `void updateTrackPosition( AudioCollection& collection, const EntityId& albumId, const EntityId& trackId, int discNumber, int trackNumber ) const;`
- `const AlbumTrack* findTrack( const AudioCollection& collection, const EntityId& albumId, const EntityId& trackId ) const;`

## `AlbumTrack`

*Declared in `include/AlbumTrack.h`.*

### Data members

- `EntityId trackId;`
- `EntityId recordingId;`
- `int trackNumber;`
- `int discNumber;`

### Public declarations

- `AlbumTrack(const EntityId& trackId, const EntityId& recordingId, int trackNumber, int discNumber = 1);`
- `const EntityId& getTrackId() const;`
- `const EntityId& getRecordingId() const;`
- `int getTrackNumber() const;`
- `int getDiscNumber() const;`
- `void updateTrackNumber(int newTrackNumber);`
- `void updateDiscNumber(int newDiscNumber);`
- `bool matchesRecording(const EntityId& id) const;`
- `bool occupiesPosition(int disc, int track) const;`
- `bool isValid() const;`

## `Artist`

*Declared in `include/Artist.h`.*

### Data members

- `EntityId artistId;`
- `std::string name;`
- `std::string biography;`
- `std::string country;`
- `Date birthDate;`
- `std::string website;`
- `bool active;`

### Public declarations

- `Artist(const EntityId& artistId, const std::string& name, const std::string& biography = "", const std::string& country = "", const Date& birthDate = "", const std::string& website = "", bool active = true);`
- `const EntityId& getArtistId() const;`
- `const std::string& getName() const;`
- `const std::string& getBiography() const;`
- `const std::string& getCountry() const;`
- `const Date& getBirthDate() const;`
- `const std::string& getWebsite() const;`
- `bool isActive() const;`
- `void updateName(const std::string& newName);`
- `void updateBiography(const std::string& newBiography);`
- `void updateCountry(const std::string& newCountry);`
- `void updateBirthDate(const Date& newBirthDate);`
- `void updateWebsite(const std::string& newWebsite);`
- `void activate();`
- `void deactivate();`
- `bool hasWebsite() const;`
- `bool hasBirthDate() const;`
- `bool isValid() const;`

## `ArtistService`

*Declared in `include/ArtistService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addArtist(AudioCollection& collection, const Artist& artist) const;`
- `void removeArtist(AudioCollection& collection, const EntityId& artistId) const;`
- `const Artist* findArtist( const AudioCollection& collection, const EntityId& artistId ) const;`
- `std::vector<Artist> getActiveArtists( const AudioCollection& collection ) const;`
- `const std::vector<Artist>& getAllArtists( const AudioCollection& collection ) const;`
- `std::size_t getArtistCount(const AudioCollection& collection) const;`
- `void updateName( AudioCollection& collection, const EntityId& artistId, const std::string& name ) const;`
- `void updateBiography( AudioCollection& collection, const EntityId& artistId, const std::string& biography ) const;`
- `void updateCountry( AudioCollection& collection, const EntityId& artistId, const std::string& country ) const;`
- `void updateBirthDate( AudioCollection& collection, const EntityId& artistId, const Date& birthDate ) const;`
- `void updateWebsite( AudioCollection& collection, const EntityId& artistId, const std::string& website ) const;`
- `void activateArtist( AudioCollection& collection, const EntityId& artistId ) const;`
- `void deactivateArtist( AudioCollection& collection, const EntityId& artistId ) const;`

## `AudioCollection`

*Declared in `include/AudioCollection.h`.*

### Data members

- `std::vector<AudioRecording> recordings;`
- `std::vector<AudioFile> audioFiles;`
- `std::vector<AudioMetadata> metadata;`
- `std::vector<Artist> artists;`
- `std::vector<Contributor> contributors;`
- `std::vector<Contribution> contributions;`
- `std::vector<Album> albums;`
- `std::vector<Genre> genres;`
- `std::vector<Tag> tags;`
- `std::vector<CollectionGroup> collectionGroups;`
- `std::vector<Playlist> playlists;`
- `std::vector<Rating> ratings;`
- `std::vector<Review> reviews;`
- `ListeningHistory listeningHistory;`
- `LibrarySettings librarySettings;`

### Public declarations

- `AudioCollection() = default;`
- `void addRecording(const AudioRecording& recording);`
- `void removeRecording(const EntityId& id);`
- `AudioRecording* findRecording(const EntityId& id);`
- `const AudioRecording* findRecording(const EntityId& id) const;`
- `const std::vector<AudioRecording>& getRecordings() const;`
- `void addAudioFile(const AudioFile& file);`
- `void removeAudioFile(const EntityId& id);`
- `AudioFile* findAudioFile(const EntityId& id);`
- `const AudioFile* findAudioFile(const EntityId& id) const;`
- `const std::vector<AudioFile>& getAudioFiles() const;`
- `void addMetadata(const AudioMetadata& item);`
- `void removeMetadata(const EntityId& id);`
- `AudioMetadata* findMetadata(const EntityId& id);`
- `const AudioMetadata* findMetadata(const EntityId& id) const;`
- `const std::vector<AudioMetadata>& getMetadata() const;`
- `void addArtist(const Artist& artist);`
- `void removeArtist(const EntityId& id);`
- `Artist* findArtist(const EntityId& id);`
- `const Artist* findArtist(const EntityId& id) const;`
- `const std::vector<Artist>& getArtists() const;`
- `void addContributor(const Contributor& contributor);`
- `void removeContributor(const EntityId& id);`
- `Contributor* findContributor(const EntityId& id);`
- `const Contributor* findContributor(const EntityId& id) const;`
- `const std::vector<Contributor>& getContributors() const;`
- `void addContribution(const Contribution& contribution);`
- `void removeContribution(const EntityId& id);`
- `Contribution* findContribution(const EntityId& id);`
- `const Contribution* findContribution(const EntityId& id) const;`
- `const std::vector<Contribution>& getContributions() const;`
- `void addAlbum(const Album& album);`
- `void removeAlbum(const EntityId& id);`
- `Album* findAlbum(const EntityId& id);`
- `const Album* findAlbum(const EntityId& id) const;`
- `const std::vector<Album>& getAlbums() const;`
- `void addGenre(const Genre& genre);`
- `void removeGenre(const EntityId& id);`
- `Genre* findGenre(const EntityId& id);`
- `const Genre* findGenre(const EntityId& id) const;`
- `const std::vector<Genre>& getGenres() const;`
- `void addTag(const Tag& tag);`
- `void removeTag(const EntityId& id);`
- `Tag* findTag(const EntityId& id);`
- `const Tag* findTag(const EntityId& id) const;`
- `const std::vector<Tag>& getTags() const;`
- `void addCollectionGroup(const CollectionGroup& group);`
- `void removeCollectionGroup(const EntityId& id);`
- `CollectionGroup* findCollectionGroup(const EntityId& id);`
- `const CollectionGroup* findCollectionGroup(const EntityId& id) const;`
- `const std::vector<CollectionGroup>& getCollectionGroups() const;`
- `void addPlaylist(const Playlist& playlist);`
- `void removePlaylist(const EntityId& id);`
- `Playlist* findPlaylist(const EntityId& id);`
- `const Playlist* findPlaylist(const EntityId& id) const;`
- `const std::vector<Playlist>& getPlaylists() const;`
- `void addRating(const Rating& rating);`
- `void removeRating(const EntityId& id);`
- `Rating* findRating(const EntityId& id);`
- `const Rating* findRating(const EntityId& id) const;`
- `const std::vector<Rating>& getRatings() const;`
- `void addReview(const Review& review);`
- `void removeReview(const EntityId& id);`
- `Review* findReview(const EntityId& id);`
- `const Review* findReview(const EntityId& id) const;`
- `const std::vector<Review>& getReviews() const;`
- `ListeningHistory& getListeningHistory();`
- `const ListeningHistory& getListeningHistory() const;`
- `LibrarySettings& getLibrarySettings();`
- `const LibrarySettings& getLibrarySettings() const;`
- `std::size_t getRecordingCount() const;`
- `std::size_t getArtistCount() const;`
- `std::size_t getAlbumCount() const;`
- `bool isEmpty() const;`
- `bool isValid() const;`

## `AudioFile`

*Declared in `include/AudioFile.h`.*

### Data members

- `EntityId fileId;`
- `std::filesystem::path filePath;`
- `std::string fileName;`
- `AudioFormat format;`
- `FileSize fileSize;`
- `int bitrate;`
- `int sampleRate;`
- `int channels;`

### Public declarations

- `AudioFile(const EntityId& fileId, const std::filesystem::path& filePath, AudioFormat format, FileSize fileSize = 0, int bitrate = 0, int sampleRate = 0, int channels = 0);`
- `const EntityId& getFileId() const;`
- `const std::filesystem::path& getFilePath() const;`
- `const std::string& getFileName() const;`
- `AudioFormat getFormat() const;`
- `FileSize getFileSize() const;`
- `int getBitrate() const;`
- `int getSampleRate() const;`
- `int getChannels() const;`
- `void updateFilePath(const std::filesystem::path& newPath);`
- `void updateTechnicalDetails(FileSize newFileSize, int newBitrate, int newSampleRate, int newChannels);`
- `bool fileExists() const;`
- `bool hasSupportedFormat() const;`
- `bool extensionMatchesFormat() const;`
- `bool isValid() const;`

## `AudioFileService`

*Declared in `include/AudioFileService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addAudioFile(AudioCollection& collection, const AudioFile& file) const;`
- `void removeAudioFile(AudioCollection& collection, const EntityId& fileId) const;`
- `AudioFile* findAudioFile( AudioCollection& collection, const EntityId& fileId ) const;`
- `const std::vector<AudioFile>& getAllAudioFiles( const AudioCollection& collection ) const;`
- `std::vector<AudioFile> findByFormat( const AudioCollection& collection, AudioFormat format ) const;`
- `std::size_t getAudioFileCount( const AudioCollection& collection ) const;`
- `void updateFilePath( AudioCollection& collection, const EntityId& fileId, const std::filesystem::path& newPath ) const;`
- `void updateTechnicalDetails( AudioCollection& collection, const EntityId& fileId, FileSize fileSize, int bitrate, int sampleRate, int channels ) const;`
- `bool fileExists( const AudioCollection& collection, const EntityId& fileId ) const;`
- `bool extensionMatchesFormat( const AudioCollection& collection, const EntityId& fileId ) const;`

## `AudioMetadata`

*Declared in `include/AudioMetadata.h`.*

### Data members

- `EntityId metadataId;`
- `std::string title;`
- `std::string subtitle;`
- `std::string copyright;`
- `std::string publisher;`
- `std::string composer;`
- `int year;`
- `std::string comments;`

### Public declarations

- `AudioMetadata(const EntityId& metadataId, const std::string& title, const std::string& subtitle = "", const std::string& copyright = "", const std::string& publisher = "", const std::string& composer = "", int year = 0, const std::string& comments = "");`
- `const EntityId& getMetadataId() const;`
- `const std::string& getTitle() const;`
- `const std::string& getSubtitle() const;`
- `const std::string& getCopyright() const;`
- `const std::string& getPublisher() const;`
- `const std::string& getComposer() const;`
- `int getYear() const;`
- `const std::string& getComments() const;`
- `void updateTitle(const std::string& newTitle);`
- `void updateSubtitle(const std::string& newSubtitle);`
- `void updateCopyright(const std::string& newCopyright);`
- `void updatePublisher(const std::string& newPublisher);`
- `void updateComposer(const std::string& newComposer);`
- `void updateYear(int newYear);`
- `void updateComments(const std::string& newComments);`
- `bool hasPublisher() const;`
- `bool hasComposer() const;`
- `bool hasCopyright() const;`
- `bool hasReleaseYear() const;`
- `bool isValid() const;`

## `AudioMetadataService`

*Declared in `include/AudioMetadataService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addMetadata(AudioCollection& collection, const AudioMetadata& metadata) const;`
- `void removeMetadata(AudioCollection& collection, const EntityId& metadataId) const;`
- `const AudioMetadata* findMetadata( const AudioCollection& collection, const EntityId& metadataId ) const;`
- `const std::vector<AudioMetadata>& getAllMetadata( const AudioCollection& collection ) const;`
- `std::size_t getMetadataCount( const AudioCollection& collection ) const;`
- `void updateTitle(AudioCollection& collection, const EntityId& metadataId, const std::string& title) const;`
- `void updateSubtitle(AudioCollection& collection, const EntityId& metadataId, const std::string& subtitle) const;`
- `void updateCopyright(AudioCollection& collection, const EntityId& metadataId, const std::string& copyright) const;`
- `void updatePublisher(AudioCollection& collection, const EntityId& metadataId, const std::string& publisher) const;`
- `void updateComposer(AudioCollection& collection, const EntityId& metadataId, const std::string& composer) const;`
- `void updateYear(AudioCollection& collection, const EntityId& metadataId, int year) const;`
- `void updateComments(AudioCollection& collection, const EntityId& metadataId, const std::string& comments) const;`

## `AudioRecording`

*Declared in `include/AudioRecording.h`.*

### Data members

- `EntityId recordingId;`
- `std::string title;`
- `std::string description;`
- `Duration duration;`
- `Date releaseDate;`
- `std::string language;`
- `int trackNumber;`
- `bool favorite;`
- `bool archived;`
- `EntityId fileId;`
- `EntityId metadataId;`
- `EntityId albumId;`
- `std::vector<EntityId> artistIds;`
- `std::vector<EntityId> genreIds;`
- `std::vector<EntityId> tagIds;`

### Public declarations

- `AudioRecording(const EntityId& recordingId, const std::string& title, Duration duration, const Date& releaseDate = "", const std::string& description = "", const std::string& language = "", int trackNumber = 0, const EntityId& fileId = "", const EntityId& metadataId = "", const EntityId& albumId = "");`
- `const EntityId& getRecordingId() const;`
- `const std::string& getTitle() const;`
- `const std::string& getDescription() const;`
- `Duration getDuration() const;`
- `const Date& getReleaseDate() const;`
- `const std::string& getLanguage() const;`
- `int getTrackNumber() const;`
- `bool isFavorite() const;`
- `bool isArchived() const;`
- `const EntityId& getFileId() const;`
- `const EntityId& getMetadataId() const;`
- `const EntityId& getAlbumId() const;`
- `const std::vector<EntityId>& getArtistIds() const;`
- `const std::vector<EntityId>& getGenreIds() const;`
- `const std::vector<EntityId>& getTagIds() const;`
- `void updateTitle(const std::string& newTitle);`
- `void updateDescription(const std::string& newDescription);`
- `void updateDuration(Duration newDuration);`
- `void updateReleaseDate(const Date& newReleaseDate);`
- `void updateLanguage(const std::string& newLanguage);`
- `void updateTrackNumber(int newTrackNumber);`
- `void setFileId(const EntityId& newFileId);`
- `void setMetadataId(const EntityId& newMetadataId);`
- `void setAlbumId(const EntityId& newAlbumId);`
- `void removeAlbum();`
- `void addArtist(const EntityId& artistId);`
- `void removeArtist(const EntityId& artistId);`
- `void addGenre(const EntityId& genreId);`
- `void removeGenre(const EntityId& genreId);`
- `void addTag(const EntityId& tagId);`
- `void removeTag(const EntityId& tagId);`
- `void markFavorite();`
- `void removeFavorite();`
- `void archive();`
- `void restore();`
- `bool hasArtist(const EntityId& artistId) const;`
- `bool hasGenre(const EntityId& genreId) const;`
- `bool hasTag(const EntityId& tagId) const;`
- `bool hasFile() const;`
- `bool hasMetadata() const;`
- `bool hasAlbum() const;`
- `bool isValid() const;`

## `BackupRecord`

*Declared in `include/BackupRecord.h`.*

### Data members

- `EntityId backupId;`
- `std::filesystem::path backupPath;`
- `DateTime createdAt;`
- `BackupStatus status;`

### Public declarations

- `BackupRecord( const EntityId& backupId, const std::filesystem::path& backupPath, const DateTime& createdAt, BackupStatus status = BackupStatus::Successful );`
- `const EntityId& getBackupId() const;`
- `const std::filesystem::path& getBackupPath() const;`
- `const DateTime& getCreatedAt() const;`
- `BackupStatus getStatus() const;`
- `bool isSuccessful() const;`
- `bool isRestored() const;`
- `void markRestored();`
- `bool isValid() const;`

## `BackupService`

*Declared in `include/BackupService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `BackupRecord createBackup( const AudioCollection& collection, const std::filesystem::path& backupDirectory ) const;`
- `std::vector<std::filesystem::path> listBackups( const std::filesystem::path& backupDirectory ) const;`
- `BackupRecord restoreBackup( AudioCollection& collection, const std::filesystem::path& backupPath ) const;`
- `void enforceRetention( const std::filesystem::path& backupDirectory, std::size_t maximumCount ) const;`

## `CollectionGroup`

*Declared in `include/CollectionGroup.h`.*

### Data members

- `EntityId groupId;`
- `std::string name;`
- `std::string description;`
- `std::vector<EntityId> recordingIds;`
- `bool active;`

### Public declarations

- `CollectionGroup( const EntityId& groupId, const std::string& name, const std::string& description = "", bool active = true );`
- `const EntityId& getGroupId() const;`
- `const std::string& getName() const;`
- `const std::string& getDescription() const;`
- `const std::vector<EntityId>& getRecordingIds() const;`
- `bool isActive() const;`
- `void updateName(const std::string& newName);`
- `void updateDescription(const std::string& newDescription);`
- `void addRecording(const EntityId& recordingId);`
- `void removeRecording(const EntityId& recordingId);`
- `void clearRecordings();`
- `void activate();`
- `void deactivate();`
- `bool containsRecording(const EntityId& recordingId) const;`
- `bool hasRecordings() const;`
- `std::size_t getRecordingCount() const;`
- `bool isValid() const;`

## `CollectionGroupService`

*Declared in `include/CollectionGroupService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addGroup( AudioCollection& collection, const CollectionGroup& group ) const;`
- `void removeGroup( AudioCollection& collection, const EntityId& groupId ) const;`
- `const CollectionGroup* findGroup( const AudioCollection& collection, const EntityId& groupId ) const;`
- `const std::vector<CollectionGroup>& getAllGroups( const AudioCollection& collection ) const;`
- `std::size_t getGroupCount(const AudioCollection& collection) const;`
- `void updateName( AudioCollection& collection, const EntityId& groupId, const std::string& name ) const;`
- `void updateDescription( AudioCollection& collection, const EntityId& groupId, const std::string& description ) const;`
- `void addRecording( AudioCollection& collection, const EntityId& groupId, const EntityId& recordingId ) const;`
- `void removeRecording( AudioCollection& collection, const EntityId& groupId, const EntityId& recordingId ) const;`
- `void activateGroup( AudioCollection& collection, const EntityId& groupId ) const;`
- `void deactivateGroup( AudioCollection& collection, const EntityId& groupId ) const;`

## `CollectionService`

*Declared in `include/CollectionService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addRecording( AudioCollection& collection, const AudioRecording& recording ) const;`
- `void removeRecording( AudioCollection& collection, const EntityId& recordingId ) const;`
- `const AudioRecording* findRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `const std::vector<AudioRecording>& getAllRecordings( const AudioCollection& collection ) const;`
- `std::size_t getRecordingCount( const AudioCollection& collection ) const;`
- `void markFavorite( AudioCollection& collection, const EntityId& recordingId ) const;`
- `void removeFavorite( AudioCollection& collection, const EntityId& recordingId ) const;`
- `void archiveRecording( AudioCollection& collection, const EntityId& recordingId ) const;`
- `void restoreRecording( AudioCollection& collection, const EntityId& recordingId ) const;`
- `ValidationResult validateCollection( const AudioCollection& collection ) const;`

## `Contribution`

*Declared in `include/Contribution.h`.*

### Data members

- `EntityId contributionId;`
- `EntityId recordingId;`
- `EntityId contributorId;`
- `ContributionRole role;`
- `std::string contributionDescription;`

### Public declarations

- `Contribution(const EntityId& contributionId, const EntityId& recordingId, const EntityId& contributorId, ContributionRole role, const std::string& contributionDescription = "");`
- `const EntityId& getContributionId() const;`
- `const EntityId& getRecordingId() const;`
- `const EntityId& getContributorId() const;`
- `ContributionRole getRole() const;`
- `const std::string& getDescription() const;`
- `void updateRole(ContributionRole newRole);`
- `void updateDescription(const std::string& newDescription);`
- `bool matchesRecording(const EntityId& id) const;`
- `bool matchesContributor(const EntityId& id) const;`
- `bool hasDescription() const;`
- `bool isValid() const;`

## `ContributionService`

*Declared in `include/ContributionService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addContribution(AudioCollection& collection, const Contribution& contribution) const;`
- `void removeContribution(AudioCollection& collection, const EntityId& contributionId) const;`
- `const Contribution* findContribution( const AudioCollection& collection, const EntityId& contributionId ) const;`
- `const std::vector<Contribution>& getAllContributions( const AudioCollection& collection ) const;`
- `std::vector<Contribution> findByRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `std::vector<Contribution> findByContributor( const AudioCollection& collection, const EntityId& contributorId ) const;`
- `std::size_t getContributionCount( const AudioCollection& collection ) const;`
- `void updateRole(AudioCollection& collection, const EntityId& id, ContributionRole role) const;`
- `void updateDescription(AudioCollection& collection, const EntityId& id, const std::string& description) const;`

## `Contributor`

*Declared in `include/Contributor.h`.*

### Data members

- `EntityId contributorId;`
- `std::string name;`
- `std::string biography;`
- `std::string contactInformation;`
- `std::string country;`

### Public declarations

- `Contributor(const EntityId& contributorId, const std::string& name, const std::string& biography = "", const std::string& contactInformation = "", const std::string& country = "");`
- `const EntityId& getContributorId() const;`
- `const std::string& getName() const;`
- `const std::string& getBiography() const;`
- `const std::string& getContactInformation() const;`
- `const std::string& getCountry() const;`
- `void updateName(const std::string& newName);`
- `void updateBiography(const std::string& newBiography);`
- `void updateContactInformation(const std::string& newContactInformation);`
- `void updateCountry(const std::string& newCountry);`
- `bool hasContactInformation() const;`
- `bool hasBiography() const;`
- `bool isValid() const;`

## `ContributorService`

*Declared in `include/ContributorService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addContributor(AudioCollection& collection, const Contributor& contributor) const;`
- `void removeContributor(AudioCollection& collection, const EntityId& contributorId) const;`
- `const Contributor* findContributor( const AudioCollection& collection, const EntityId& contributorId ) const;`
- `const std::vector<Contributor>& getAllContributors( const AudioCollection& collection ) const;`
- `std::size_t getContributorCount( const AudioCollection& collection ) const;`
- `void updateName(AudioCollection& collection, const EntityId& id, const std::string& name) const;`
- `void updateBiography(AudioCollection& collection, const EntityId& id, const std::string& biography) const;`
- `void updateContactInformation(AudioCollection& collection, const EntityId& id, const std::string& contact) const;`
- `void updateCountry(AudioCollection& collection, const EntityId& id, const std::string& country) const;`

## `DateTimeUtility`

*Declared in `include/DateTimeUtility.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `static bool validateDate(const Date& date);`
- `static bool validateDateTime(const DateTime& dateTime);`
- `static Date currentDate();`
- `static DateTime currentDateTime();`
- `static bool isFutureDateTime(const DateTime& dateTime);`
- `static int extractYear(const Date& date);`
- `static Duration calculateDurationSeconds( const DateTime& start, const DateTime& end );`

## `DuplicateDetectionService`

*Declared in `include/DuplicateDetectionService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `std::vector<DuplicateMatch> findDuplicates( const AudioCollection& collection ) const;`
- `std::vector<DuplicateMatch> findDuplicatesFor( const AudioCollection& collection, const EntityId& recordingId ) const;`

## `DuplicateMatch`

*Declared in `include/DuplicateMatch.h`.*

### Data members

- `EntityId firstRecordingId;`
- `EntityId secondRecordingId;`
- `int similarityScore;`
- `std::vector<std::string> reasons;`

### Public declarations

- `DuplicateMatch(const EntityId& firstRecordingId, const EntityId& secondRecordingId, int similarityScore, const std::vector<std::string>& reasons);`
- `const EntityId& getFirstRecordingId() const;`
- `const EntityId& getSecondRecordingId() const;`
- `int getSimilarityScore() const;`
- `const std::vector<std::string>& getReasons() const;`
- `bool isHighConfidence() const;`
- `bool isValid() const;`

## `AudioCollectionException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit AudioCollectionException(const std::string& message) : std::runtime_error(message) {};`

## `RecordingNotFoundException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit RecordingNotFoundException(const std::string& message) : AudioCollectionException(message) {};`

## `ArtistNotFoundException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit ArtistNotFoundException(const std::string& message) : AudioCollectionException(message) {};`

## `AlbumNotFoundException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit AlbumNotFoundException(const std::string& message) : AudioCollectionException(message) {};`

## `PlaylistNotFoundException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit PlaylistNotFoundException(const std::string& message) : AudioCollectionException(message) {};`

## `DuplicateRecordingException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit DuplicateRecordingException(const std::string& message) : AudioCollectionException(message) {};`

## `InvalidMetadataException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit InvalidMetadataException(const std::string& message) : AudioCollectionException(message) {};`

## `InvalidRatingException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit InvalidRatingException(const std::string& message) : AudioCollectionException(message) {};`

## `InvalidListeningSessionException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit InvalidListeningSessionException(const std::string& message) : AudioCollectionException(message) {};`

## `StorageException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit StorageException(const std::string& message) : AudioCollectionException(message) {};`

## `ImportException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit ImportException(const std::string& message) : AudioCollectionException(message) {};`

## `ExportException`

*Declared in `include/Exceptions.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `explicit ExportException(const std::string& message) : AudioCollectionException(message) {};`

## `ExportReport`

*Declared in `include/ExportReport.h`.*

### Data members

- `std::filesystem::path destinationFile;`
- `std::size_t exportedEntityCount;`

### Public declarations

- `ExportReport( const std::filesystem::path& destinationFile, std::size_t exportedEntityCount );`
- `const std::filesystem::path& getDestinationFile() const;`
- `std::size_t getExportedEntityCount() const;`
- `bool isSuccessful() const;`

## `ExportService`

*Declared in `include/ExportService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `ExportReport exportToFile( const AudioCollection& collection, const std::filesystem::path& destinationFile ) const;`

## `Genre`

*Declared in `include/Genre.h`.*

### Data members

- `EntityId genreId;`
- `std::string name;`
- `std::string description;`
- `EntityId parentGenreId;`
- `bool active;`

### Public declarations

- `Genre(const EntityId& genreId, const std::string& name, const std::string& description = "", const EntityId& parentGenreId = "", bool active = true);`
- `const EntityId& getGenreId() const;`
- `const std::string& getName() const;`
- `const std::string& getDescription() const;`
- `const EntityId& getParentGenreId() const;`
- `bool isActive() const;`
- `void updateName(const std::string& newName);`
- `void updateDescription(const std::string& newDescription);`
- `void setParentGenre(const EntityId& newParentGenreId);`
- `void removeParentGenre();`
- `void activate();`
- `void deactivate();`
- `bool hasParentGenre() const;`
- `bool isChildOf(const EntityId& id) const;`
- `bool isValid() const;`

## `GenreService`

*Declared in `include/GenreService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addGenre(AudioCollection& collection, const Genre& genre) const;`
- `void removeGenre(AudioCollection& collection, const EntityId& genreId) const;`
- `const Genre* findGenre( const AudioCollection& collection, const EntityId& genreId ) const;`
- `const std::vector<Genre>& getAllGenres( const AudioCollection& collection ) const;`
- `std::size_t getGenreCount(const AudioCollection& collection) const;`
- `void updateName( AudioCollection& collection, const EntityId& genreId, const std::string& name ) const;`
- `void updateDescription( AudioCollection& collection, const EntityId& genreId, const std::string& description ) const;`
- `void setParentGenre( AudioCollection& collection, const EntityId& genreId, const EntityId& parentGenreId ) const;`
- `void removeParentGenre( AudioCollection& collection, const EntityId& genreId ) const;`
- `void activateGenre(AudioCollection& collection, const EntityId& genreId) const;`
- `void deactivateGenre(AudioCollection& collection, const EntityId& genreId) const;`

## `IDGenerator`

*Declared in `include/IDGenerator.h`.*

### Data members

- `std::string prefix;`
- `std::uint64_t nextNumber;`

### Public declarations

- `explicit IDGenerator(const std::string& prefix, std::uint64_t startNumber = 1);`
- `std::string generate();`
- `void setNextNumber(std::uint64_t number);`
- `std::uint64_t getNextNumber() const;`
- `bool hasValidPrefix() const;`

## `ImportReport`

*Declared in `include/ImportReport.h`.*

### Data members

- `std::filesystem::path sourceFile;`
- `std::size_t importedEntityCount;`

### Public declarations

- `ImportReport( const std::filesystem::path& sourceFile, std::size_t importedEntityCount );`
- `const std::filesystem::path& getSourceFile() const;`
- `std::size_t getImportedEntityCount() const;`
- `bool isSuccessful() const;`

## `ImportService`

*Declared in `include/ImportService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `ImportReport importFromFile( AudioCollection& collection, const std::filesystem::path& sourceFile ) const;`

## `LibrarySettings`

*Declared in `include/LibrarySettings.h`.*

### Data members

- `std::string libraryName;`
- `std::string storageFilePath;`
- `bool automaticBackupEnabled;`
- `std::size_t maximumBackupCount;`
- `bool archivedRecordingsVisible;`
- `AudioFormat defaultAudioFormat;`

### Public declarations

- `explicit LibrarySettings( const std::string& libraryName = "My Audio Collection", const std::string& storageFilePath = "audio_collection.acdb");`
- `const std::string& getLibraryName() const;`
- `const std::string& getStorageFilePath() const;`
- `bool isAutomaticBackupEnabled() const;`
- `std::size_t getMaximumBackupCount() const;`
- `bool shouldShowArchivedRecordings() const;`
- `AudioFormat getDefaultAudioFormat() const;`
- `void updateLibraryName(const std::string& newName);`
- `void updateStorageFilePath(const std::string& newPath);`
- `void enableAutomaticBackup();`
- `void disableAutomaticBackup();`
- `void updateMaximumBackupCount(std::size_t newCount);`
- `void showArchivedRecordings();`
- `void hideArchivedRecordings();`
- `void updateDefaultAudioFormat(AudioFormat newFormat);`
- `bool isValid() const;`

## `ListeningHistory`

*Declared in `include/ListeningHistory.h`.*

### Data members

- `std::vector<ListeningSession> sessions;`

### Public declarations

- `void addSession(const ListeningSession& session);`
- `void removeSession(const EntityId& sessionId);`
- `void clear();`
- `const ListeningSession* findSession( const EntityId& sessionId) const;`
- `std::vector<const ListeningSession*> findByRecording( const EntityId& recordingId) const;`
- `const std::vector<ListeningSession>& getSessions() const;`
- `std::size_t getSessionCount() const;`
- `std::int64_t getTotalListeningSeconds() const;`
- `bool containsSession(const EntityId& sessionId) const;`
- `bool hasSessions() const;`
- `bool isValid() const;`

## `ListeningHistoryService`

*Declared in `include/ListeningHistoryService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addSession( AudioCollection& collection, const ListeningSession& session ) const;`
- `void removeSession( AudioCollection& collection, const EntityId& sessionId ) const;`
- `const ListeningSession* findSession( const AudioCollection& collection, const EntityId& sessionId ) const;`
- `std::vector<const ListeningSession*> findByRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `const std::vector<ListeningSession>& getAllSessions( const AudioCollection& collection ) const;`
- `std::size_t getSessionCount(const AudioCollection& collection) const;`
- `std::int64_t getTotalListeningSeconds( const AudioCollection& collection ) const;`
- `std::int64_t getListeningSecondsForRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `void updateListenedAt( AudioCollection& collection, const EntityId& sessionId, const DateTime& listenedAt ) const;`
- `void updateDuration( AudioCollection& collection, const EntityId& sessionId, Duration durationSeconds ) const;`
- `void updateNotes( AudioCollection& collection, const EntityId& sessionId, const std::string& notes ) const;`
- `void clearHistory(AudioCollection& collection) const;`

## `ListeningSession`

*Declared in `include/ListeningSession.h`.*

### Data members

- `EntityId sessionId;`
- `EntityId recordingId;`
- `DateTime listenedAt;`
- `Duration durationSeconds;`
- `std::string notes;`

### Public declarations

- `ListeningSession(const EntityId& sessionId, const EntityId& recordingId, const DateTime& listenedAt, Duration durationSeconds, const std::string& notes = "");`
- `const EntityId& getSessionId() const;`
- `const EntityId& getRecordingId() const;`
- `const DateTime& getListenedAt() const;`
- `Duration getDurationSeconds() const;`
- `const std::string& getNotes() const;`
- `void updateListenedAt(const DateTime& newListenedAt);`
- `void updateDuration(Duration newDuration);`
- `void updateNotes(const std::string& newNotes);`
- `bool matchesRecording(const EntityId& id) const;`
- `bool hasNotes() const;`
- `bool isValid() const;`

## `Playlist`

*Declared in `include/Playlist.h`.*

### Data members

- `EntityId playlistId;`
- `std::string name;`
- `std::string description;`
- `std::vector<PlaylistEntry> entries;`
- `bool active;`

### Public declarations

- `Playlist( const EntityId& playlistId, const std::string& name, const std::string& description = "", bool active = true );`
- `const EntityId& getPlaylistId() const;`
- `const std::string& getName() const;`
- `const std::string& getDescription() const;`
- `const std::vector<PlaylistEntry>& getEntries() const;`
- `bool isActive() const;`
- `void updateName(const std::string& newName);`
- `void updateDescription(const std::string& newDescription);`
- `void addEntry(const PlaylistEntry& entry);`
- `void removeEntry(const EntityId& entryId);`
- `void moveEntry(const EntityId& entryId, int newPosition);`
- `void clearEntries();`
- `const PlaylistEntry* findEntry(const EntityId& entryId) const;`
- `bool hasEntries() const;`
- `std::size_t getEntryCount() const;`
- `bool containsRecordingId(const EntityId& recordingId) const;`
- `void activate();`
- `void deactivate();`
- `bool isValid() const;`

## `PlaylistEntry`

*Declared in `include/PlaylistEntry.h`.*

### Data members

- `EntityId entryId;`
- `EntityId recordingId;`
- `int position;`
- `std::string note;`

### Public declarations

- `PlaylistEntry( const EntityId& entryId, const EntityId& recordingId, int position, const std::string& note = "" );`
- `const EntityId& getEntryId() const;`
- `const EntityId& getRecordingId() const;`
- `int getPosition() const;`
- `const std::string& getNote() const;`
- `void updatePosition(int newPosition);`
- `void updateNote(const std::string& newNote);`
- `bool matchesRecording(const EntityId& id) const;`
- `bool occupiesPosition(int value) const;`
- `bool hasNote() const;`
- `bool isValid() const;`

## `PlaylistService`

*Declared in `include/PlaylistService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addPlaylist(AudioCollection& collection, const Playlist& playlist) const;`
- `void removePlaylist(AudioCollection& collection, const EntityId& playlistId) const;`
- `const Playlist* findPlaylist( const AudioCollection& collection, const EntityId& playlistId ) const;`
- `const std::vector<Playlist>& getAllPlaylists( const AudioCollection& collection ) const;`
- `std::size_t getPlaylistCount(const AudioCollection& collection) const;`
- `void updateName( AudioCollection& collection, const EntityId& playlistId, const std::string& name ) const;`
- `void updateDescription( AudioCollection& collection, const EntityId& playlistId, const std::string& description ) const;`
- `void addEntry( AudioCollection& collection, const EntityId& playlistId, const PlaylistEntry& entry ) const;`
- `void removeEntry( AudioCollection& collection, const EntityId& playlistId, const EntityId& entryId ) const;`
- `void moveEntry( AudioCollection& collection, const EntityId& playlistId, const EntityId& entryId, int newPosition ) const;`
- `const PlaylistEntry* findEntry( const AudioCollection& collection, const EntityId& playlistId, const EntityId& entryId ) const;`
- `void activatePlaylist( AudioCollection& collection, const EntityId& playlistId ) const;`
- `void deactivatePlaylist( AudioCollection& collection, const EntityId& playlistId ) const;`

## `Rating`

*Declared in `include/Rating.h`.*

### Data members

- `EntityId ratingId;`
- `EntityId recordingId;`
- `RatingScore score;`
- `DateTime ratedAt;`
- `std::string comment;`

### Public declarations

- `Rating( const EntityId& ratingId, const EntityId& recordingId, RatingScore score, const DateTime& ratedAt = "", const std::string& comment = "" );`
- `const EntityId& getRatingId() const;`
- `const EntityId& getRecordingId() const;`
- `RatingScore getScore() const;`
- `const DateTime& getRatedAt() const;`
- `const std::string& getComment() const;`
- `void updateScore(RatingScore newScore);`
- `void updateRatedAt(const DateTime& newRatedAt);`
- `void updateComment(const std::string& newComment);`
- `bool matchesRecording(const EntityId& id) const;`
- `bool hasComment() const;`
- `bool isValid() const;`

## `RatingService`

*Declared in `include/RatingService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addRating(AudioCollection& collection, const Rating& rating) const;`
- `void removeRating(AudioCollection& collection, const EntityId& ratingId) const;`
- `Rating* findRating(AudioCollection& collection, const EntityId& ratingId) const;`
- `const std::vector<Rating>& getAllRatings( const AudioCollection& collection ) const;`
- `std::vector<Rating> findByRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `std::size_t getRatingCount(const AudioCollection& collection) const;`
- `double getAverageRatingForRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `void updateScore( AudioCollection& collection, const EntityId& ratingId, RatingScore newScore ) const;`
- `void updateRatedAt( AudioCollection& collection, const EntityId& ratingId, const DateTime& newRatedAt ) const;`
- `void updateComment( AudioCollection& collection, const EntityId& ratingId, const std::string& newComment ) const;`

## `Review`

*Declared in `include/Review.h`.*

### Data members

- `EntityId reviewId;`
- `EntityId recordingId;`
- `std::string title;`
- `std::string content;`
- `DateTime createdAt;`
- `DateTime updatedAt;`
- `bool active;`

### Public declarations

- `Review( const EntityId& reviewId, const EntityId& recordingId, const std::string& title, const std::string& content, const DateTime& createdAt, bool active = true );`
- `const EntityId& getReviewId() const;`
- `const EntityId& getRecordingId() const;`
- `const std::string& getTitle() const;`
- `const std::string& getContent() const;`
- `const DateTime& getCreatedAt() const;`
- `const DateTime& getUpdatedAt() const;`
- `bool isActive() const;`
- `void updateTitle(const std::string& newTitle);`
- `void updateContent(const std::string& newContent);`
- `void updateEditedAt(const DateTime& newUpdatedAt);`
- `void activate();`
- `void deactivate();`
- `bool matchesRecording(const EntityId& id) const;`
- `bool hasContent() const;`
- `bool hasBeenEdited() const;`
- `bool isValid() const;`

## `ReviewService`

*Declared in `include/ReviewService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addReview(AudioCollection& collection, const Review& review) const;`
- `void removeReview(AudioCollection& collection, const EntityId& reviewId) const;`
- `Review* findReview( AudioCollection& collection, const EntityId& reviewId ) const;`
- `const std::vector<Review>& getAllReviews( const AudioCollection& collection ) const;`
- `std::vector<Review> findByRecording( const AudioCollection& collection, const EntityId& recordingId ) const;`
- `std::vector<Review> getActiveReviews( const AudioCollection& collection ) const;`
- `std::size_t getReviewCount(const AudioCollection& collection) const;`
- `void updateTitle( AudioCollection& collection, const EntityId& reviewId, const std::string& newTitle ) const;`
- `void updateContent( AudioCollection& collection, const EntityId& reviewId, const std::string& newContent ) const;`
- `void updateEditedAt( AudioCollection& collection, const EntityId& reviewId, const DateTime& newUpdatedAt ) const;`
- `void activateReview( AudioCollection& collection, const EntityId& reviewId ) const;`
- `void deactivateReview( AudioCollection& collection, const EntityId& reviewId ) const;`

## `SearchCriteria`

*Declared in `include/SearchCriteria.h`.*

### Data members

- `std::string textQuery;`
- `EntityId artistId;`
- `EntityId genreId;`
- `EntityId tagId;`
- `AudioFormat format = AudioFormat::Unknown;`
- `bool favoritesOnly = false;`
- `bool includeArchived = false;`
- `Duration minimumDuration = 0;`
- `Duration maximumDuration = 0;`

### Public declarations

- `const std::string& getTextQuery() const;`
- `const EntityId& getArtistId() const;`
- `const EntityId& getGenreId() const;`
- `const EntityId& getTagId() const;`
- `AudioFormat getFormat() const;`
- `bool isFavoritesOnly() const;`
- `bool includesArchived() const;`
- `Duration getMinimumDuration() const;`
- `Duration getMaximumDuration() const;`
- `void setTextQuery(const std::string& value);`
- `void setArtistId(const EntityId& value);`
- `void setGenreId(const EntityId& value);`
- `void setTagId(const EntityId& value);`
- `void setFormat(AudioFormat value);`
- `void setFavoritesOnly(bool value);`
- `void setIncludeArchived(bool value);`
- `void setDurationRange(Duration minimum, Duration maximum);`
- `bool hasTextQuery() const;`
- `bool hasArtistFilter() const;`
- `bool hasGenreFilter() const;`
- `bool hasTagFilter() const;`
- `bool hasFormatFilter() const;`
- `bool hasDurationFilter() const;`
- `bool isEmpty() const;`
- `bool isValid() const;`
- `void clear();`

## `SearchResult`

*Declared in `include/SearchResult.h`.*

### Data members

- `std::vector<EntityId> recordingIds;`

### Public declarations

- `void addRecordingId(const EntityId& recordingId);`
- `bool removeRecordingId(const EntityId& recordingId);`
- `bool containsRecording(const EntityId& recordingId) const;`
- `const std::vector<EntityId>& getRecordingIds() const;`
- `std::size_t getResultCount() const;`
- `bool isEmpty() const;`
- `bool isValid() const;`
- `void clear();`

## `SearchService`

*Declared in `include/SearchService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `SearchResult search( const AudioCollection& collection, const SearchCriteria& criteria ) const;`

## `FormatStatistics`

*Declared in `include/Statistics.h`.*

### Data members

- `AudioFormat format;`
- `std::size_t fileCount;`
- `std::size_t recordingCount;`
- `FileSize totalFileSize;`

### Public declarations

- `FormatStatistics(AudioFormat format, std::size_t fileCount, std::size_t recordingCount, FileSize totalFileSize);`
- `AudioFormat getFormat() const;`
- `std::size_t getFileCount() const;`
- `std::size_t getRecordingCount() const;`
- `FileSize getTotalFileSize() const;`

## `ArtistStatistics`

*Declared in `include/Statistics.h`.*

### Data members

- `EntityId artistId;`
- `std::string artistName;`
- `std::size_t recordingCount;`
- `std::int64_t totalDuration;`

### Public declarations

- `ArtistStatistics(const EntityId& artistId, const std::string& artistName, std::size_t recordingCount, std::int64_t totalDuration);`
- `const EntityId& getArtistId() const;`
- `const std::string& getArtistName() const;`
- `std::size_t getRecordingCount() const;`
- `std::int64_t getTotalDuration() const;`

## `GenreStatistics`

*Declared in `include/Statistics.h`.*

### Data members

- `EntityId genreId;`
- `std::string genreName;`
- `std::size_t recordingCount;`
- `std::int64_t totalDuration;`

### Public declarations

- `GenreStatistics(const EntityId& genreId, const std::string& genreName, std::size_t recordingCount, std::int64_t totalDuration);`
- `const EntityId& getGenreId() const;`
- `const std::string& getGenreName() const;`
- `std::size_t getRecordingCount() const;`
- `std::int64_t getTotalDuration() const;`

## `CollectionStatistics`

*Declared in `include/Statistics.h`.*

### Data members

- `std::size_t recordingCount;`
- `std::size_t artistCount;`
- `std::size_t albumCount;`
- `std::size_t favoriteCount;`
- `std::size_t archivedCount;`
- `std::int64_t totalRecordingDuration;`
- `std::int64_t totalListeningSeconds;`
- `std::size_t ratingCount;`
- `double averageRating;`
- `std::vector<FormatStatistics> formatStatistics;`
- `std::vector<ArtistStatistics> artistStatistics;`
- `std::vector<GenreStatistics> genreStatistics;`

### Public declarations

- `CollectionStatistics( std::size_t recordingCount, std::size_t artistCount, std::size_t albumCount, std::size_t favoriteCount, std::size_t archivedCount, std::int64_t totalRecordingDuration, std::int64_t totalListeningSeconds, std::size_t ratingCount, double averageRating, const std::vector<FormatStatistics>& formatStatistics, const std::vector<ArtistStatistics>& artistStatistics, const std::vector<GenreStatistics>& genreStatistics );`
- `std::size_t getRecordingCount() const;`
- `std::size_t getArtistCount() const;`
- `std::size_t getAlbumCount() const;`
- `std::size_t getFavoriteCount() const;`
- `std::size_t getArchivedCount() const;`
- `std::int64_t getTotalRecordingDuration() const;`
- `std::int64_t getTotalListeningSeconds() const;`
- `std::size_t getRatingCount() const;`
- `double getAverageRating() const;`
- `const std::vector<FormatStatistics>& getFormatStatistics() const;`
- `const std::vector<ArtistStatistics>& getArtistStatistics() const;`
- `const std::vector<GenreStatistics>& getGenreStatistics() const;`

## `StatisticsService`

*Declared in `include/StatisticsService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `CollectionStatistics generateStatistics( const AudioCollection& collection ) const;`

## `Tag`

*Declared in `include/Tag.h`.*

### Data members

- `EntityId tagId;`
- `std::string name;`
- `std::string description;`
- `std::string category;`
- `bool active;`

### Public declarations

- `Tag(const EntityId& tagId, const std::string& name, const std::string& description = "", const std::string& category = "", bool active = true);`
- `const EntityId& getTagId() const;`
- `const std::string& getName() const;`
- `const std::string& getDescription() const;`
- `const std::string& getCategory() const;`
- `bool isActive() const;`
- `void updateName(const std::string& newName);`
- `void updateDescription(const std::string& newDescription);`
- `void updateCategory(const std::string& newCategory);`
- `void activate();`
- `void deactivate();`
- `bool hasDescription() const;`
- `bool hasCategory() const;`
- `bool belongsToCategory(const std::string& value) const;`
- `bool isValid() const;`

## `TagService`

*Declared in `include/TagService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void addTag(AudioCollection& collection, const Tag& tag) const;`
- `void removeTag(AudioCollection& collection, const EntityId& tagId) const;`
- `const Tag* findTag( const AudioCollection& collection, const EntityId& tagId ) const;`
- `const std::vector<Tag>& getAllTags( const AudioCollection& collection ) const;`
- `std::size_t getTagCount(const AudioCollection& collection) const;`
- `void updateName( AudioCollection& collection, const EntityId& tagId, const std::string& name ) const;`
- `void updateDescription( AudioCollection& collection, const EntityId& tagId, const std::string& description ) const;`
- `void updateCategory( AudioCollection& collection, const EntityId& tagId, const std::string& category ) const;`
- `void activateTag(AudioCollection& collection, const EntityId& tagId) const;`
- `void deactivateTag(AudioCollection& collection, const EntityId& tagId) const;`

## `TextFileParser`

*Declared in `include/TextFileParser.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `AudioCollection parse(const std::string& content) const;`

## `TextFileSerializer`

*Declared in `include/TextFileSerializer.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `std::string serialize(const AudioCollection& collection) const;`

## `TextFileStorage`

*Declared in `include/TextFileStorage.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `void save( const AudioCollection& collection, const std::filesystem::path& filePath ) const;`
- `void load( AudioCollection& collection, const std::filesystem::path& filePath ) const;`

## `AudioFormat`

*Declared in `include/Types.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- No public method declarations detected.

## `ContributionRole`

*Declared in `include/Types.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- No public method declarations detected.

## `ValidationSeverity`

*Declared in `include/Types.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- No public method declarations detected.

## `BackupStatus`

*Declared in `include/Types.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- No public method declarations detected.

## `ValidationIssue`

*Declared in `include/ValidationIssue.h`.*

### Data members

- `ValidationSeverity severity;`
- `std::string entityType;`
- `EntityId entityId;`
- `std::string message;`

### Public declarations

- `ValidationIssue( ValidationSeverity severity, const std::string& entityType, const EntityId& entityId, const std::string& message );`
- `ValidationSeverity getSeverity() const;`
- `const std::string& getEntityType() const;`
- `const EntityId& getEntityId() const;`
- `const std::string& getMessage() const;`
- `bool isError() const;`
- `bool isWarning() const;`
- `bool isValid() const;`

## `ValidationResult`

*Declared in `include/ValidationResult.h`.*

### Data members

- `std::vector<ValidationIssue> issues;`

### Public declarations

- `void addIssue(const ValidationIssue& issue);`
- `void addError( const std::string& entityType, const EntityId& entityId, const std::string& message );`
- `void addWarning( const std::string& entityType, const EntityId& entityId, const std::string& message );`
- `const std::vector<ValidationIssue>& getIssues() const;`
- `std::size_t getErrorCount() const;`
- `std::size_t getWarningCount() const;`
- `std::size_t getIssueCount() const;`
- `bool hasErrors() const;`
- `bool hasWarnings() const;`
- `bool isValid() const;`
- `void clear();`

## `ValidationService`

*Declared in `include/ValidationService.h`.*

### Data members

- No private/protected data members detected.

### Public declarations

- `ValidationResult validate(const AudioCollection& collection) const;`

---

## Generated inventory

- Class declarations processed: **73**
- Private/protected data member declarations detected: **175**
- Public method declarations detected: **676**
- Preliminary non-accessor method candidates: **311**

The non-accessor count is a preliminary source-based estimate, not a
formal count of unique assignment behaviors. Review overloaded methods,
constructors, and related operations before using it as a compliance claim.

This generator parses declarations; it does not replace code review.
