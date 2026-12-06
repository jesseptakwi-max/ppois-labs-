# Restaurant Management System

## 1. Project Overview

The Restaurant Management System is a C++17 application developed for
PPOIS Lab 3.

The project models a restaurant management domain, including restaurant
branches, reservations, dining, menus, customer orders, inventory,
employees, financial records, and reporting.

The current console application exposes workflows for managing
restaurant branches and reservations. Other domain areas are represented
by implemented entities, supporting functionality, and automated tests;
they are not all available through the interactive menu.

The application uses structured local-file storage and does not require
a database server.

## 2. Technologies

-   C++17
-   CMake
-   Catch2 v3
-   CTest
-   clang-tidy
-   Doxygen
-   Graphviz
-   gcovr
-   Homebrew LLVM (macOS)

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
└── build/                 # Generated build files
```

The `include/` directory contains public headers, while `src/` contains their implementations. Tests are organized separately under `tests/`.
```

## 4. Requirements

-   C++17-compatible compiler
-   CMake 3.16 or newer
-   Catch2 v3
-   Git

Additional tools are required for optional static analysis, coverage,
and API documentation.

## 5. Installation

### macOS

Install the required dependencies using Homebrew:

``` bash
brew install cmake catch2 llvm doxygen graphviz
```

Install gcovr:

``` bash
python3 -m pip install gcovr
```

### Linux

Install CMake, a C++17 compiler, Catch2 v3, Doxygen, Graphviz, and gcovr
using the package manager available on your distribution.

## 6. Building the Application

Run these commands from the repository root.

### Configure the project

``` bash
cmake -S lab3 -B lab3/build
```

### Compile

``` bash
cmake --build lab3/build --parallel 2
```

The application executable is generated at:

``` text
lab3/build/restaurant_management
```

The test executable is generated at:

``` text
lab3/build/restaurant_tests
```

### Clean rebuild

To remove the existing build directory and configure from scratch:

``` bash
rm -rf lab3/build
cmake -S lab3 -B lab3/build
cmake --build lab3/build --parallel 2
```

## 7. Running the Application

From the repository root:

``` bash
./lab3/build/restaurant_management
```

Alternatively:

``` bash
cd lab3
./build/restaurant_management
```

### Available console operations

  Option   Operation
  -------- -----------------------------
  1        Add restaurant branch
  2        List restaurant branches
  3        Create reservation
  4        List all reservations
  5        Search reservations by date
  6        Update reservation status
  7        Save data
  0        Save and exit

The application also attempts to save data when terminal input ends.

### Reservation workflow

Creating a reservation requires an existing restaurant branch.

The application collects: - Restaurant branch ID - Guest name - Contact
phone - Party size - Reservation date - Reservation time - Reservation
duration - Optional special requests and notes

Reservation statuses can be updated through the menu.

## 8. Architecture

The project follows an object-oriented design with separation between
application coordination, domain entities, reporting, persistence, and
reusable utilities.

### Application Layer

`RestaurantApplication` coordinates the main application workflows.

Responsibilities include: - Managing the restaurant company. -
Registering restaurant branches. - Creating reservations. - Finding
reservations. - Searching reservations by date. - Coordinating
persistence.

### Domain Layer

Domain entities represent the restaurant management concepts.

Implemented entity groups include: - Company, branch, address, and
contact information. - Reservations and reservation parties. - Dining
areas and tables. - Menu categories, dishes, ingredients, and recipes. -
Customers, loyalty accounts, discounts, and orders. - Kitchen operations
and inventory. - Suppliers, purchase orders, and goods receipts. -
Employees, roles, shifts, and attendance. - Payments, invoices, refunds,
and expenses.

### Reporting and Storage

Reporting functionality includes: - Financial reports. - Branch
performance reports. - Reservation reports. - Inventory reports. -
Workforce reports.

`StorageService` provides structured local-file persistence.
`RestaurantApplication` coordinates saving and restoring application
records.

### Utilities

Reusable utilities provide: - Identifier generation. - Date and time
validation. - Input validation.

### Exceptions

Custom exception classes represent invalid data and application errors,
including reservation, branch, menu, customer, employee, payment, and
storage failures.

### CLI Layer

`main.cpp` handles: - User input. - Menu navigation. - Console output. -
Displaying application errors.

Business operations are delegated to `RestaurantApplication` and the
domain model.

## 9. Persistence

Application data is stored locally in:

``` text
lab3/restaurant_data.rdb
```

The storage file is generated when the application saves its data.

The application supports: - Saving records. - Loading stored records. -
Restoring application state.

The runtime data file is local application data and should not be
committed to version control.

## 10. Testing

The project uses Catch2 v3 and CTest.

### Run all tests

``` bash
ctest --test-dir lab3/build --output-on-failure
```

### Run the test executable directly

``` bash
./lab3/build/restaurant_tests
```

### Rebuild and test

``` bash
cmake --build lab3/build --parallel 2
ctest --test-dir lab3/build --output-on-failure
```

The test suite is divided into modules covering: - Application
workflows. - Foundation utilities and validation. - Restaurant
entities. - Dining entities. - Menu entities. - Customer order
entities. - Operational entities. - Staff entities. - Financial
entities. - Reporting services. - Storage and persistence.

The latest verified test run passed all 173 tests. Run the commands
above to verify the current build.

## 11. Code Coverage

Coverage is generated separately from the normal build using compiler
coverage instrumentation, `gcovr`, and Homebrew LLVM.

### Install dependencies

Install these tools once:

```bash
brew install llvm
python3 -m pip install gcovr
```

### Build, test, and generate the coverage report

Run this complete command block from any directory. It recreates the
coverage build, runs the full test suite, calculates coverage, and opens
the detailed HTML report.

```bash
cd ~/ppois-labs-
set -e

echo "========== CLEAN COVERAGE BUILD =========="
rm -rf lab3/build-coverage

echo ""
echo "========== CONFIGURE =========="
cmake -S lab3 -B lab3/build-coverage \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
  -DCMAKE_EXE_LINKER_FLAGS="--coverage"

echo ""
echo "========== BUILD =========="
cmake --build lab3/build-coverage --parallel 2

echo ""
echo "========== RUN ALL TESTS =========="
ctest --test-dir lab3/build-coverage --output-on-failure

echo ""
echo "========== CREATE LLVM GCOV WRAPPER =========="
GCOV_WRAPPER="$PWD/lab3/build-coverage/llvm-gcov-wrapper"

printf '%s\n' \
  '#!/bin/sh' \
  "exec \"$(brew --prefix llvm)/bin/llvm-cov\" gcov \"\$@\"" \
  > "$GCOV_WRAPPER"

chmod +x "$GCOV_WRAPPER"

echo ""
echo "========== GENERATE COVERAGE REPORT =========="
gcovr \
  --root "$PWD" \
  --gcov-object-directory "$PWD/lab3/build-coverage" \
  --gcov-executable "$PWD/lab3/build-coverage/llvm-gcov-wrapper" \
  --filter '^lab3/src/.*\.cpp$' \
  --exclude '^lab3/src/main\.cpp$' \
  --print-summary \
  --html-details "$PWD/lab3/build-coverage/coverage.html" \
  "$PWD/lab3/build-coverage/CMakeFiles/restaurant_core.dir"

echo ""
echo "========== HTML REPORT =========="
ls -lh lab3/build-coverage/coverage.html
open lab3/build-coverage/coverage.html

echo ""
echo "========== COVERAGE COMPLETE =========="
```

The report measures the covered source files in `restaurant_core`.
The interactive `main.cpp` is excluded from the coverage calculation.

### Coverage notes

- Coverage uses a separate build directory so normal builds remain
  unaffected.
- The command recreates the coverage build directory before each
  measurement to avoid stale or incompatible `.gcda` files.
- Coverage percentages depend on the tests executed and may change as
  the implementation evolves.
- The generated coverage directory is build output and should not be
  committed to version control.

## 12. Static Analysis

The project uses **clang-tidy** to identify potential bugs, performance issues, and suspicious code patterns.

Install LLVM if it is not already installed:

```bash
brew install llvm
```

Configure the build directory with a compilation database and build the project:

```bash
cmake -S lab3 -B lab3/build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build lab3/build --parallel 2
```

Run clang-tidy from the repository root:

```bash
cd lab3

"$(brew --prefix llvm)/bin/clang-tidy" \
  -p build \
  --checks="clang-analyzer-*,bugprone-*,-bugprone-easily-swappable-parameters,performance-*,-performance-enum-size" \
  --header-filter=".*" \
  src/*.cpp \
  src/*/*.cpp
```

The analysis covers the application source files and enables Clang static-analyzer, bug-prone, and performance checks. Two checks are excluded to avoid unwanted parameter and enum-size diagnostics.

The project source files were processed successfully with no actionable warnings reported in project code. Diagnostics from non-user code, such as dependencies and system headers, were suppressed.

## 13. API Documentation with Doxygen

The project includes a Doxygen configuration file:

``` text
lab3/Doxyfile
```

### Install dependencies

``` bash
brew install doxygen graphviz
```

### Generate documentation

``` bash
cd ~/ppois-labs-/lab3
doxygen Doxyfile
```

### Open the generated documentation

``` bash
open docs/doxygen/html/index.html
```

Doxygen generates HTML documentation and diagrams using Graphviz.

Generated documentation is placed in:

``` text
lab3/docs/doxygen/
```

The generated files are local build output and should not be committed.

## 14. Additional Project Documentation

The `lab3/docs/` directory contains the following documents:

  Document               Description
  ---------------------- --------------------------------------------
  `SPECIFICATION.md`     Functional and non-functional requirements
  `ARCHITECTURE.md`      System architecture and design
  `CLASS_REFERENCE.md`   Domain classes and relationships
  `TEST_PLAN.md`         Testing strategy and test coverage
  `QUESTIONS.md`         Project-related questions and explanations

## 15. Current Scope and Limitations

The current console interface exposes branch and reservation management
workflows.

Other domain areas have implemented entities, supporting functionality,
and automated tests, but are not all exposed through the interactive
console menu.

The application uses local structured-file persistence rather than a
database server.

## 16. Future Improvements

Possible extensions include: - Expanding the console interface to cover
additional domain areas. - Adding more advanced search and filtering. -
Introducing database-backed persistence. - Adding a graphical user
interface. - Extending integration and end-to-end testing.

## 17. Version Control

Development takes place on the feature branch:

``` bash
git switch feature/lab3-restaurant-management
```

Check the current branch and working tree:

``` bash
git status
git branch --show-current
```

Review changes before committing:

``` bash
git diff --check
git diff
```

Commit completed work with descriptive messages:

``` bash
git add lab3/README.md lab3/docs lab3/Doxyfile .gitignore
git commit -m "docs(lab3): complete project documentation"
```

Changes should be submitted through a pull request rather than pushed
directly to `main`.

## 18. License

This project was developed for educational purposes as part of the PPOIS
coursework.
