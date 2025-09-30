cmake_minimum_required(VERSION 3.16)
project(colorspace LANGUAGES C CXX)

# C++17 minimum
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Extensions
include(cmake/setup_benchmark.cmake)

# Options
option(ENABLE_TESTING "Enable testing targets" ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
message(STATUS "Testing: ${ENABLE_TESTING}")

# Targets
add_subdirectory(src)
add_subdirectory(lib)
