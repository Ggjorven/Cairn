#pragma once

#include <string_view>

#include "cairn/window/Window.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanInstance;

    ////////////////////////////////////////////////////////////////////////////////////
    // Exception
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(VulkanInstanceAndSurfaceIncompatibleException);

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanSurface
    {
    public:
        /*
         * @brief Creates a headless vulkan surface.
         *
         * @throws VulkanException When a vulkan expression return anything but VK_SUCCESS.
         * @throws VulkanInstanceAndSurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Headless.
         */
        explicit VulkanSurface(VulkanInstance& instance);
        /*
         * @brief Creates a vulkan surface for the current window.
         *
         * @throws VulkanException When a vulkan expression return anything but VK_SUCCESS.
         * @throws VulkanInstanceAndSurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Windowed.
         */
        explicit VulkanSurface(VulkanInstance& instance, Window& window);
        ~VulkanSurface() noexcept;

        void release() noexcept;
        /*
         * @brief Create a new surface based on the (new) window.
         *
         * @throws VulkanException When a vulkan expression return anything but VK_SUCCESS.
         * @throws VulkanInstanceAndSurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Windowed.
         */
        void reattach(Window& window);

        /*
         * @brief Returns the extension name for the current platform's surface.
         */
        [[nodiscard]] static std::string_view get_platform_surface_name() noexcept;

    private:
        // NOTE: nullptr means headless
        void create_surface(void* nativeWindow = nullptr);

    private:
        VulkanInstance& m_Instance;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
    };

}
