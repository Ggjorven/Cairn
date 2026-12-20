add_executable(cairn_editor
    src/main.cpp
)

target_link_libraries(cairn_editor PRIVATE Cairn::Cairn engine_warnings engine_sanitizer)
