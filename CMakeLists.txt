cmake_minimum_required(VERSION 3.15)
project(Task1)

set(CMAKE_CXX_STANDARD 20)

# --- Google Test Configuration using FetchContent ---
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: ensures gtest is built with the same CRT as your project
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


# Define the main application executable
add_executable(Task1 main.cpp)


# --- Testing Configuration ---
enable_testing()

# Add the test executable
add_executable(runTests StringList_test.cpp)

# Add the googletest include directory to your test target
# This helps the IDE find the <gtest/gtest.h> header
target_include_directories(runTests PRIVATE ${googletest_SOURCE_DIR}/googletest/include)

# Link the test executable against the GTest libraries
target_link_libraries(
        runTests
        PRIVATE gtest_main
)

# Discover the tests in your test executable
include(GoogleTest)
gtest_discover_tests(runTests)
