#pragma once

#include <string_view>

#include "cairn/window/Window.hpp"

#include "cairn/graphics/APISurface.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanInstance;

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanSurface : public APISurface
    {
    public:
        /*
         * @brief Creates a headless vulkan surface.
         *
         * @throws APIOperationFailed When a vulkan expression returns anything but VK_SUCCESS.
         * @throws APISurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Headless.
         */
        explicit VulkanSurface(VulkanInstance& instance);
        /*
         * @brief Creates a vulkan surface for the current window.
         *
         * @throws APIOperationFailed When a vulkan expression returns anything but VK_SUCCESS.
         * @throws APISurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Windowed.
         */
        explicit VulkanSurface(VulkanInstance& instance, Window& window);
        ~VulkanSurface() noexcept override;

        void release() noexcept override;
        /*
         * @brief Create a new surface based on the (new) window.
         *
         * @throws APIOperationFailed When a vulkan expression returns anything but VK_SUCCESS.
         * @throws APISurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Windowed.
         */
        void reattach(Window& window) override;

        /*
         * @brief Returns the extension name for the current platform's surface.
         */
        [[nodiscard]] static std::string_view get_platform_surface_name(bool headless = false) noexcept;

        // clang-format off
        [[nodiscard]] VkSurfaceKHR get_vk_surface() const noexcept { return m_Surface; }
        // clang-format on

    private:
        // NOTE: nullptr means headless
        void create_surface(void* nativeWindow = nullptr);

    private:
        VulkanInstance& m_Instance;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
    };

}
