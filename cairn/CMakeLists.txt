# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_subdirectory(core)
add_subdirectory(graphics)

add_library(cairn STATIC
    src/library.cpp
)
add_library(Cairn::Cairn ALIAS cairn)

target_link_libraries(cairn
    PUBLIC Cairn::Core Cairn::Graphics engine_sanitizers
    PRIVATE engine_warnings)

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
