# System Architecture

## 1. Overview

The application uses a layered design. The console interface handles user
interaction, services coordinate use cases, domain classes represent the
collection and its rules, and storage classes serialize information to files.

```text
+--------------------------------------+
|          Console application         |
|               main.cpp               |
+-------------------+------------------+
                    |
                    v
+--------------------------------------+
|               Services               |
| Collection, Artist, Album, Playlist, |
| Search, Validation, Statistics, etc. |
+-------------------+------------------+
                    |
                    v
+--------------------------------------+
|             Domain model             |
| AudioCollection and entity classes   |
+-------------------+------------------+
                    |
                    v
+--------------------------------------+
|             Storage layer            |
| Serializer, Parser, TextFileStorage  |
| Backup, Import and Export services   |
+--------------------------------------+
                    |
                    v
+--------------------------------------+
|       Local structured text files    |
+--------------------------------------+
```

## 2. Main layers

### Console layer

`src/main.cpp` contains the text-based menu and input/output logic. It calls
service classes to perform operations. Domain rules are implemented outside
the menu.

### Service layer

Services coordinate operations involving the collection and its entities.
Examples include `CollectionService`, `ArtistService`, `AlbumService`,
`PlaylistService`, `SearchService`, `ValidationService` and `StatisticsService`.

Services check existence, validate references, coordinate updates and protect
the collection from invalid operations.

### Domain layer

Domain classes represent recordings, files, metadata, artists, contributors,
albums, genres, tags, playlists, ratings, reviews and listening history.

`AudioCollection` is the aggregate root. It owns the main entity collections,
the listening history and library settings.

### Storage layer

`TextFileSerializer` converts a collection into the structured text format.
`TextFileParser` reconstructs a collection from that format.
`TextFileStorage` coordinates file saving and loading.

Import, export and backup services build on the storage functionality.

## 3. Main relationships

The model uses object ownership for contained objects and `EntityId` references
for links between independently stored entities.

### AudioCollection ownership

`AudioCollection` owns these 15 collections or objects:

1. Audio recordings
2. Audio files
3. Audio metadata records
4. Artists
5. Contributors
6. Contributions
7. Albums
8. Genres
9. Tags
10. Collection groups
11. Playlists
12. Ratings
13. Reviews
14. Listening history
15. Library settings

### Entity relationships

The following relationship types are represented in the model:

1. AudioRecording references an AudioFile.
2. AudioRecording references AudioMetadata.
3. AudioRecording references an Album.
4. AudioRecording references multiple Artists.
5. AudioRecording references multiple Genres.
6. AudioRecording references multiple Tags.
7. Album references multiple Artists.
8. Album owns multiple AlbumTrack objects.
9. AlbumTrack references an AudioRecording.
10. Contribution references an AudioRecording.
11. Contribution references a Contributor.
12. CollectionGroup references multiple AudioRecordings.
13. Genre can reference a parent Genre.
14. Playlist owns multiple PlaylistEntry objects.
15. PlaylistEntry references an AudioRecording.
16. ListeningSession references an AudioRecording.
17. Rating references an AudioRecording.
18. Review references an AudioRecording.

Together with the 15 ownership relationships of AudioCollection, these give
33 identified ownership/reference relationship types. This count describes
model relationship types, not 33 separate database tables or foreign keys.

## 4. Validation and integrity

`ValidationService` checks whether referenced entities exist and whether
relationships are consistent. It checks, among other things:

- Recording references to files, metadata, albums, artists, genres and tags.
- Album track references and artist references.
- Genre parent references and hierarchy cycles.
- Playlist entries and collection-group recording references.
- Contribution, rating, review and listening-session references.

`ValidationResult` contains validation issues. Each issue records its severity,
entity type, entity ID and message.

Services use validation before operations that could leave broken references.

## 5. Search and duplicate detection

`SearchCriteria` represents optional filters. `SearchService` applies the
selected criteria to the collection and returns matching recording IDs in a
`SearchResult`.

`DuplicateDetectionService` compares normalized recording titles and artist
information. It reports possible matches without modifying the collection.

## 6. Persistence and data safety

The application stores collection data in a structured text file. The
serializer escapes special characters so fields can safely contain tabs and
line breaks.

Loading parses into a temporary collection and only replaces the current
collection after successful parsing. Saving uses a temporary file and checks
the serialized data before replacing the destination.

Backup, import and export operations reuse the storage layer.

## 7. Testing

Catch2 tests cover domain classes, services, validation, search, persistence,
statistics, backups, import/export and other application functionality.

The project uses CMake and GitHub Actions for automated builds, tests,
coverage measurement and static analysis.
