# Configure CMake.
cmake_minimum_required(VERSION 3.2)

project(mhound-tracer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create a library for the tracer attachment.
add_library(mhound-tracer SHARED "Attachment/Main.cpp" "Attachment/IO/ConsoleLogging.cpp" "Attachment/Utilities/Utilities.cpp" "Attachment/IO/FileLogging.cpp" "Attachment/ELF/Helper.cpp" "Attachment/TracerFunctions.cpp")
target_include_directories(mhound-tracer PRIVATE "Attachment")

# Create a test runner for the tracer launcher.
file(GLOB_RECURSE TEST_RUNNER_SOURCES "Launcher/*.cpp")
list(FILTER TEST_RUNNER_SOURCES EXCLUDE REGEX "Main\\.cpp$")
foreach(TEST_FILE ${TEST_RUNNER_SOURCES})
    message(${TEST_FILE})
endforeach()
add_executable(UnitTestRunner ${TEST_RUNNER_SOURCES})
target_include_directories(UnitTestRunner PRIVATE "Launcher/Libraries")

# Create an executable for the tracer launcher, excluding test files.
file(GLOB_RECURSE LAUNCHER_SOURCES "Launcher/*.cpp")
file(GLOB_RECURSE FILES_ENDING_IN_TEST_CPP "Launcher/*.test.cpp")
foreach(TEST_FILE ${FILES_ENDING_IN_TEST_CPP})
    list(REMOVE_ITEM LAUNCHER_SOURCES "${TEST_FILE}")
endforeach()
add_executable(mhound ${LAUNCHER_SOURCES})
target_include_directories(mhound PRIVATE "Launcher/Libraries")

# Create a test runner for the integrated tests.
add_subdirectory("IntegrationTest")
target_include_directories(IntegrationTestRunner PRIVATE "Launcher/Libraries")