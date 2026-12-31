add_library(engine_sanitizers INTERFACE)

if(CAIRN_SANITIZER STREQUAL "asan")
    # ASan: out-of-bounds, use-after-free, leaks. UBSan: signed overflow, bad shifts...
    set(_san -fsanitize=address,undefined)
elseif(CAIRN_SANITIZER STREQUAL "tsan")
    # TSan: data races between threads.
    set(_san -fsanitize=thread)
elseif(NOT CAIRN_SANITIZER STREQUAL "none")
    message(FATAL_ERROR "CAIRN_SANITIZER must be none|asan|tsan (got '${CAIRN_SANITIZER}')")
endif()

if(_san)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
		message(FATAL_ERROR "Cairn: Sanitizers need GCC or Clang")
    endif()

    target_compile_options(engine_sanitizers INTERFACE ${_san} -fno-omit-frame-pointer -g)
    target_link_options(engine_sanitizers INTERFACE ${_san})

	message(STATUS "Cairn: Sanitizer enabled: ${CAIRN_SANITIZER}")
endif()
