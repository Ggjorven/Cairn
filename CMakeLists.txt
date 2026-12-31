cmake_minimum_required(VERSION 3.24)

# ----------------------------------------------------------------
# Global
# ----------------------------------------------------------------
project(Cairn VERSION 0.1.0 LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ----------------------------------------------------------------
# Variables
# ----------------------------------------------------------------
include(cmake/Platform.cmake)

# ----------------------------------------------------------------
# Options
# ----------------------------------------------------------------
option(CAIRN_BUILD_TESTS "Build the test suites" ON)

option(CAIRN_PROFILING "Enable Tracy profiling" OFF)
option(CAIRN_MEMORY_PROFILING "Enable Tracy memory profiling" OFF)

if(CAIRN_PROFILING)
    if(CAIRN_MEMORY_PROFILING)
        message(STATUS "Cairn: Enabling profiling (+ memory).")
    else()
        message(STATUS "Cairn: Enabling profiling.")
    endif()
endif()

set(CAIRN_API "Vulkan" CACHE STRING "Rendering API: Vulkan or Null")
set_property(CACHE CAIRN_API PROPERTY STRINGS Vulkan Null)

if(NOT CAIRN_API STREQUAL "Vulkan" AND NOT CAIRN_API STREQUAL "Null")
    message(FATAL_ERROR "Cairn: CAIRN_API must be Vulkan or Null (got '${CAIRN_API}').")
endif()

message(STATUS "Cairn: Selected API: ${CAIRN_API}.")

if(CAIRN_PLATFORM_LINUX)
    set(CAIRN_LINUX_BACKEND "WAYLAND" CACHE STRING "Linux window system: WAYLAND or X11")
    set_property(CACHE CAIRN_LINUX_BACKEND PROPERTY STRINGS WAYLAND X11)

    if(NOT CAIRN_LINUX_BACKEND STREQUAL "WAYLAND" AND NOT CAIRN_LINUX_BACKEND STREQUAL "X11")
        message(FATAL_ERROR "Cairn: CAIRN_LINUX_BACKEND must be WAYLAND or X11 (got '${CAIRN_LINUX_BACKEND}').")
    endif()

    message(STATUS "Cairn: Selected linux backend: ${CAIRN_LINUX_BACKEND}.")
endif()

set(CAIRN_SANITIZER "none" CACHE STRING "Engine sanitizer: none | asan | tsan")
set_property(CACHE CAIRN_SANITIZER PROPERTY STRINGS none asan tsan)

if(NOT CAIRN_SANITIZER STREQUAL "none" AND NOT CAIRN_SANITIZER STREQUAL "asan" AND NOT CAIRN_SANITIZER STREQUAL "tsan")
    message(FATAL_ERROR "Cairn: CAIRN_SANITIZER must be none, asan or tsan (got '${CAIRN_SANITIZER}').")
endif()

# ----------------------------------------------------------------
# Interface includes
# ----------------------------------------------------------------
include(cmake/Sanitizers.cmake)     # defines engine_sanitizers
include(cmake/Warnings.cmake)       # defines engine_warnings
include(cmake/Buildtype.cmake)      # defines engine_buildtype

# ----------------------------------------------------------------
# Dependencies
# ----------------------------------------------------------------
include(cmake/Dependencies.cmake)

# ----------------------------------------------------------------
# Subdirs
# ----------------------------------------------------------------
add_subdirectory(cairn)
add_subdirectory(editor)
