# Building on Windows

This file contains the instructions for [building](#Building), [running](#Running) and [testing](#Testing) on Windows.

## Prerequisites

> [!IMPORTANT]
> Make sure that you installed all the prerequisites listed in the [README](./../README.md#Prerequisites).

1. Open a terminal in the root of the cloned `Cairn`.

## Table of contents

- [Targets](#Targets) - Select the target platform.
- [Variables](#Variables) - Configure build options.
- [Presets](#Presets) - Information about all the different build presets.
- [Building](#Building) - Build all the parts of cairn.
- [Running](#Running) - Run the cairn editor.
- [Testing](#Testing) - Run the unit, integration and end to end tests.

## Targets

CMake detects the target platform automatically. For cross-compilation, pass `-DCMAKE_TOOLCHAIN_FILE=<path>` when configuring a new build directory. Android and iOS are detected, but their builds are not implemented yet.

## Presets

There are multiple pre-configured presets you can use for building, running and testing.
Below are the different presets you can choose from. To use them replace the `debug` in all the commands after `--preset`.

- `debug` - debug build.
- `release` - optimized release build.
- `release-debug` - release-optimized build with debug symbols and logging.

Use `Release` for `--config` and `-C` with the `release` preset, `RelWithDebInfo` with `release-debug`, and `Debug` with the other presets.
There are also 2 sanitizer presets to make sure there is no undefined behavior or anything of the sort:

- `asan` - debug build with address and undefined behavior sanitizers.
- `tsan` - debug build with the thread sanitizer.

The sanitizer presets require GCC or Clang and platform support. They do not work with the MSVC compiler used by the Visual Studio generator below.

## Variables

Pass options when configuring, for example `-DCAIRN_BUILD_TESTS=OFF`:

- `CAIRN_BUILD_TESTS` - build tests (`ON` by default).
- `CAIRN_API` - rendering API: `Vulkan` (default) or `Null`.
- `CAIRN_PROFILING` - enable Tracy profiling (`OFF` by default).
- `CAIRN_MEMORY_PROFILING` - enable memory profiling (`OFF` by default; also enable `CAIRN_PROFILING`).
- `CAIRN_SANITIZER` - `none` (default), `asan`, or `tsan`.

## Building

1. Configure the debug build and generate a 64-bit Visual Studio solution:
    ```powershell
    cmake --preset debug -G "Visual Studio 17 2022" -A x64
    ```
    The `-G` means the generator and `-A` selects the target architecture.

2. Compile the engine, editor, and tests:
    ```powershell
    cmake --build --preset debug --config Debug
    ```

## Running

1. Start the editor from the root directory:
    ```powershell
    .\build\debug\editor\Debug\cairn_editor.exe
    ```
    Replace `debug` in the path with the preset used to build the editor and `Debug` with its configuration.

## Testing

1. Run all the tests using `ctest`:
    ```powershell
    ctest --preset debug -C Debug
    ```
