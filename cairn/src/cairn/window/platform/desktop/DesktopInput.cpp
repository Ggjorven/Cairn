#include "DesktopInput.hpp"

#include "cairn/window/platform/desktop/DesktopWindow.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopInput
    ////////////////////////////////////////////////////////////////////////////////////
    DesktopInput::DesktopInput(DesktopWindow& window) noexcept
        : m_Window(window)
    {
    }

    bool DesktopInput::is_key_pressed(Key keycode) const noexcept
    {
        int state = glfwGetKey(static_cast<GLFWwindow*>(m_Window.m_Window), static_cast<int>(keycode));
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }

    bool DesktopInput::is_mouse_pressed(MouseButton button) const noexcept
    {
        int state = glfwGetMouseButton(static_cast<GLFWwindow*>(m_Window.m_Window), static_cast<int>(button));
        return state == GLFW_PRESS;
    }

    Vec2<double> DesktopInput::get_cursor_position() const noexcept
    {
        double xPos = 0.0;
        double yPos = 0.0;
        glfwGetCursorPos(static_cast<GLFWwindow*>(m_Window.m_Window), &xPos, &yPos);

        return {xPos, yPos};
    }

    void DesktopInput::set_cursor_position(Vec2<double> position) const
    {
        glfwSetCursorPos(static_cast<GLFWwindow*>(m_Window.m_Window), position.x, position.y);
    }

    void DesktopInput::set_cursor_mode(CursorMode mode) const
    {
        glfwSetInputMode(static_cast<GLFWwindow*>(m_Window.m_Window), GLFW_CURSOR, static_cast<int>(mode));
    }

    std::string DesktopInput::get_clipboard() const noexcept
    {
        const char* cStr = glfwGetClipboardString(static_cast<GLFWwindow*>(m_Window.m_Window));
        if (cStr != nullptr)
        {
            return std::string(cStr);
        }

        return {};
    }

    void DesktopInput::set_clipboard(const std::string& input) const noexcept
    {
        glfwSetClipboardString(static_cast<GLFWwindow*>(m_Window.m_Window), input.c_str());
    }

}
