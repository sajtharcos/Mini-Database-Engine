# Mini Database Engine

[![CI](https://github.com/sajtharcos/Mini-Database-Engine/actions/workflows/ci.yml/badge.svg)](https://github.com/sajtharcos/Mini-Database-Engine/actions/workflows/ci.yml)

A small, educational database engine written in C++20. At the moment it
provides a single data type, `Record` (one row: id, name, age). The goal is
to build a simple database on top of it step by step (storage, lookup,
persistence to disk, and so on).

## Requirements

- A C++20 compiler (GCC 10+, Clang 12+, MSVC 2019 16.10+)
- [CMake](https://cmake.org/) 3.20 or newer

## Building and running

```bash
# Configure into the build/ directory
cmake -S . -B build

# Build
cmake --build build

# Run (Linux/macOS)
./build/mini_database_engine
# Run (Windows, Visual Studio generator)
build\Debug\mini_database_engine.exe
```

Expected output:

```text
ID: USER001 | name: Alice | age: 25
ID: USER002 | name: Bob | age: 36
```

With CMake presets (CMake 3.21+) the same is shorter:

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

### Build options

| Option                      | Default | Description                         |
|-----------------------------|---------|-------------------------------------|
| `MINIDB_BUILD_TESTS`        | `ON`    | Build the unit tests                |
| `MINIDB_WARNINGS_AS_ERRORS` | `OFF`   | Treat compiler warnings as errors   |

Example: `cmake -S . -B build -DMINIDB_WARNINGS_AS_ERRORS=ON`

## Running the tests

```bash
ctest --test-dir build --output-on-failure
```

## Project layout

```text
Mini-Database-Engine/
├── .github/workflows/ci.yml   # GitHub Actions: build + test on every push and pull request
├── include/minidb/Record.h    # Public header (declaration of the Record class)
├── src/
│   ├── Record.cpp             # Implementation of the Record class
│   └── main.cpp               # Entry point of the executable
├── tests/test_record.cpp      # Unit tests
├── CMakeLists.txt             # Build description
├── CMakePresets.json          # Predefined build configurations
├── .clang-format              # Code formatting rules
├── .editorconfig              # Editor settings (indentation, line endings)
├── .gitattributes             # Line ending normalization (LF)
└── .gitignore                 # Files Git should not track (build dirs, IDE files)
```

## Usage

```cpp
#include "minidb/Record.h"

#include <iostream>

int main() {
    const minidb::Record record("USER001", "Alice", 25);
    std::cout << record << '\n';      // ID: USER001 | name: Alice | age: 25
    std::cout << record.getName();    // Alice
}
```

Invalid data is rejected: an empty id or a negative age throws
`std::invalid_argument`.

## Code style

Formatting is defined in `.clang-format` and checked by CI. To format the
code locally:

```bash
clang-format -i include/minidb/*.h src/*.cpp tests/*.cpp
```

## Roadmap

- [ ] `Table` class that stores many `Record`s (e.g. an `std::unordered_map` keyed by id)
- [ ] Insert, delete, and lookup by id and by name
- [ ] Save to / load from a file (CSV)
- [ ] A simple command-line query language (`INSERT`, `SELECT`, `DELETE`)
