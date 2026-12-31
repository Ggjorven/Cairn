# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_library(cairn STATIC
    # Core
    src/cairn/core/Logger.cpp

    # Profiler
    src/cairn/profiler/Profiler.cpp

    # Graphics
)
add_library(Cairn::Cairn ALIAS cairn)

target_include_directories(cairn PUBLIC src)

target_compile_definitions(cairn PUBLIC
    _CRT_SECURE_NO_WARNINGS
    _SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS
)

target_link_libraries(cairn
    PUBLIC
    engine_sanitizers
    engine_buildtype
    glm::glm
    PRIVATE
    glfw
    Threads::Threads
    engine_warnings
)

if(ENGINE_PLATFORM STREQUAL "Desktop")
    target_sources(cairn PRIVATE
        # Platform
        src/cairn/platform/desktop/DesktopPlatform.cpp

        # Window
        src/cairn/window/platform/desktop/DesktopWindow.cpp
        src/cairn/window/platform/desktop/DesktopInput.cpp
    )

    target_compile_definitions(cairn PUBLIC
        CAIRN_PLATFORM_DESKTOP
    )

    if(ENGINE_LINUX_BACKEND STREQUAL "WAYLAND")
        target_compile_definitions(cairn PUBLIC
            CAIRN_DISPLAY_WAYLAND
        )
    elseif(ENGINE_LINUX_BACKEND STREQUAL "X11")
        target_compile_definitions(cairn PUBLIC
            CAIRN_DISPLAY_X11
        )
    endif()
endif()

if(ENGINE_API STREQUAL "Vulkan")
    target_sources(cairn PRIVATE
        # Vulkan
        src/cairn/graphics/api/vulkan/VulkanInstance.cpp
        src/cairn/graphics/api/vulkan/detail/Vulkan.cpp
    )

    target_link_libraries(cairn PUBLIC
        Vulkan::Vulkan
        Vulkan::shaderc_combined
        cairn_vma
        cairn_volk
    )

    target_compile_definitions(cairn PUBLIC
        VK_NO_PROTOTYPES
        CAIRN_API_VULKAN
    )
elseif(ENGINE_API STREQUAL "Null")
    target_sources(cairn PRIVATE
        # Null
    )

    target_compile_definitions(cairn PUBLIC
        CAIRN_API_NULL
    )
endif()

if(ENGINE_PROFILING)
    target_compile_definitions(cairn PUBLIC CAIRN_PROFILING=1)
    target_link_libraries(cairn PUBLIC Tracy::TracyClient)
endif()

if(ENGINE_MEMORY_PROFILING)
    target_compile_definitions(cairn PUBLIC CAIRN_MEMORY_PROFILING=1)
endif()

if(MSVC)
    # Public headers use __VA_OPT__, which requires MSVC's conforming preprocessor.
    target_compile_options(cairn PUBLIC /Zc:preprocessor)
endif()

# ----------------------------------------------------------------
# Cairn tests
# ----------------------------------------------------------------
if(ENGINE_BUILD_TESTS)
    # Unit
    add_subdirectory(tests/unit)

    # Integration
    # TODO: ...

    # End to end
    # TODO: ...
endif()
