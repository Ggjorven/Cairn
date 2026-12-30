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
# Options
# ----------------------------------------------------------------
option(ENGINE_BUILD_TESTS "Build the test suites" ON)

option(ENGINE_PROFILING "Enable Tracy profiling" ON)
option(ENGINE_MEMORY_PROFILING "Enable Tracy memory profiling" ON)

if(ENGINE_PROFILING)
    if(ENGINE_MEMORY_PROFILING)
        message(STATUS "Cairn: Enabling profiling (+ memory).")
    else()
        message(STATUS "Cairn: Enabling profiling.")
    endif()
endif()

set(ENGINE_PLATFORM "Desktop" CACHE STRING "Output platform: Currently only Desktop")
set_property(CACHE ENGINE_PLATFORM PROPERTY STRINGS Desktop)

if(NOT ENGINE_PLATFORM STREQUAL "Desktop")
    message(FATAL_ERROR "Cairn: ENGINE_PLATFORM must be Desktop (got '${ENGINE_PLATFORM}').")
endif()

message(STATUS "Cairn: Selected build platform: ${ENGINE_PLATFORM}.")

set(ENGINE_API "Vulkan" CACHE STRING "Rendering API: Vulkan or Null")
set_property(CACHE ENGINE_API PROPERTY STRINGS Vulkan Null)

if(NOT ENGINE_API STREQUAL "Vulkan" AND NOT ENGINE_API STREQUAL "Null")
    message(FATAL_ERROR "Cairn: ENGINE_API must be Vulkan or Null (got '${ENGINE_PLATFORM}').")
endif()

message(STATUS "Cairn: Selected API: ${ENGINE_API}.")

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(ENGINE_LINUX_BACKEND "WAYLAND" CACHE STRING "Linux window system: WAYLAND or X11")
    set_property(CACHE ENGINE_LINUX_BACKEND PROPERTY STRINGS WAYLAND X11)

    if(NOT ENGINE_LINUX_BACKEND STREQUAL "WAYLAND" AND NOT ENGINE_LINUX_BACKEND STREQUAL "X11")
        message(FATAL_ERROR "Cairn: ENGINE_LINUX_BACKEND must be WAYLAND or X11 (got '${ENGINE_LINUX_BACKEND}').")
    endif()

    message(STATUS "Cairn: Selected linux backend: ${ENGINE_LINUX_BACKEND}.")
endif()

set(ENGINE_SANITIZER "none" CACHE STRING "Engine sanitizer: none | asan | tsan")
set_property(CACHE ENGINE_SANITIZER PROPERTY STRINGS none asan tsan)

if(NOT ENGINE_SANITIZER STREQUAL "none" AND NOT ENGINE_SANITIZER STREQUAL "asan" AND NOT ENGINE_SANITIZER STREQUAL "tsan")
    message(FATAL_ERROR "Cairn: ENGINE_SANITIZER must be none, asan or tsan (got '${ENGINE_SANITIZER}').")
endif()

# ----------------------------------------------------------------
# Includes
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
