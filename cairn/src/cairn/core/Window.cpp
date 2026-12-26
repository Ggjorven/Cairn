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
        CAIRN_VERIFY(!m_Specification.Title.empty(), WindowInvalidSpecificationException, "window title must not be empty");
        CAIRN_VERIFY(!(m_Specification.Width == 0), WindowInvalidSpecificationException, "window width must be non-zero");
        CAIRN_VERIFY(!(m_Specification.Height == 0), WindowInvalidSpecificationException, "window height must be non-zero");

        std::scoped_lock<std::mutex> lock(g_InitializerGuard);

        if (g_ActiveWindows == 0)
        {
            int result = glfwInit();
            if (result == GLFW_FALSE)
            {
                const char* description = nullptr;
                int errorCode = glfwGetError(&description);

                throw WindowPlatformInitException(std::source_location::current(), "failed to initialize glfw ({}): {}",
                    errorCode, ((description != nullptr) ? description : "no description available"));
            }
        }

        g_ActiveWindows++;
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

}
