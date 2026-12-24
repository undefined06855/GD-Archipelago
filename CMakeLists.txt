cmake_minimum_required(VERSION 3.24)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
if ("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS)
    set(CMAKE_OSX_ARCHITECTURES "arm64")
else()
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
endif()

project(GD-Archipelago VERSION 1.0.0)

file(GLOB_RECURSE SOURCES
    src/*.cpp
)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

set(ARC_FEATURE_NET ON CACHE BOOL "" FORCE)
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

set(WSX_BUILD_MBEDTLS ON CACHE BOOL "" FORCE)
set(WSX_ENABLE_ASYNC ON CACHE BOOL "" FORCE)
CPMAddPackage("gh:dankmeme01/wsx@1.0.2")
target_link_libraries(${PROJECT_NAME} wsx)

target_include_directories(${PROJECT_NAME} PRIVATE include/Archipelago include/ src/)

setup_geode_mod(${PROJECT_NAME})
