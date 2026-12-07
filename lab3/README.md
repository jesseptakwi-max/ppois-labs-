# Restaurant Management System

## 1. Project Overview

The Restaurant Management System is a C++17 application developed for PPOIS Lab 3.

The project models a restaurant management domain, including restaurant branches, reservations, dining, menus, customer orders, inventory, employees, financial records, and reporting.

The current console application exposes workflows for managing restaurant branches and reservations. Other domain areas are represented by implemented entities, supporting functionality, and automated tests; they are not all available through the interactive menu.

The application uses structured local-file storage and does not require a database server.

## 2. Technologies

- C++17
- CMake
- Catch2 v3
- CTest
- clang-tidy
- Doxygen
- Graphviz
- gcovr
- GCC / LLVM

## 3. Project Structure

```text
lab3/
├── CMakeLists.txt
├── Doxyfile
├── README.md
├── include/
│   ├── application/
│   ├── entities/
│   ├── exceptions/
│   ├── services/
│   ├── storage/
│   └── utilities/
├── src/
│   ├── application/
│   ├── entities/
│   ├── services/
│   ├── storage/
│   ├── utilities/
│   └── main.cpp
├── tests/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── CLASS_REFERENCE.md
│   ├── QUESTIONS.md
│   ├── SPECIFICATION.md
│   └── TEST_PLAN.md
├── build/                 # Generated normal build
└── build-coverage/        # Generated coverage build
```

The `include/` directory contains public headers, while `src/` contains their implementations. Tests are organized separately under `tests/`.

## 4. Requirements

Required:

- C++17-compatible compiler
- CMake 3.16 or newer
- Catch2 v3
- Git

Additional tools for development and quality assurance:

- gcovr for code coverage
- LLVM for macOS coverage and static analysis
- clang-tidy for static analysis
- Doxygen and Graphviz for API documentation

## 5. Installation

All commands in this README are intended to be executed from inside the `lab3/` directory.

### Enter the project directory

From a new terminal:

```bash
cd ~/ppois-labs-/lab3
```

Verify your location:

```bash
pwd
```

### macOS dependencies

Install dependencies using Homebrew:

```bash
brew install cmake catch2 llvm doxygen graphviz
```

Install gcovr:

```bash
python3 -m pip install gcovr
```

Verify installations:

```bash
cmake --version
brew --prefix catch2
"$(brew --prefix llvm)/bin/clang-tidy" --version
"$(brew --prefix llvm)/bin/llvm-cov" --version
gcovr --version
doxygen --version
```

### Linux dependencies

Install CMake, a C++17 compiler, Catch2 v3, Doxygen, Graphviz, gcovr, and clang-tidy using the package manager available on your distribution.

For Ubuntu:

```bash
sudo apt-get update
sudo apt-get install --yes cmake g++ catch2 gcovr clang-tidy doxygen graphviz
```

## 6. Building the Application

### Configure the project

```bash
cmake -S . -B build
```

### Compile the application and tests

```bash
cmake --build build --parallel 2
```

### Build only the application

```bash
cmake --build build --target restaurant_management --parallel 2
```

### Build only the tests

```bash
cmake --build build --target restaurant_tests --parallel 2
```

The generated executables are:

```text
build/restaurant_management
build/restaurant_tests
```

### Clean rebuild

To remove the existing normal build and configure everything again:

```bash
rm -rf build

cmake -S . -B build

cmake --build build --parallel 2
```

## 7. Running the Application

Start the application:

```bash
./build/restaurant_management
```

### Available console operations

| Option | Operation |
|---|---|
| 1 | Add restaurant branch |
| 2 | List restaurant branches |
| 3 | Create reservation |
| 4 | List all reservations |
| 5 | Search reservations by date |
| 6 | Update reservation status |
| 7 | Save data |
| 0 | Save and exit |

The application also attempts to save data when terminal input ends.

### Reservation workflow

Creating a reservation requires an existing restaurant branch.

The application collects:

- Restaurant branch ID
- Guest name
- Contact phone
- Party size
- Reservation date
- Reservation time
- Reservation duration
- Optional special requests and notes

Reservation statuses can be updated through the menu.

## 8. Architecture

The project follows an object-oriented design with separation between application coordination, domain entities, reporting, persistence, and reusable utilities.

### Application Layer

`RestaurantApplication` coordinates the main application workflows.

Responsibilities include:

- Managing the restaurant company
- Registering restaurant branches
- Creating reservations
- Finding reservations
- Searching reservations by date
- Coordinating persistence

### Domain Layer

Domain entities represent the restaurant management concepts.

Implemented entity groups include:

- Company, branch, address, and contact information
- Reservations and reservation parties
- Dining areas and tables
- Menu categories, dishes, ingredients, and recipes
- Customers, loyalty accounts, discounts, and orders
- Kitchen operations and inventory
- Suppliers, purchase orders, and goods receipts
- Employees, roles, shifts, and attendance
- Payments, invoices, refunds, and expenses

### Reporting and Storage

Reporting functionality includes:

- Financial reports
- Branch performance reports
- Reservation reports
- Inventory reports
- Workforce reports

`StorageService` provides structured local-file persistence. `RestaurantApplication` coordinates saving and restoring application records.

### Utilities

Reusable utilities provide:

- Identifier generation
- Date and time validation
- Input validation

### Exceptions

Custom exception classes represent invalid data and application errors, including reservation, branch, menu, customer, employee, payment, and storage failures.

### CLI Layer

`main.cpp` handles:

- User input
- Menu navigation
- Console output
- Displaying application errors

Business operations are delegated to `RestaurantApplication` and the domain model.

## 9. Persistence

Application data is stored locally in:

```text
restaurant_data.rdb
```

The storage file is generated when the application saves its data.

The application supports:

- Saving records
- Loading stored records
- Restoring application state

The runtime data file is local application data and should not be committed to version control.

## 10. Testing

The project uses Catch2 v3 and CTest.

### Run all tests

```bash
ctest --test-dir build --output-on-failure
```

### Run the test executable directly

```bash
./build/restaurant_tests
```

### Run tests with verbose output

```bash
ctest --test-dir build --verbose
```

### Rebuild and test

```bash
cmake --build build --parallel 2

ctest --test-dir build --output-on-failure
```

The test suite is divided into modules covering:

- Application workflows
- Foundation utilities and validation
- Restaurant entities
- Dining entities
- Menu entities
- Customer order entities
- Operational entities
- Staff entities
- Financial entities
- Reporting services
- Storage and persistence

The previously verified test suite passed all 173 tests. Run the commands above to verify the current build.

## 11. Code Coverage

Coverage is generated separately from the normal build using compiler coverage instrumentation and gcovr.

On macOS, Homebrew LLVM is used to process GCC-compatible coverage data through an LLVM gcov wrapper.

The coverage report excludes the interactive `src/main.cpp` file and measures the `restaurant_core` source files.

### Install dependencies

```bash
brew install llvm
python3 -m pip install gcovr
```

### Configure a fresh coverage build

```bash
rm -rf build-coverage

cmake -S . -B build-coverage \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
  -DCMAKE_EXE_LINKER_FLAGS="--coverage"
```

### Build the coverage version

```bash
cmake --build build-coverage --parallel 2
```

### Run all tests

```bash
ctest --test-dir build-coverage --output-on-failure
```

### Generate the macOS LLVM gcov wrapper

```bash
GCOV_WRAPPER="$PWD/build-coverage/llvm-gcov-wrapper"

printf '%s\n' \
  '#!/bin/sh' \
  "exec \"$(brew --prefix llvm)/bin/llvm-cov\" gcov \"\$@\"" \
  > "$GCOV_WRAPPER"

chmod +x "$GCOV_WRAPPER"
```

### Generate the coverage summary and HTML report

```bash
gcovr \
  --root "$PWD" \
  --gcov-object-directory "$PWD/build-coverage" \
  --gcov-executable "$PWD/build-coverage/llvm-gcov-wrapper" \
  --filter '^src/.*\.cpp$' \
  --exclude '^src/main\.cpp$' \
  --fail-under-line 90.01 \
  --print-summary \
  --html-details "$PWD/build-coverage/coverage.html" \
  "$PWD/build-coverage/CMakeFiles/restaurant_core.dir"
```

### Open the HTML report

```bash
open build-coverage/coverage.html
```

### Complete coverage workflow

The following block performs all coverage steps in sequence:

```bash
set -e

echo "========== CLEAN COVERAGE BUILD =========="
rm -rf build-coverage

echo ""
echo "========== CONFIGURE =========="
cmake -S . -B build-coverage \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
  -DCMAKE_EXE_LINKER_FLAGS="--coverage"

echo ""
echo "========== BUILD =========="
cmake --build build-coverage --parallel 2

echo ""
echo "========== RUN ALL TESTS =========="
ctest --test-dir build-coverage --output-on-failure

echo ""
echo "========== CREATE LLVM GCOV WRAPPER =========="
GCOV_WRAPPER="$PWD/build-coverage/llvm-gcov-wrapper"

printf '%s\n' \
  '#!/bin/sh' \
  "exec \"$(brew --prefix llvm)/bin/llvm-cov\" gcov \"\$@\"" \
  > "$GCOV_WRAPPER"

chmod +x "$GCOV_WRAPPER"

echo ""
echo "========== GENERATE COVERAGE REPORT =========="
gcovr \
  --root "$PWD" \
  --gcov-object-directory "$PWD/build-coverage" \
  --gcov-executable "$PWD/build-coverage/llvm-gcov-wrapper" \
  --filter '^src/.*\.cpp$' \
  --exclude '^src/main\.cpp$' \
  --fail-under-line 90.01 \
  --print-summary \
  --html-details "$PWD/build-coverage/coverage.html" \
  "$PWD/build-coverage/CMakeFiles/restaurant_core.dir"

echo ""
echo "========== HTML REPORT =========="
ls -lh build-coverage/coverage.html

open build-coverage/coverage.html

echo ""
echo "========== COVERAGE COMPLETE =========="
```

The coverage threshold is more than 90%.

The coverage directory is generated build output and should not be committed.

## 12. Static Analysis

The project uses clang-tidy to identify potential bugs, performance issues, and suspicious code patterns.

### Install LLVM

```bash
brew install llvm
```

### Generate the compilation database

```bash
cmake -S . -B build \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

Build the project:

```bash
cmake --build build --parallel 2
```

### Run clang-tidy

```bash
find src -name '*.cpp' -print0 | \
xargs -0 "$(brew --prefix llvm)/bin/clang-tidy" \
  -p build \
  --checks='clang-analyzer-*,bugprone-*,-bugprone-easily-swappable-parameters,performance-*,-performance-enum-size'
```

This runs static analysis on the C++ source files using the Clang static analyzer, bug-prone, and performance checks.

Two checks are excluded to avoid unwanted parameter and enum-size diagnostics.

## 13. API Documentation with Doxygen

The project includes a Doxygen configuration file:

```text
Doxyfile
```

### Install dependencies

```bash
brew install doxygen graphviz
```

### Generate documentation

```bash
doxygen Doxyfile
```

### Open generated documentation

```bash
open docs/doxygen/html/index.html
```

Doxygen generates HTML documentation and diagrams using Graphviz.

Generated documentation is placed in:

```text
docs/doxygen/
```

The generated files are local build output and should not be committed.

## 14. Additional Project Documentation

The `docs/` directory contains the following documents:

| Document | Description |
|---|---|
| `SPECIFICATION.md` | Functional and non-functional requirements |
| `ARCHITECTURE.md` | System architecture and design |
| `CLASS_REFERENCE.md` | Domain classes and relationships |
| `TEST_PLAN.md` | Testing strategy and test coverage |
| `QUESTIONS.md` | Project-related questions and explanations |

## 15. Current Scope and Limitations

The current console interface exposes branch and reservation management workflows.

Other domain areas have implemented entities, supporting functionality, and automated tests, but are not all exposed through the interactive console menu.

The application uses local structured-file persistence rather than a database server.

## 16. Future Improvements

Possible extensions include:

- Expanding the console interface to cover additional domain areas
- Adding more advanced search and filtering
- Introducing database-backed persistence
- Adding a graphical user interface
- Extending integration and end-to-end testing

## 17. Version Control and GitHub Actions

Development takes place on the feature branch:

```bash
git switch feature/lab3-restaurant-management
```

### Check the current branch and working tree

```bash
git status

git branch --show-current
```

### Review changes

```bash
git diff --check

git diff
```

### Stage the README change

Run from inside `lab3/`:

```bash
git add README.md
```

For changes to other Lab 3 files, use their paths relative to `lab3/`, for example:

```bash
git add docs Doxyfile
```

For changes to the repository-level `.gitignore`:

```bash
git add ../.gitignore
```

### Commit completed work

```bash
git commit -m "docs(lab3): standardize project commands"
```

### Push the feature branch

```bash
git push origin feature/lab3-restaurant-management
```

Changes should be submitted through a pull request rather than pushed directly to `main`.

### GitHub Actions

The project includes two GitHub Actions workflows:

- `lab3.yml` builds the project, runs tests, verifies code coverage, and performs static analysis.
- `lab3-release.yml` builds and tests Linux and macOS applications and publishes release packages when a matching release tag is pushed.

The CI workflow uses Linux GCC coverage instrumentation and enforces the same coverage threshold of more than 90%.

### Create a release

Release tags follow this naming convention:

```text
lab3-v1.0.0
```

To create a new release tag after merging approved changes:

```bash
git tag -a lab3-v1.0.1 -m "PPOIS Lab 3 Restaurant Management v1.0.1"

git push origin lab3-v1.0.1
```

Replace the version with the next appropriate release version.

The release workflow builds Linux and macOS packages and publishes them to GitHub Releases.

## 18. Cleaning Generated Files

### Remove the normal build

```bash
rm -rf build
```

### Remove the coverage build

```bash
rm -rf build-coverage
```

### Remove generated Doxygen documentation

```bash
rm -rf docs/doxygen
```

### Remove all generated build and documentation directories

```bash
rm -rf build build-coverage docs/doxygen
```

Runtime application data in `restaurant_data.rdb` is separate from build output. Do not remove it unless you intentionally want to reset the local application data.

## 19. Troubleshooting

### CMake cannot find Catch2

On macOS:

```bash
brew install catch2
```

Then configure and rebuild:

```bash
cmake -S . -B build

cmake --build build --parallel 2
```

### The test executable cannot be found

Make sure the test target has been built:

```bash
cmake --build build --target restaurant_tests --parallel 2
```

### The coverage report cannot find gcov

Verify LLVM is installed:

```bash
brew install llvm
```

Verify the LLVM coverage tool:

```bash
"$(brew --prefix llvm)/bin/llvm-cov" --version
```

Recreate the coverage build using Section 11.

### The Doxygen HTML report cannot be found

Regenerate the documentation:

```bash
doxygen Doxyfile
```

Then open:

```bash
open docs/doxygen/html/index.html
```

### Commands cannot find build directories

Check the current directory:

```bash
pwd
```

It should end with:

```text
/ppois-labs-/lab3
```

If necessary, enter the correct directory:

```bash
cd ~/ppois-labs-/lab3
```

## 20. License

This project was developed for educational purposes as part of the PPOIS coursework.
