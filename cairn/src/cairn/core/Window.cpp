#include "Window.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <mutex>

#include "cairn/core/Logger.hpp"

namespace
{

    std::mutex g_InitializerGuard; // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    uint32_t g_ActiveWindows = 0;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

}

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Window
    ////////////////////////////////////////////////////////////////////////////////////
    Window::Window(const WindowSpecification& specs)
        : m_Specification(specs)
    {
        std::scoped_lock<std::mutex> lock(g_InitializerGuard);

        if (g_ActiveWindows == 0)
        {
            int result = glfwInit();
            if (result == GLFW_FALSE)
            {
            }
            throw WindowPlatformInitException(std::source_location::current(), "failed to initialize glfw", result);
        }

        g_ActiveWindows++;
    }

    Window::~Window() noexcept
    {
        std::scoped_lock<std::mutex> lock(g_InitializerGuard);
        CAIRN_LOG_TRACE("DESTURCTOR");

        if (g_ActiveWindows == 1)
        {
            glfwTerminate();
        }

        g_ActiveWindows--;
    }

}
