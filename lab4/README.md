# PPOIS Lab 4 - Generic Programming: Sorting and Containers

## 1. Project Overview

| Property | Value |
|---|---|
| Language | C++17 |
| Sorting variant | 10 |
| Graph variant | 10 |
| Sorting algorithms | Merge Sort and Bozo Sort |
| Container | Generic directed graph |
| Graph representation | Orthogonal adjacency list |
| Build system | CMake |
| Testing | Catch2 3 and CTest |

This project implements two generic sorting algorithms and a generic directed
graph container. An interactive console application demonstrates their
functionality.

The sorting algorithms and graph container are implemented independently
from the console interface.

## 2. Features

### 2.1. Merge Sort

- Generic iterator-based implementation.
- Supports built-in and user-defined types.
- Supports C-style arrays and `std::vector`.
- Supports custom comparison functions.
- Stable sorting: preserves the relative order of equivalent elements.
- Time complexity: O(n log n).
- Auxiliary space complexity: O(n).

### 2.2. Bozo Sort

- Generic iterator-based implementation.
- Supports built-in and user-defined types.
- Supports arrays and `std::vector`.
- Supports custom comparison functions.
- Randomly swaps elements until the range is sorted.
- Supports an attempt limit to prevent unbounded execution.
- Supports injected random generators for deterministic testing.
- Has extremely poor practical performance. The console demonstration
  therefore limits the input to four elements.

### 2.3. Generic Directed Graph

The class template `ppois::graph::OrthogonalGraph<T>` implements a directed
graph using an orthogonal adjacency-list representation.

- Vertices maintain incoming and outgoing edge lists.
- Edges participate in both their source's outgoing list and their
  destination's incoming list.
- Stable ownership storage is used for vertices and edges.
- Duplicate vertices and directed edges are rejected.
- Self-loops are permitted.
- Removing a vertex also removes its incident edges.
- Supports incoming, outgoing, and total vertex degrees.
- Supports edge degree.
- Supports deep copying and graph comparisons.
- Provides bidirectional, reverse, and const iterator variants.

### 2.4. Interactive Console Application

The application executable is `lab4_sorting`.

**Sorting menu**
- Sort user-provided integers with Merge Sort.
- Sort a small integer collection with Bozo Sort.
- Sort user-defined `Student` objects using a custom grade comparator.

**Directed graph menu**
- Add and remove vertices.
- Add and remove directed edges.
- Display the graph.
- Display vertices using forward and reverse iteration.
- Display edges using reverse iteration.
- Display vertex and edge counts.
- Check whether the graph is empty.
- Check vertex and directed-edge existence.
- Display incoming, outgoing, and total vertex degrees.
- Calculate edge degree.
- Clear the graph.

The graph remains available while navigating between graph menu operations.

## 3. Project Structure

```text
lab4/
├── include/
│   ├── graph/
│   │   └── orthogonal_graph.hpp
│   └── sorting/
│       ├── bozo_sort.hpp
│       └── merge_sort.hpp
├── src/
│   └── main.cpp
├── tests/
│   ├── graph/
│   │   └── orthogonal_graph_tests.cpp
│   └── sorting/
│       ├── bozo_sort_tests.cpp
│       └── merge_sort_tests.cpp
├── docs/                  # Generated documentation
├── CMakeLists.txt
├── Doxyfile
└── README.md
```

## 4. Prerequisites

Required tools:

- C++17-compatible compiler.
- CMake 3.20 or newer.
- Catch2 3.
- gcovr for coverage reports.
- clang-tidy for static analysis.
- Doxygen and Graphviz for API documentation.

### 4.1. macOS (Homebrew)

Install the dependencies:

```bash
brew install cmake catch2 llvm gcovr doxygen graphviz
```

Verify the tools:

```bash
cmake --version
"$(brew --prefix llvm)/bin/clang++" --version
"$(brew --prefix llvm)/bin/clang-tidy" --version
"$(brew --prefix llvm)/bin/llvm-cov" --version
gcovr --version
doxygen --version
dot -V
```

### 4.2. Ubuntu / Debian

Install the dependencies:

```bash
sudo apt update
sudo apt install --yes \
    build-essential \
    cmake \
    catch2 \
    gcovr \
    clang-tidy \
    doxygen \
    graphviz
```

Verify the tools:

```bash
cmake --version
g++ --version
clang-tidy --version
gcovr --version
doxygen --version
dot -V
```

## 5. Build the Application

From the repository root:

```bash
cd ~/ppois-labs-/lab4

cmake -S . -B build
cmake --build build --parallel 2
```

The executable is generated at:

```text
lab4/build/lab4_sorting
```

### Run the Console Application

From the `lab4` directory:

```bash
./build/lab4_sorting
```

Use the displayed menus to select a sorting demonstration or a graph
operation.

### Rebuild After Changes

```bash
cmake --build build --parallel 2
```

## 6. Run Unit Tests

Build the test target:

```bash
cd ~/ppois-labs-/lab4

cmake --build build --target lab4_tests --parallel 2
```

Run all tests:

```bash
ctest --test-dir build --output-on-failure
```

List discovered tests:

```bash
ctest --test-dir build -N
```

Run tests matching a name:

```bash
ctest --test-dir build -R 'sorting' --output-on-failure
```

The Catch2 test suite covers sorting algorithms, graph operations, iterator
behavior, copy behavior, comparisons, and invalid operations.

## 7. Test Coverage

Coverage is measured for the generic domain implementation in `include/`.
The interactive console source `src/main.cpp` is excluded from the measured
domain coverage.

Coverage uses a separate build directory.

### 7.1. macOS (Homebrew LLVM)

Run from the `lab4` directory:

```bash
cd ~/ppois-labs-/lab4

rm -rf build-coverage

cmake -S . -B build-coverage \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DLAB4_ENABLE_COVERAGE=ON

cmake --build build-coverage --parallel 2

ctest --test-dir build-coverage --output-on-failure
```

Generate a coverage summary and detailed HTML report:

```bash
mkdir -p coverage

gcovr \
    --root . \
    --filter 'include/' \
    --exclude 'src/main.cpp' \
    --gcov-executable "$(brew --prefix llvm)/bin/llvm-cov gcov" \
    --html-details coverage/index.html \
    --print-summary \
    --fail-under-line 90.01
```

Open the report:

```bash
open coverage/index.html
```

### 7.2. Ubuntu / Debian (GCC)

```bash
cd ~/ppois-labs-/lab4

rm -rf build-coverage

cmake -S . -B build-coverage \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_COMPILER=g++ \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DLAB4_ENABLE_COVERAGE=ON

cmake --build build-coverage --parallel 2

ctest --test-dir build-coverage --output-on-failure

mkdir -p coverage

gcovr \
    --root . \
    --filter 'include/' \
    --exclude 'src/main.cpp' \
    --html-details coverage/index.html \
    --print-summary \
    --fail-under-line 90.01
```

Open `coverage/index.html` in a browser.

### 7.3. Coverage Requirements

- Coverage instrumentation is enabled with `LAB4_ENABLE_COVERAGE=ON`.
- `include/` is the measured domain source.
- `src/main.cpp` is excluded because it is the console presentation layer.
- The required line coverage is strictly greater than 90%.
- `--fail-under-line 90.01` makes the command fail if the threshold is
  not achieved.
- If coverage data becomes stale after changing compilers or build settings,
  remove `build-coverage` and configure it again.

The HTML report contains file-level and line-by-line coverage information.

## 8. Static Analysis with clang-tidy

Configure the normal build with the compilation database enabled:

```bash
cd ~/ppois-labs-/lab4

cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build --parallel 2
```

### 8.1. macOS (Homebrew LLVM)

```bash
find src tests -name '*.cpp' -print0 | \
    xargs -0 "$(brew --prefix llvm)/bin/clang-tidy" \
        -p build \
        --checks='clang-analyzer-*,bugprone-*,-bugprone-easily-swappable-parameters,performance-*,-performance-enum-size'
```

### 8.2. Ubuntu / Debian

```bash
find src tests -name '*.cpp' -print0 | \
    xargs -0 clang-tidy \
        -p build \
        --checks='clang-analyzer-*,bugprone-*,-bugprone-easily-swappable-parameters,performance-*,-performance-enum-size'
```

The checks focus on static analyzer findings, potential bugs, and performance
issues. The compilation database in `build/compile_commands.json` provides
the compiler options and include paths.

## 9. API Documentation with Doxygen

The project contains a `Doxyfile` configuration.

Doxygen processes the headers, source files, tests, and README. Graphviz
generates class, include, and collaboration diagrams.

Generate the documentation:

```bash
cd ~/ppois-labs-/lab4
doxygen Doxyfile
```

The HTML documentation is generated at:

```text
lab4/docs/doxygen/html/index.html
```

Open it on macOS:

```bash
open docs/doxygen/html/index.html
```

Open it on Linux:

```bash
xdg-open docs/doxygen/html/index.html
```

Doxygen also generates XML output under `docs/doxygen/xml/`.

Generated documentation is ignored by Git and does not need to be committed.

## 10. Clean Generated Files

Remove build directories, coverage reports, and generated documentation:

```bash
cd ~/ppois-labs-/lab4

rm -rf build build-coverage coverage docs/doxygen
```

Perform a clean build and test run:

```bash
cmake -S . -B build
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

## 11. Quality Requirements

- Use C++17 and CMake.
- Keep the console interface separate from generic domain logic.
- Use meaningful names and consistent formatting.
- Keep functions focused and reasonably short.
- Keep source lines below 150 characters.
- Avoid dead code and unfinished TODOs.
- Maintain more than 90% line coverage for measured domain source.
- Run tests, coverage, and static analysis before submitting changes.

## 12. Git Workflow

Development branch:

```text
feature/lab4-generic-programming
```

Commit changes incrementally using descriptive commit messages.

Do not push directly to `main`. Integration should happen through an
instructor-approved Pull Request.
