#include "VulkanSurface.hpp"

#include "cairn/core/Core.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    VulkanSurface::VulkanSurface(Window& window)
    {
        // TODO: ...
    }

    VulkanSurface::~VulkanSurface() noexcept
    {
        // TODO: ...
    }

    std::string_view VulkanSurface::get_surface_name() noexcept
    {
#ifdef CAIRN_PLATFORM_WINDOWS
        return "VK_KHR_win32_surface";
#elifdef CAIRN_PLATFORM_LINUX
    #ifdef CAIRN_DISPLAY_WAYLAND
        return "VK_KHR_wayland_surface";
    #elifdef CAIRN_DISPLAY_X11
        return "VK_KHR_xcb_surface";
    #else
        #error Cairn Vulkan: No display manager defined for linux.
    #endif
#elifdef CAIRN_PLATFORM_MACOS
        return "VK_EXT_metal_surface";
#else
    #error Cairn Vulkan: Unsupported platform...
#endif
    }

}
