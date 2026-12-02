# Audio Collection Manager

A C++17 console application for managing a personal audio collection and its
metadata. The application stores information about recordings, artists,
contributors, albums, genres, tags, playlists, ratings, reviews and listening
history.

The project focuses on collection and metadata management. It does not play,
stream or process audio.

## Features

- Create, update, list, search and remove audio recordings.
- Manage artists, contributors and their contributions.
- Organize recordings into albums, genres, tags and collection groups.
- Create playlists and manage their entries and positions.
- Store audio file paths, formats and technical metadata.
- Store additional recording metadata.
- Mark recordings as favorites or archive them.
- Record listening sessions manually.
- Add ratings and written reviews.
- Search using multiple criteria.
- Detect possible duplicate recordings.
- Validate entity relationships and collection consistency.
- Generate collection and format statistics.
- Save and load the collection using a structured text-file format.
- Import and export collection data.
- Create, list and restore backups.

## Technology

- Language: C++17
- Build system: CMake
- Unit testing: Catch2 v3
- Coverage: gcovr
- Static analysis: clang-tidy
- Continuous integration: GitHub Actions
- Storage: structured local text file

## Project structure

```text
lab2/
├── CMakeLists.txt
├── README.md
├── include/                  # Public class declarations
├── src/                      # Implementations and console application
├── tests/                    # Catch2 unit tests
├── docs/
│   ├── ARCHITECTURE.md
│   ├── CLASS_REFERENCE.md
│   ├── QUESTIONS.md
│   └── generate_class_reference.py
└── audio_collection.acdb     # Created when the application saves data
```

## Build

From the `lab2` directory:

```bash
cmake -S . -B build
cmake --build build --parallel 2
```

## Run

```bash
./build/audio_collection
```

The application loads `audio_collection.acdb` from its current working
directory when the file exists. The application can also save the collection
when requested through the menu.

## Run tests

```bash
ctest --test-dir build --output-on-failure
```

## Measure line coverage

Configure a separate coverage build:

```bash
cmake -S . -B build-coverage \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
  -DCMAKE_EXE_LINKER_FLAGS="--coverage"

cmake --build build-coverage --parallel 2
ctest --test-dir build-coverage --output-on-failure
```

Remove compiler identification coverage files and generate the report:

```bash
find build-coverage/CMakeFiles \
  -path '*/CompilerId*/*' \
  \( -name '*.gcno' -o -name '*.gcda' \) \
  -delete

gcovr --root . \
  --object-directory build-coverage \
  --filter 'src/.*\.cpp$' \
  --exclude 'src/main.cpp' \
  --gcov-ignore-errors=source_not_found \
  --print-summary
```

The previously measured line coverage was 90.9%, excluding the interactive
console entry point `src/main.cpp`.

## Static analysis

With LLVM installed through Homebrew:

```bash
"$(brew --prefix llvm)/bin/clang-tidy" -p build \
  --checks='clang-analyzer-*,bugprone-*,-bugprone-easily-swappable-parameters,performance-*,-performance-enum-size' \
  src/*.cpp
```

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Class reference](docs/CLASS_REFERENCE.md)
- [Defense questions](docs/QUESTIONS.md)

Regenerate the class reference after changing header declarations:

```bash
python3 docs/generate_class_reference.py
```

Generate and open the Lab 2 HTML documentation from the repository root:

```bash
doxygen Doxyfile.lab2
open docs/doxygen/lab2/html/index.html
```

The generated HTML documentation is available locally at
`docs/doxygen/lab2/html/index.html`. Generated HTML files are excluded
from Git; commit `Doxyfile.lab2`, not the generated HTML.
