add_library(cairn_core STATIC
    Logger.cpp
)
add_library(Cairn::Core ALIAS cairn_core)

target_link_libraries(cairn_core PUBLIC engine_sanitizers PRIVATE engine_warnings Threads::Threads)
