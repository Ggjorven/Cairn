cmake_minimum_required(VERSION 3.24)

# ----------------------------------------------------------------
# Global
# ----------------------------------------------------------------
project(Cairn VERSION 0.1.0 LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ----------------------------------------------------------------
# Options
# ----------------------------------------------------------------
set(ENGINE_SANITIZER "none" CACHE STRING "none | asan | tsan")
set_property(CACHE ENGINE_SANITIZER PROPERTY STRINGS none asan tsan)

option(ENGINE_BUILD_TESTS "Build the test suites" ON)

# ----------------------------------------------------------------
# Includes
# ----------------------------------------------------------------
include(cmake/Sanitizers.cmake)     # defines engine_sanitizers
include(cmake/Warnings.cmake)       # defines engine_warnings

# ----------------------------------------------------------------
# Dependencies
# ----------------------------------------------------------------
find_package(Threads REQUIRED)      # For std::thread on older platforms
find_package(Vulkan REQUIRED COMPONENTS shaderc_combined)

if(ENGINE_BUILD_TESTS)
    include(CTest)
    include(FetchContent)

    FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.16.1
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(Catch2)

    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)   # provides catch_discover_tests
    include(Catch)
endif()

# ----------------------------------------------------------------
# Subdirs
# ----------------------------------------------------------------
add_subdirectory(cairn)
add_subdirectory(editor)
