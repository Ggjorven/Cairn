# ----------------------------------------------------------------
# Variables
# ----------------------------------------------------------------
# Set all to OFF first
set(cairn_platforms WINDOWS LINUX MACOS ANDROID IOS DESKTOP MOBILE APPLE POSIX)
foreach(platform IN LISTS cairn_platforms)
    set(CAIRN_PLATFORM_${platform} OFF)
endforeach()

if(ANDROID)
    set(CAIRN_PLATFORM_ANDROID ON)
    set(CAIRN_PLATFORM_MOBILE ON)
    set(CAIRN_PLATFORM_POSIX ON)
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(CAIRN_PLATFORM_IOS ON)
    set(CAIRN_PLATFORM_MOBILE ON)
    set(CAIRN_PLATFORM_APPLE ON)
    set(CAIRN_PLATFORM_POSIX ON)
elseif(WIN32)
    set(CAIRN_PLATFORM_WINDOWS ON)
    set(CAIRN_PLATFORM_DESKTOP ON)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(CAIRN_PLATFORM_MACOS ON)
    set(CAIRN_PLATFORM_DESKTOP ON)
    set(CAIRN_PLATFORM_APPLE ON)
    set(CAIRN_PLATFORM_POSIX ON)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(CAIRN_PLATFORM_LINUX ON)
    set(CAIRN_PLATFORM_DESKTOP ON)
    set(CAIRN_PLATFORM_POSIX ON)
else()
    message(FATAL_ERROR "Cairn: Unsupported target system '${CMAKE_SYSTEM_NAME}'.")
endif()

# ----------------------------------------------------------------
# Target
# ----------------------------------------------------------------
add_library(engine_platform INTERFACE)

foreach(platform IN LISTS cairn_platforms)
    if(CAIRN_PLATFORM_${platform})
        target_compile_definitions(engine_platform INTERFACE CAIRN_PLATFORM_${platform}=1)
    endif()
endforeach()
