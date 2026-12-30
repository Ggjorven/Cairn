# Vulkan SDK Help

This file contains instructions to help with installing the Vulkan SDK on any platform.

## Platforms

- [Windows](#Windows)
- [Linux](#Linux)
- [MacOS](#MacOS)

## Windows

1. Download the latest windows installer from [https://vulkan.lunarg.com/sdk/home](https://vulkan.lunarg.com/sdk/home).

2. Run the installer, keep the defaults until the components.

3. When asked for components make sure `shaderc`, `VMA` and `Utility` are checked.

4. Finally for the location choose `~/VulkanSDK`.

5. Open a new terminal and verify the installation:
    ```powershell
    vulkaninfo --summary
    ```

## Linux

1. Download the latest Linux SDK tarball from [https://vulkan.lunarg.com/sdk/home](https://vulkan.lunarg.com/sdk/home).

2. Open a terminal in the folder where the tarball was downloaded.

3. Create a folder to extract the vulkan sdk to, I recommend `~/vulkan-sdk`.
    ```sh
    mkdir -p ~/vulkan-sdk
    ```

4. Extract the tarball to a directory of your choice. In this case `~/vulkan-sdk`:
    ```sh
    tar -xJf vulkansdk-linux-x86_64-<version>.tar.gz -C ~/vulkan-sdk
    ```
    Where `<version>` is the version of the SDK you downloaded.

5. Now we need to make it so each new terminal gets all the environment variables. For bash edit `~/.bashrc` and for zsh edit `~/.zshrc`. We'll use bash in this example:
    ```sh
    nano ~/.bashrc
    ```

6. At the bottom of the file add:
    ```sh
    source ~/vulkan-sdk/<version>/setup-env.sh
    ```
    Where `<version>` is again the version of the SDK you downloaded.
    You can close the file by doing `Ctrl + X` and then `Y`.

7. Now open a fresh terminal and verify the installation:
    ```sh
    vulkaninfo --summary
    ```

## MacOS

1. Download the latest MacOS ZIP file from [https://vulkan.lunarg.com/sdk/home](https://vulkan.lunarg.com/sdk/home).

2. Open a terminal in the directory where you downloaded the ZIP file.

3. Extract the archive:
    ```sh
    unzip vulkansdk-macos-<version>.zip
    ```
    Where `<version>` is the version of the SDK you downloaded.

4. Now there should be an installer in the download directory. Before running that create a destination directory:
    ```sh
    mkdir -p ~/VulkanSDK
    ```

5. Now run the installer, keep the defaults until the components.

6. When asked for components make sure `shaderc`, `VMA` and `Utility` are checked.

7. Finally for the location choose `~/VulkanSDK`.

8. Now we need to make it so all the environment variables are set up in each terminal. For zsh edit `~/.zshrc` and for bash edit `~/.bashrc`. We'll use zsh in this example, since it's the default on MacOS:
    ```sh
    nano ~/.zshrc
    ```

9. At the bottom of the file add:
    ```sh
    source ~/VulkanSDK/<version>/setup-env.sh
    ```
    Where `<version>` is again the version of the SDK you downloaded.
    You can close the file by doing `Ctrl + X` and then `Y`.

10. Finally verify the installation:
    ```sh
    vulkaninfo --summary
    ```

For more details, see the LunarG getting started guides for [Windows](https://vulkan.lunarg.com/doc/view/latest/windows/getting_started.html), [Linux](https://vulkan.lunarg.com/doc/view/latest/linux/getting_started.html) and [MacOS](https://vulkan.lunarg.com/doc/view/latest/mac/getting_started.html).
