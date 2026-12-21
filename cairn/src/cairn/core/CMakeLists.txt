add_library(cairn_core STATIC
    Logger.cpp
)
add_library(Cairn::Core ALIAS cairn_core)

target_include_directories(cairn_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}../../."
)

target_link_libraries(cairn_core PUBLIC engine_sanitizers PRIVATE engine_warnings Threads::Threads)
