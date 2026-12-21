# Building on Linux

This file contains the instructions for [building](#Building), [running](#Running) and [testing](#Testing) on linux.

## Prerequisites

> [!IMPORTANT]
> Make sure that you installed all the prerequisites listed in the [README](./../README.md).

1. Open a terminal in the root of the cloned `Cairn`.

## Table of contents

- [Presets](#Presets) - Information about all the different build presets.
- [Building](#Building) - Build all the parts of cairn.
- [Running](#Running) - Run the cairn editor.
- [Testing](#Testing) - Run the unit, integration and end to end tests.

## Presets

There are multiple pre-configured presets you can use for building, running and testing.
Below are the different presets you can choose from. To use them replace the `debug` in all the commands after `--preset`.

- `debug` - debug build.
- `release` - optimized release build.

There are also 2 sanitizer presets to make sure there is no undefined behavior or anything of the sort:

- `asan` - debug build with address and undefined behavior sanitizers.
- `tsan` - debug build with the thread sanitizer.

## Building

1. Configure the debug build and generate Makefiles:
    ```sh
    cmake --preset debug -G "Unix Makefiles"
    ```
    The `-G` means the generator, you can also use `Ninja`.

2. Compile the engine, editor, and tests:
    ```sh
    cmake --build --preset debug
    ```

3. Run the tests to check the build:
    ```sh
    ctest --preset debug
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
