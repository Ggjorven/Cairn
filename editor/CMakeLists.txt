add_executable(cairn_editor
    src/main.cpp
)

target_link_libraries(cairn_editor PUBLIC engine_sanitizers PRIVATE Cairn::Cairn engine_warnings)
