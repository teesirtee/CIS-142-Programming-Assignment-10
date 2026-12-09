# CIS142 Introduction to C++ Fall 2026
# Program #10: The Noah's Ark Inventory Application (10B Update)
# Optional CMake build: cmake -S . -B build && cmake --build build --config Release

cmake_minimum_required(VERSION 3.10)
project(NoahsArk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(noahs_ark
    src/main.cpp
    src/Game.cpp src/Game.h
    src/Ark.cpp src/Ark.h
    src/Animal.cpp src/Animal.h
)

if(MSVC)
    target_compile_options(noahs_ark PRIVATE /W4)
else()
    target_compile_options(noahs_ark PRIVATE -Wall -Wextra -Wpedantic)
endif()
