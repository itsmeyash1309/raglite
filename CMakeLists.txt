cmake_minimum_required(VERSION 3.15)
project(raglite VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

# Main executable
add_executable(raglite
    src/main.cpp
    src/document.cpp
    src/chunk.cpp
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
