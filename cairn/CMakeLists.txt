# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_subdirectory(src/cairn/core)
add_subdirectory(src/cairn/graphics)

add_library(cairn STATIC
    src/cairn/lib.cpp
)
add_library(Cairn::Cairn ALIAS cairn)

target_include_directories(cairn PUBLIC src)

target_link_libraries(cairn
    PUBLIC
    Cairn::Core
    Cairn::Graphics
    engine_sanitizers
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
