# Building on Linux

This file contains the instructions for [building](#Building), [running](#Running) and [testing](#Testing) on linux.

## Prerequisites

> [!IMPORTANT]
> Make sure that you installed all the prerequisites listed in the [README](./../README.md#Prerequisites).

1. Open a terminal in the root of the cloned `Cairn`.

2. Install the packages for your chosen window system. [Wayland](#Wayland) is the default, but [X11](#X11) is also supported.

### Wayland

```sh
# Ubuntu
sudo apt install pkg-config libwayland-dev libxkbcommon-dev wayland-protocols

# Fedora
sudo dnf install pkgconf-pkg-config wayland-devel libxkbcommon-devel wayland-protocols-devel

# Arch
sudo pacman -S pkgconf wayland libxkbcommon wayland-protocols
```

### X11

```sh
# Ubuntu
sudo apt install libx11-dev libxcursor-dev libxi-dev libxinerama-dev libxrandr-dev

# Fedora
sudo dnf install libX11-devel libXcursor-devel libXi-devel libXinerama-devel libXrandr-devel

# Arch
sudo pacman -S libx11 libxcursor libxi libxinerama libxrandr
```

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

There are also 2 sanitizer presets to make sure there is no undefined behavior or anything of the sort:

- `asan` - debug build with address and undefined behavior sanitizers.
- `tsan` - debug build with the thread sanitizer.

## Variables

Pass options when configuring, for example `-DCAIRN_BUILD_TESTS=OFF`:

- `CAIRN_BUILD_TESTS` - build tests (`ON` by default).
- `CAIRN_API` - rendering API: `Vulkan` (default) or `Null`.
- `CAIRN_PROFILING` - enable Tracy profiling (`OFF` by default).
- `CAIRN_MEMORY_PROFILING` - enable memory profiling (`OFF` by default; also enable `CAIRN_PROFILING`).
- `CAIRN_SANITIZER` - `none` (default), `asan`, or `tsan`.
- `CAIRN_LINUX_BACKEND` - window system: `WAYLAND` (default) or `X11`.

## Building

1. Configure the debug build and generate Makefiles:
    ```sh
    cmake --preset debug -G "Unix Makefiles"
    ```
    The `-G` means the generator, you can also use `Ninja`.

    The default Linux window system is Wayland. To build for X11 instead, configure with:
    ```sh
    cmake --preset debug -G "Unix Makefiles" -DCAIRN_LINUX_BACKEND=X11
    ```
    To switch back, configure with `-DCAIRN_LINUX_BACKEND=WAYLAND`. The selected backend determines which GLFW support is built.

2. Compile the engine, editor, and tests:
    ```sh
    cmake --build --preset debug
    ```

## Running

1. Start the editor from the root directory:
    ```sh
    ./build/debug/editor/cairn_editor
    ```
    Replace `debug` in the path with the preset used to build the editor.

## Testing

1. Run all the tests using `ctest`:
    ```sh
    ctest --preset debug
    ```
