# ----------------------------------------------------------------
# Cairn static library
# ----------------------------------------------------------------
add_library(cairn STATIC
    src/main.cpp
)

target_include_directories(cairn PRIVATE src)

# TODO: Seperate modules (e.g. graphics)
# add_subdirectory()
target_link_libraries(cairn PUBLIC engine_sanitizers PRIVATE engine_warnings)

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
