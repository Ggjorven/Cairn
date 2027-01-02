#include "DesktopWindow.hpp"
#include "cairn/core/Exception.hpp"
#include "cairn/window/Window.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "cairn/core/Logger.hpp"

namespace
{

    // NOTE: Since glfw doesn't expose a method to check if it has been initialized I made this method based on:
    // https://github.com/glfw/glfw/issues/2036#issuecomment-1066146060
    bool glfw_is_initialized()
    {
        (void)glfwGetKeyScancode(GLFW_KEY_0);
        return glfwGetError(nullptr) != GLFW_NOT_INITIALIZED;
    }

    constexpr std::string_view glfw_platform_to_string(int platform)
    {
        switch (platform)
        {
        case GLFW_PLATFORM_WIN32:
            return "win32";
        case GLFW_PLATFORM_COCOA:
            return "cocoa";
        case GLFW_PLATFORM_WAYLAND:
            return "wayland";
        case GLFW_PLATFORM_X11:
            return "X11";
        case GLFW_PLATFORM_NULL:
            return "null";

        default:
            break;
        }

        CAIRN_UNREACHABLE();
        return "Unknown";
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopWindow
    ////////////////////////////////////////////////////////////////////////////////////
    DesktopWindow::DesktopWindow(const DesktopWindowSpecification& specs)
        : m_Specification(specs), m_Input(*this)
    {
        CAIRN_LOG_INFO(LogSystem::Graphics, "Creating new window {{ Title: \"{0}\", Width: {1}, Height: {2} }}.",
            m_Specification.Title, m_Specification.Width, m_Specification.Height);

        CAIRN_VERIFY(!m_Specification.Title.empty(), WindowInvalidSpecificationException, "window title must not be empty");
        CAIRN_VERIFY(m_Specification.Width != 0, WindowInvalidSpecificationException, "window width must be non-zero");
        CAIRN_VERIFY(m_Specification.Height != 0, WindowInvalidSpecificationException, "window height must be non-zero");
        CAIRN_VERIFY(
            m_Specification.EventCallback != nullptr, WindowInvalidSpecificationException, "window must have an event callback");

        CAIRN_VERIFY(glfw_is_initialized(), WindowPlatformNotInitializedException, "window platform is not initialized");

        // Set user set flags
        glfwWindowHint(GLFW_RESIZABLE, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::Resizable)));
        glfwWindowHint(GLFW_VISIBLE, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::Visible)));
        glfwWindowHint(GLFW_MAXIMIZED, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::Maximized)));
        glfwWindowHint(GLFW_FLOATING, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::AlwaysOnTop)));
        glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER,
            static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::TransparentFramebuffer)));
        glfwWindowHint(GLFW_FOCUSED, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::Focused)));
        glfwWindowHint(GLFW_FOCUS_ON_SHOW, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::FocusOnShow)));
        glfwWindowHint(GLFW_CENTER_CURSOR, static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::CenterCursor)));

        // Create the window
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        m_Window = glfwCreateWindow(
            static_cast<int>(specs.Width), static_cast<int>(specs.Height), specs.Title.c_str(), nullptr, nullptr);

        if (m_Window == nullptr)
        {
            const char* description = nullptr;
            int errorCode = glfwGetError(&description);

            throw WindowCreateException(std::source_location::current(), "failed to create window: ", errorCode,
                ((description != nullptr) ? description : "no description available"));
        }

        CAIRN_LOG_TRACE(LogSystem::Graphics, "Succesfully created {} window.", glfw_platform_to_string(glfwGetPlatform()));

        // Note: Decorated must be set after the window is created: https://github.com/glfw/glfw/issues/2060
        glfwSetWindowAttrib(static_cast<GLFWwindow*>(m_Window), GLFW_DECORATED,
            static_cast<int>(static_cast<bool>(specs.Flags & DesktopWindowFlags::Decorated)));

        // Making sure we can access the data in the callbacks
        glfwSetWindowUserPointer(static_cast<GLFWwindow*>(m_Window), (void*)&m_Specification);

        // Setting the callbacks
        glfwSetWindowSizeCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int width, int height) // NOLINT
            {
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));
                data.Width = width;
                data.Height = height;

                DesktopWindowResizeEvent event = DesktopWindowResizeEvent(width, height);
                data.EventCallback(event);
            });
        glfwSetWindowCloseCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window)
            {
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

                // NOTE: Let the event handler decide whether to close the window with close()
                glfwSetWindowShouldClose(window, GLFW_FALSE);

                DesktopWindowCloseEvent event = DesktopWindowCloseEvent();
                data.EventCallback(event);
            });

        glfwSetKeyCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int key, int, int action, int)
            {
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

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
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

                KeyTypedEvent event = KeyTypedEvent(keycode);
                data.EventCallback(event);
            });

        glfwSetMouseButtonCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, int button, int action, int) // NOLINT
            {
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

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
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

                MouseScrolledEvent event = MouseScrolledEvent(static_cast<float>(xOffset), static_cast<float>(yOffset));
                data.EventCallback(event);
            });
        glfwSetCursorPosCallback(static_cast<GLFWwindow*>(m_Window),
            [](GLFWwindow* window, double xPos, double yPos)
            {
                DesktopWindowSpecification& data = *static_cast<DesktopWindowSpecification*>(glfwGetWindowUserPointer(window));

                MouseMovedEvent event = MouseMovedEvent(static_cast<float>(xPos), static_cast<float>(yPos));
                data.EventCallback(event);
            });
    }

    DesktopWindow::~DesktopWindow() noexcept
    {
        if (m_Window != nullptr)
        {
            CAIRN_LOG_INFO(LogSystem::Graphics, "Destroying window...");

            glfwDestroyWindow(static_cast<GLFWwindow*>(m_Window));
            m_Window = nullptr;
        }
    }

    void DesktopWindow::close() noexcept
    {
        m_Open = false;
    }

    void DesktopWindow::force_close() noexcept
    {
        CAIRN_LOG_INFO(LogSystem::Graphics, "Force-closing window...");

        close();
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_Window));
        m_Window = nullptr;
    }

    bool DesktopWindow::is_open() const noexcept
    {
        return m_Open;
    }

    bool DesktopWindow::has_transparent_framebuffer() const noexcept
    {
        return static_cast<bool>(glfwGetWindowAttrib(static_cast<GLFWwindow*>(m_Window), GLFW_TRANSPARENT_FRAMEBUFFER));
    }

    const DesktopInput& DesktopWindow::get_input() const noexcept
    {
        return m_Input;
    }

    VkSurfaceKHR DesktopWindow::create_vk_surface(VkInstance instance) const
    {
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        CAIRN_VK_VERIFY(glfwCreateWindowSurface(instance, static_cast<GLFWwindow*>(m_Window), nullptr, &surface));
        return surface;
    }

}
