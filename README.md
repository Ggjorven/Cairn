# Cairn

My attempt at a semi-professional C++23 game engine, bringing together everything I've learned through the years.

## Preview

// TODO: Preview image

## Features

- **Vulkan Renderer** - Modern, explicit graphics.
- **Cross-platform** - Windows, Linux and MacOS support.
- // TODO: More

## Getting Started

### Prerequisites

Ensure you have the following installed on your system:
- Git
- A C++23 or later compiler (e.g. MSVC, GCC or Clang)
- CMake 3.24 or newer and a compatible build tool (make, vs2022 or xcode)
- [Vulkan SDK](./doc/VULKAN-SDK-HELP.md)

### Cloning

```sh
git clone --recursive https://github.com/Ggjorven/Cairn.git
cd Cairn
```

### Building

Build instructions for this project can be found in the relevant BUILDING.md files. Supported platforms are:
- **Windows**: [Visual Studio 2022](./doc/BUILDING.win.md)
- **Linux**: [Make](./doc/BUILDING.lin.md)
- **MacOS**: [XCode](./doc/BUILDING.mac.md)

## Third-party

- [GLFW](https://github.com/glfw/glfw) - Multi-platform library for windowing and input.
- [glm](https://github.com/g-truc/glm) - Mathematics library for graphics software.
- [VMA](https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator) - Easy to integrate Vulkan memory allocation library.
- [volk](https://github.com/zeux/volk) - Easy to integrate Vulkan memory allocation library.
- [shaderc](https://github.com/google/shaderc) - A collection of tools, libraries and tests for shader compilation.
- [tracy](https://github.com/wolfpld/tracy) - A real time, nanosecond resolution frame profiler.
- [Catch2](https://github.com/catchorg/catch2) - A modern test framework for unit-tests.

## License

This project is licensed under the Apache 2.0 License. See [LICENSE](LICENSE.txt) for details.

## Contributing

Contributions are welcome! Please fork the repository and create a pull request with your changes.
