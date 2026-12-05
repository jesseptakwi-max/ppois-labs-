# Project Defense Questions and Answers

## 1. General design

### What does the application do?
It manages an audio collection's recordings and related metadata, including
artists, albums, genres, tags, playlists, ratings, reviews and listening
history. It does not play audio.

### Why was C++17 selected?
C++17 provides modern language features and standard-library facilities such
as filesystem support while meeting the project's language requirement.

### What architectural approach is used?
The project separates the console interface, service layer, domain model and
storage layer. This keeps user interaction separate from business rules and
persistence.

### What is the role of AudioCollection?
It is the aggregate root and owns the main entity collections, listening
history and library settings.

## 2. Object-oriented programming

### Where is encapsulation used?
Entity data members are private. Public methods expose controlled access and
validate updates.

### Where is composition used?
AudioCollection owns its entity collections. Album owns AlbumTrack objects,
Playlist owns PlaylistEntry objects, and ListeningHistory owns sessions.

### How are relationships represented?
Some objects are owned directly. Relationships between independently stored
entities are represented by EntityId values and checked by ValidationService.

### Why are services separate from domain classes?
Services coordinate operations across multiple objects and the aggregate.
Domain classes maintain their own state and local invariants.

## 3. Validation and exceptions

### What does ValidationService check?
It checks that referenced entities exist and that relationships such as
recording-to-artist, playlist-entry-to-recording and genre-parent links are
consistent. It also checks genre hierarchy cycles.

### What is ValidationResult?
It stores validation issues and provides error, warning and validity counts.

### Why use custom exceptions?
Custom exceptions distinguish application failures such as missing recordings,
invalid ratings, storage failures, import failures and export failures.

### What is the exception hierarchy?
AudioCollectionException derives from std::runtime_error. The specialized
application exceptions derive from AudioCollectionException.

## 4. Search and duplicate detection

### How does advanced search work?
SearchCriteria stores the requested filters. SearchService evaluates the
criteria and returns matching recording IDs in SearchResult.

### How are text searches performed?
The search service performs case-insensitive matching against supported
recording text fields.

### Does duplicate detection delete recordings?
No. It reports possible duplicates and their reasons. It does not modify data.

## 5. Storage

### How is collection data stored?
The application uses a structured local text file rather than a database.

### What do the serializer and parser do?
TextFileSerializer converts the collection into the file representation.
TextFileParser reconstructs domain objects and relationships from it.

### How does the application protect data during loading?
It parses into a temporary collection and replaces the current collection
only after successful parsing and validation.

### How are special characters stored?
The serializer escapes percent signs, tabs, line feeds and carriage returns.
The parser decodes those escape sequences.

### What is the purpose of backups?
Backups provide saved copies of the collection that can be listed and restored.
The backup service also enforces a configured retention limit.

## 6. Testing and quality

### Which testing framework is used?
Catch2 v3, integrated with CMake and CTest.

### How are tests executed?
Build the project and run `ctest --test-dir build --output-on-failure`.

### What is code coverage?
Coverage measures which parts of the source code are exercised by tests.
The project previously measured 90.9% line coverage, excluding main.cpp.

### What does clang-tidy do?
It performs static analysis and reports potential programming errors and
maintainability issues without executing the application.

## 7. Practical defense preparation

Be prepared to demonstrate these operations in the running application:

1. Add and list a recording.
2. Add an artist and associate it with a recording.
3. Create an album and add a track.
4. Add a genre and a tag to a recording.
5. Create a playlist and move an entry.
6. Add a listening session.
7. Add a rating and a review.
8. Search using multiple criteria.
9. Run duplicate detection.
10. Validate the collection.
11. Save, exit and reload the collection.
12. Export the collection and create a backup.

For each operation, be ready to explain which menu function calls which
service, which domain objects are changed, and how validation is performed.
