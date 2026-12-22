# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_library(cairn STATIC
    # Core
    src/cairn/core/Logger.cpp

    # Graphics
    src/cairn/graphics/VMA.cpp
)
add_library(Cairn::Cairn ALIAS cairn)

target_include_directories(cairn PUBLIC src)

target_link_libraries(cairn
    PUBLIC
    engine_sanitizers
    PRIVATE
    Vulkan::Vulkan
    Vulkan::shaderc_combined
    cairn_vma
    glfw
    glm::glm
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
