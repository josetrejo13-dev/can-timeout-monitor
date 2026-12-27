cmake_minimum_required(VERSION 3.21)

project(CanTimeoutMonitor
    VERSION 1.0.0
    LANGUAGES C CXX
)

# C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

# Create static library
add_library(monitor STATIC
    src/monitor.c
)

# Header file directory
target_include_directories(monitor
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Create executable
add_executable(can-monitor
    src/main.cpp
)

# Link executable with static library
target_link_libraries(can-monitor
    PRIVATE
        monitor
)

# Unit testing
enable_testing()

add_executable(monitor-tests
    tests/test.cpp
)

target_link_libraries(monitor-tests
    PRIVATE monitor
)

add_test(
    NAME MonitorUnitTests
    COMMAND monitor-tests
)

# Integration testing
add_test(
    NAME MonitorReplayTest
    COMMAND bash
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/replay.sh"
        "$<TARGET_FILE:can-monitor>"
)
