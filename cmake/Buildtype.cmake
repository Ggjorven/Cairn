
add_library(engine_buildtype INTERFACE)

# Config
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	target_compile_definitions(engine_buildtype INTERFACE
		DEBUG
		CAIRN_CONFIG_DEBUG=1
	)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
	target_compile_definitions(engine_buildtype INTERFACE
		NDEBUG
		CAIRN_CONFIG_RELEASE=1
	)
endif()

