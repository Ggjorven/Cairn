include(FetchContent)

# ----------------------------------------------------------------
# std::thread (for older platforms)
# ----------------------------------------------------------------
find_package(Threads REQUIRED)

# ----------------------------------------------------------------
# GLFW
# ----------------------------------------------------------------
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)

if(CAIRN_PLATFORM_LINUX)
    if(CAIRN_LINUX_BACKEND STREQUAL "X11")
		set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
		set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
    else()
		set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
		set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE)
    endif()
endif()

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.5.1
    GIT_SHALLOW TRUE
	SYSTEM)

function(make_glfw_available_quietly)
	set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
	FetchContent_MakeAvailable(glfw)
endfunction()

make_glfw_available_quietly()

# ----------------------------------------------------------------
# GLM
# ----------------------------------------------------------------
FetchContent_Declare(glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG 1.0.3
	GIT_SHALLOW TRUE
	SYSTEM)

function(make_glm_available_quietly)
	set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
	FetchContent_MakeAvailable(glm)
endfunction()

make_glm_available_quietly()

# ----------------------------------------------------------------
# Catch2
# ----------------------------------------------------------------
if(CAIRN_BUILD_TESTS)
    include(CTest)
    FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.16.1
        GIT_SHALLOW TRUE
		SYSTEM)
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
    include(Catch)
endif()

# ----------------------------------------------------------------
# Tracy
# ----------------------------------------------------------------
if(CAIRN_PROFILING)
    set(TRACY_ENABLE ON CACHE BOOL "" FORCE)

    FetchContent_Declare(tracy
        GIT_REPOSITORY https://github.com/wolfpld/tracy.git
        GIT_TAG v0.15.1
        GIT_SUBMODULES ""
        GIT_SHALLOW TRUE
		SYSTEM)

	function(make_tracy_available_quietly)
		set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
		FetchContent_MakeAvailable(tracy)
	endfunction()

	make_tracy_available_quietly()
endif()

# ----------------------------------------------------------------
# Vulkan
# ----------------------------------------------------------------
if(CAIRN_API STREQUAL "Vulkan")
	find_package(Vulkan REQUIRED COMPONENTS shaderc_combined)

	# The MacOS SDK's Vulkan framework uses @rpath in its install name. Add its
	# parent directory so executables can run directly from the build tree.
	if(CAIRN_PLATFORM_APPLE AND DEFINED ENV{VULKAN_SDK} AND EXISTS "$ENV{VULKAN_SDK}/lib/vulkan.framework")
		list(APPEND CMAKE_BUILD_RPATH "$ENV{VULKAN_SDK}/lib")
	endif()

	# Require VMA
	find_path(CAIRN_VMA_INCLUDE_DIR
		NAMES vk_mem_alloc.h
		HINTS ${Vulkan_INCLUDE_DIRS} # Use VMA from the same SDK as the Vulkan headers.
		PATH_SUFFIXES vma
		NO_DEFAULT_PATH)

	if(NOT CAIRN_VMA_INCLUDE_DIR)
		message(FATAL_ERROR "Cairn: Vulkan Memory Allocator headers not found in the Vulkan SDK. Install the SDK's VMA component.")
	endif()

	add_library(cairn_vma INTERFACE)
	target_include_directories(cairn_vma SYSTEM INTERFACE "${CAIRN_VMA_INCLUDE_DIR}")

	# Require Volk
	find_path(CAIRN_VOLK_INCLUDE_DIR
		NAMES volk.h
		HINTS ${Vulkan_INCLUDE_DIRS} # Use VMA from the same SDK as the Vulkan headers.
		PATH_SUFFIXES volk
		NO_DEFAULT_PATH)

	if(NOT CAIRN_VOLK_INCLUDE_DIR)
		message(FATAL_ERROR "Cairn: Volk headers not found in the Vulkan SDK. Install the SDK's Volk component.")
	endif()

	add_library(cairn_volk INTERFACE)
	target_include_directories(cairn_volk SYSTEM INTERFACE "${CAIRN_VOLK_INCLUDE_DIR}")

	# Require Vulkan-Utility-Libraries
	find_path(CAIRN_VULKAN_UTILITY_INCLUDE_DIR
		NAMES vulkan/utility/vk_format_utils.h
		HINTS ${Vulkan_INCLUDE_DIRS}
		NO_DEFAULT_PATH
		REQUIRED
	)

	if(NOT CAIRN_VULKAN_UTILITY_INCLUDE_DIR)
		message(FATAL_ERROR "Cairn: Vulkan Utility Libraries' headers not found in the Vulkan SDK. Install the SDK's Utility Libraries component.")
	endif()
	# NOTE: We don't need a seperate target with the utility include since it will be included from the vulkan sdk's include dir
endif()
