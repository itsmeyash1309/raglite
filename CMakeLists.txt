cmake_minimum_required(VERSION 3.15)
project(raglite VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

# Main executable
add_executable(raglite
    src/main.cpp
    src/document.cpp
    src/chunk.cpp
    src/db.cpp
)

# Testing setup
find_package(GTest REQUIRED)
include(GoogleTest)
enable_testing()

add_executable(raglite_tests
    tests/test_chunk.cpp
    src/chunk.cpp
)

target_link_libraries(raglite_tests
    PRIVATE
    GTest::gtest_main
)

gtest_discover_tests(raglite_tests)

# for PostgreSQL setup
find_package(PkgConfig REQUIRED)

# On macOS with Homebrew, libpq is keg-only; ensure its pkgconfig directory is searched
if(EXISTS "/opt/homebrew/opt/libpq/lib/pkgconfig")
    set(ENV{PKG_CONFIG_PATH} "/opt/homebrew/opt/libpq/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
elseif(EXISTS "/usr/local/opt/libpq/lib/pkgconfig")
    set(ENV{PKG_CONFIG_PATH} "/usr/local/opt/libpq/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
endif()

pkg_check_modules(PQXX REQUIRED libpqxx)

target_include_directories(raglite PRIVATE ${PQXX_INCLUDE_DIRS})
target_link_directories(raglite PRIVATE ${PQXX_LIBRARY_DIRS})
target_link_libraries(raglite PRIVATE ${PQXX_LIBRARIES})
