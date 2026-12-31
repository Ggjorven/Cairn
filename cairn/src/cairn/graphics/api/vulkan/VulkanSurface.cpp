#include "VulkanSurface.hpp"

#include "cairn/core/Logger.hpp"

#include "cairn/graphics/api/vulkan/VulkanInstance.hpp"

#ifdef CAIRN_PLATFORM_DESKTOP
    #include "cairn/window/platform/desktop/DesktopWindow.hpp"

    #define GLFW_INCLUDE_NONE
    #include <GLFW/glfw3.h>
#endif

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanSurface
    ////////////////////////////////////////////////////////////////////////////////////
    VulkanSurface::VulkanSurface(VulkanInstance& instance, Window& window)
        : m_Instance(instance)
    {
        reattach(window);
    }

    VulkanSurface::~VulkanSurface() noexcept
    {
        release();
    }

    void VulkanSurface::release() noexcept
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Releasing vulkan surface...");

        vkDestroySurfaceKHR(m_Instance.m_Instance, m_Surface, nullptr);
        m_Surface = VK_NULL_HANDLE;
    }

    void VulkanSurface::reattach(Window& window)
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Creating vulkan surface...");

#ifdef CAIRN_PLATFORM_DESKTOP
        DesktopWindow& desktopWindow = static_cast<DesktopWindow&>(window);
        CAIRN_VK_VERIFY(glfwCreateWindowSurface(
            m_Instance.m_Instance, static_cast<GLFWwindow*>(desktopWindow.m_Window), nullptr, &m_Surface));
#else
    #error Cairn Vulkan: No surface creation defined for the current platform.
#endif

        CAIRN_LOG_TRACE(LogSystem::Graphics, "Successfully created vulkan surface.");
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
#elifdef CAIRN_PLATFORM_ANDROID
        return "VK_KHR_android_surface";
#elifdef CAIRN_PLATFORM_APPLE
        return "VK_EXT_metal_surface";
#else
    #error Cairn Vulkan: Unsupported platform...
#endif
    }

}
