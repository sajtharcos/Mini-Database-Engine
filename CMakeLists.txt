cmake_minimum_required(VERSION 3.20)

project(MiniDatabaseEngine
    VERSION 0.1.0
    DESCRIPTION "A small educational database engine written in C++20"
    LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for IDEs and tools (clangd, clang-tidy).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to a Debug build when no build type is given (single-config generators).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(MINIDB_BUILD_TESTS "Build the unit tests" ON)
option(MINIDB_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# ---------------------------------------------------------------------------
# Compiler warnings (shared by every target through an interface library)
# ---------------------------------------------------------------------------
add_library(minidb_warnings INTERFACE)
if(MSVC)
    target_compile_options(minidb_warnings INTERFACE /W4 /permissive-
        $<$<BOOL:${MINIDB_WARNINGS_AS_ERRORS}>:/WX>)
else()
    target_compile_options(minidb_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion
        $<$<BOOL:${MINIDB_WARNINGS_AS_ERRORS}>:-Werror>)
endif()

# ---------------------------------------------------------------------------
# Core library: everything except main()
# ---------------------------------------------------------------------------
add_library(minidb
    src/Record.cpp)
target_include_directories(minidb PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(minidb PRIVATE minidb_warnings)

# ---------------------------------------------------------------------------
# Command-line application
# ---------------------------------------------------------------------------
add_executable(mini_database_engine
    src/main.cpp)
target_link_libraries(mini_database_engine PRIVATE minidb minidb_warnings)

# ---------------------------------------------------------------------------
# Tests (run with: ctest --test-dir build --output-on-failure)
# ---------------------------------------------------------------------------
if(MINIDB_BUILD_TESTS)
    enable_testing()
    add_executable(test_record tests/test_record.cpp)
    target_link_libraries(test_record PRIVATE minidb minidb_warnings)
    add_test(NAME record_tests COMMAND test_record)
endif()
