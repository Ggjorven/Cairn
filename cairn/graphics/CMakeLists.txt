add_library(cairn_graphics STATIC
    src/first.cpp
)
add_library(Cairn::Graphics ALIAS cairn_graphics)

target_include_directories(cairn_graphics PRIVATE src)

target_link_libraries(cairn_graphics PUBLIC engine_sanitizers PRIVATE Vulkan::Vulkan engine_warnings)
