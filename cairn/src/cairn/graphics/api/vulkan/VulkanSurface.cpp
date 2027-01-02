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
    VulkanSurface::VulkanSurface(VulkanInstance& instance)
        : m_Instance(instance)
    {
        CAIRN_VERIFY(m_Instance.get_mode() == APIInstanceMode::Headless, APISurfaceIncompatibleException,
            "creating surface without a window even though the instance was not created with the headless mode");

        create_surface(nullptr);
    }

    VulkanSurface::VulkanSurface(VulkanInstance& instance, Window& window)
        : m_Instance(instance)
    {
        CAIRN_VERIFY(m_Instance.get_mode() == APIInstanceMode::Windowed, APISurfaceIncompatibleException,
            "creating surface with a window even though the instance was not created with the windowed mode");

        reattach(window);
    }

    VulkanSurface::~VulkanSurface() noexcept
    {
        release();
    }

    void VulkanSurface::release() noexcept
    {
        if (m_Surface != VK_NULL_HANDLE)
        {
            CAIRN_LOG_TRACE(LogSystem::Graphics, "Releasing vulkan surface...");

            vkDestroySurfaceKHR(m_Instance.get_vk_instance(), m_Surface, nullptr);
            m_Surface = VK_NULL_HANDLE;
        }
    }

    void VulkanSurface::reattach(Window& window)
    {
        CAIRN_VERIFY(m_Instance.get_mode() == APIInstanceMode::Windowed, APISurfaceIncompatibleException,
            "reattaching to surface with a window even though the instance was not created with the windowed mode");

#ifdef CAIRN_PLATFORM_DESKTOP
        DesktopWindow& desktopWindow = static_cast<DesktopWindow&>(window);
        create_surface(desktopWindow.m_Window);
#else
    #error Cairn Vulkan: No surface creation defined for the current platform.
#endif
    }

    std::string_view VulkanSurface::get_platform_surface_name(bool headless) noexcept
    {
        if (headless)
        {
            return VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME;
        }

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

    void VulkanSurface::create_surface(void* nativeWindow)
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Creating vulkan surface...");

        // Non-headless
        if (nativeWindow != nullptr)
        {
#ifdef CAIRN_PLATFORM_DESKTOP
            CAIRN_VK_VERIFY(glfwCreateWindowSurface(
                m_Instance.get_vk_instance(), static_cast<GLFWwindow*>(nativeWindow), nullptr, &m_Surface));
#else
    #error Cairn Vulkan: No surface creation defined for the current platform.
#endif
        }
        // Headless
        else
        {
            VkHeadlessSurfaceCreateInfoEXT createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT;
            createInfo.pNext = nullptr;
            createInfo.flags = 0;

            CAIRN_VK_VERIFY(vkCreateHeadlessSurfaceEXT(m_Instance.get_vk_instance(), &createInfo, nullptr, &m_Surface));
        }

        CAIRN_LOG_TRACE(LogSystem::Graphics, "Successfully created vulkan surface.");
    }

}
