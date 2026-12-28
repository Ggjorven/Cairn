#include "Window.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <mutex>

#include "cairn/core/Logger.hpp"
#include "cairn/profiler/Profiler.hpp"

namespace
{

    std::mutex g_InitializerGuard; // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    uint32_t g_ActiveWindows = 0;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

    void glfw_error_callback(int errorCode, const char* description)
    {
        CAIRN_LOG_ERROR(cairn::LogSystem::Graphics, "GLFW received error: {0} ({1})", description, errorCode);
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Window
    ////////////////////////////////////////////////////////////////////////////////////
    Window::Window(const WindowSpecification& specs)
        : m_Specification(specs)
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Creating new window {{ Title: \"{0}\", Width: {1}, Height: {2} }}.",
            m_Specification.Title, m_Specification.Width, m_Specification.Height);

        CAIRN_VERIFY(!m_Specification.Title.empty(), WindowInvalidSpecificationException, "window title must not be empty");
        CAIRN_VERIFY(m_Specification.Width != 0, WindowInvalidSpecificationException, "window width must be non-zero");
        CAIRN_VERIFY(m_Specification.Height != 0, WindowInvalidSpecificationException, "window height must be non-zero");
        CAIRN_VERIFY(
            m_Specification.EventCallback != nullptr, WindowInvalidSpecificationException, "window must have an event callback");

        // GLFW initialization
        {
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

                glfwSetErrorCallback(glfw_error_callback);
            }

            g_ActiveWindows++;
        }

        // Set user set flags
        glfwWindowHint(GLFW_RESIZABLE, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::Resizable)));
        glfwWindowHint(GLFW_VISIBLE, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::Visible)));
        glfwWindowHint(GLFW_MAXIMIZED, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::Maximized)));
        glfwWindowHint(GLFW_FLOATING, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::AlwaysOnTop)));
        glfwWindowHint(
            GLFW_TRANSPARENT_FRAMEBUFFER, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::TransparentFramebuffer)));
        glfwWindowHint(GLFW_FOCUSED, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::Focused)));
        glfwWindowHint(GLFW_FOCUS_ON_SHOW, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::FocusOnShow)));
        glfwWindowHint(GLFW_CENTER_CURSOR, static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::CenterCursor)));

        // Create the window
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        m_Window = glfwCreateWindow(
            static_cast<int>(specs.Width), static_cast<int>(specs.Height), specs.Title.c_str(), nullptr, nullptr);

        if (m_Window == nullptr)
        {
            const char* description = nullptr;
            int errorCode = glfwGetError(&description);

            g_ActiveWindows--;
            throw WindowCreateException(std::source_location::current(), "failed to create window: ", errorCode,
                ((description != nullptr) ? description : "no description available"));
        }

        // Note: Decorated must be set after the window is created: https://github.com/glfw/glfw/issues/2060
        glfwSetWindowAttrib(static_cast<GLFWwindow*>(m_Window), GLFW_DECORATED,
            static_cast<int>(static_cast<bool>(specs.Flags & WindowFlags::Decorated)));

        // Making sure we can access the data in the callbacks
        glfwSetWindowUserPointer(static_cast<GLFWwindow*>(m_Window), (void*)&m_Specification);

        // Setting the callbacks
        glfwSetWindowSizeCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int width, int height) // NOLINT
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));
                data.Width = width;
                data.Height = height;

                WindowResizeEvent event = WindowResizeEvent(width, height);
                data.EventCallback(event);
            });
        glfwSetWindowCloseCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window)
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                // NOTE: Let the event handler decide whether to close the window with close()
                glfwSetWindowShouldClose(window, GLFW_FALSE);

                WindowCloseEvent event = WindowCloseEvent();
                data.EventCallback(event);
            });

        glfwSetKeyCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int key, int, int action, int)
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                switch (action)
                {
                case GLFW_PRESS:
                {
                    KeyPressedEvent event = KeyPressedEvent(key, 0);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    KeyReleasedEvent event = KeyReleasedEvent(key);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_REPEAT:
                {
                    KeyPressedEvent event = KeyPressedEvent(key, 1);
                    data.EventCallback(event);
                    break;
                }

                default:
                    CAIRN_LOG_WARN(LogSystem::Graphics, "Received key callback for keycode: {0} but the action is unknown: {1}.",
                        key, action);
                    break;
                }
            });
        glfwSetCharCallback(static_cast<GLFWwindow*>(m_Window), // NOTE: This is for unicode keys that are not 1:1 mappings of
                                                                // physical keys
            [](GLFWwindow* window, unsigned int keycode)
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                KeyTypedEvent event = KeyTypedEvent(keycode);
                data.EventCallback(event);
            });

        glfwSetMouseButtonCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int button, int action, int) // NOLINT
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                switch (action)
                {
                case GLFW_PRESS:
                {
                    MouseButtonPressedEvent event = MouseButtonPressedEvent(button);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    MouseButtonReleasedEvent event = MouseButtonReleasedEvent(button);
                    data.EventCallback(event);
                    break;
                }

                default:
                    CAIRN_LOG_WARN(LogSystem::Graphics,
                        "Received mouse callback for mousebutton: {0} but the action is unknown: {1}.", button, action);
                    break;
                }
            });
        glfwSetScrollCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, double xOffset, double yOffset)
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                MouseScrolledEvent event = MouseScrolledEvent(static_cast<float>(xOffset), static_cast<float>(yOffset));
                data.EventCallback(event);
            });
        glfwSetCursorPosCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, double xPos, double yPos)
            {
                WindowSpecification& data = *static_cast<WindowSpecification*>(glfwGetWindowUserPointer(window));

                MouseMovedEvent event = MouseMovedEvent(static_cast<float>(xPos), static_cast<float>(yPos));
                data.EventCallback(event);
            });
    }

    Window::~Window() noexcept
    {
        if (m_Window != nullptr)
        {
            glfwDestroyWindow(static_cast<GLFWwindow*>(m_Window));
            m_Window = nullptr;
        }

        {
            std::scoped_lock<std::mutex> lock(g_InitializerGuard);
            if (g_ActiveWindows == 1)
            {
                glfwTerminate();
            }

            g_ActiveWindows--;
        }
    }

    void Window::poll_events() noexcept
    {
        CAIRN_MARK_FRAME();
        CAIRN_PROFILE_SCOPE("Window::poll_events()");
        glfwPollEvents();
    }

    void Window::close() noexcept
    {
        m_Open = false;
    }

    void Window::force_close() noexcept
    {
        close();
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_Window));
        m_Window = nullptr;
    }

    bool Window::is_open() const noexcept
    {
        return m_Open;
    }

    bool Window::has_transparent_framebuffer() const noexcept
    {
        return static_cast<bool>(glfwGetWindowAttrib(static_cast<GLFWwindow*>(m_Window), GLFW_TRANSPARENT_FRAMEBUFFER));
    }
}
