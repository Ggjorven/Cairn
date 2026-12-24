#include "Window.hpp"
#include "cairn/core/Result.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <mutex>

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
    static Result<Window, Error> Window::create(const WindowSpecification& specs) noexcept
    {
        std::scoped_lock<std::mutex> lock(g_InitializerGuard);

        if (g_ActiveWindows == 0)
        {
            int result = glfwInit();
            if (result == GLFW_FALSE)
            {
                return Failure(WindowPlatformInitError(std::source_location::current(), "failed to initialize glfw", result));
            }
        }

        g_ActiveWindows++;

        return Success(Window(specs, nullptr));
    }

    Window::~Window() noexcept
    {
        std::scoped_lock<std::mutex> lock(g_InitializerGuard);

        if (g_ActiveWindows == 1)
        {
            glfwTerminate();
        }

        g_ActiveWindows--;
    }

    Window::Window(const WindowSpecification& specs, void* window)
        : m_Specification(specs), m_Window(window)
    {
    }

}
