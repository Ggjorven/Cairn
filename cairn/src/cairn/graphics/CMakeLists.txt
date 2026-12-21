add_library(cairn_graphics STATIC
    Temp.cpp
)
add_library(Cairn::Graphics ALIAS cairn_graphics)

target_link_libraries(cairn_graphics PUBLIC engine_sanitizers PRIVATE Vulkan::Vulkan Vulkan::shaderc_combined engine_warnings Threads::Threads)
