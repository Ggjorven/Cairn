#pragma once

#include <string_view>

#include "cairn/window/Window.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exception
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(VulkanSurfaceCreateException);

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanSurface
    {
    public:
        explicit VulkanSurface(Window& window);
        ~VulkanSurface() noexcept;

        /*
         * @brief Returns the extension name for the current platform's surface.
         */
        [[nodiscard]] static std::string_view get_surface_name() noexcept;

    private:
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
    };

}
