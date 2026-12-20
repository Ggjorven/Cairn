add_library(cairn_core STATIC
    src/first.cpp
)
add_library(Cairn::Core ALIAS cairn_core)

target_include_directories(cairn_core PRIVATE src)

target_link_libraries(cairn_core PUBLIC engine_sanitizers PRIVATE engine_warnings Threads::Threads)
