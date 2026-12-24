add_library(engine_buildtype INTERFACE)

# RelWithDebInfo retains optimized code and symbols while enabling Cairn diagnostics.
target_compile_definitions(engine_buildtype INTERFACE
    $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:DEBUG;CAIRN_CONFIG_DEBUG=1>
    $<$<OR:$<CONFIG:Release>,$<CONFIG:MinSizeRel>>:CAIRN_CONFIG_RELEASE=1>
)

# CMake defaults to -O2 for RelWithDebInfo and -O3 for Release on these
# compilers. Match Release optimization while retaining debug symbols.
add_compile_options(
    $<$<AND:$<CONFIG:RelWithDebInfo>,$<COMPILE_LANG_AND_ID:C,GNU,Clang,AppleClang>>:-O3>
    $<$<AND:$<CONFIG:RelWithDebInfo>,$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>>:-O3>
)

