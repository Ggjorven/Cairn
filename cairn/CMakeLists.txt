# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_library(cairn STATIC
    # Core
    src/cairn/core/Logger.cpp
    src/cairn/core/Window.cpp

    # Graphics
    src/cairn/graphics/VMA.cpp
)
add_library(Cairn::Cairn ALIAS cairn)

target_include_directories(cairn PUBLIC src)

target_compile_definitions(cairn PUBLIC
    _CRT_SECURE_NO_WARNINGS
)

target_link_libraries(cairn
    PUBLIC
    engine_sanitizers
    engine_buildtype
    PRIVATE
    glfw
    glm::glm
    Vulkan::Vulkan
    Vulkan::shaderc_combined
    cairn_vma
    Threads::Threads
    engine_warnings
)

if(ENGINE_ENABLE_TRACY)
    target_link_libraries(cairn PUBLIC Tracy::TracyClient)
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
