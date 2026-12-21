add_library(cairn_graphics STATIC
    VMA.cpp
)
add_library(Cairn::Graphics ALIAS cairn_graphics)

target_include_directories(cairn_graphics PUBLIC
    "${PROJECT_SOURCE_DIR}/cairn/src"
)

target_link_libraries(cairn_graphics PUBLIC engine_sanitizers PRIVATE
    Cairn::Core
    engine_warnings
    Vulkan::Vulkan
    Vulkan::shaderc_combined
    cairn_vma
    glfw
    glm::glm
    Threads::Threads
)

if(ENGINE_ENABLE_TRACY)
    target_link_libraries(cairn_graphics PUBLIC Tracy::TracyClient)
endif()
