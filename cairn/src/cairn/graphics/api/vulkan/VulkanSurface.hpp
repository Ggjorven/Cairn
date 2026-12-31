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
    CAIRN_EXCEPTION(VulkanSurfaceCreateException);

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanSurface
    {
    public:
        explicit VulkanSurface(VulkanInstance& instance, Window& window);
        ~VulkanSurface() noexcept;

        void release() noexcept;
        void reattach(Window& window);

        /*
         * @brief Returns the extension name for the current platform's surface.
         */
        [[nodiscard]] static std::string_view get_surface_name() noexcept;

    private:
        VulkanInstance& m_Instance;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
    };

}
