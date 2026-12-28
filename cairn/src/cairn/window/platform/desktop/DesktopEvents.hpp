#pragma once

#include <cstdint>
#include <variant>

#include "cairn/window/platform/desktop/Keycodes.hpp"
#include "cairn/window/platform/desktop/Mousecodes.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Windows events
    ////////////////////////////////////////////////////////////////////////////////////
    class DesktopWindowResizeEvent
    {
    public:
        constexpr DesktopWindowResizeEvent(uint32_t width, uint32_t height) noexcept
            : m_Width(width), m_Height(height)
        {
        }
        constexpr ~DesktopWindowResizeEvent() noexcept = default;

        [[nodiscard]] constexpr uint32_t width() const noexcept
        {
            return m_Width;
        }

        [[nodiscard]] constexpr uint32_t height() const noexcept
        {
            return m_Height;
        }

    private:
        uint32_t m_Width;
        uint32_t m_Height;
    };

    class DesktopWindowCloseEvent
    {
    public:
        constexpr DesktopWindowCloseEvent() noexcept = default;
        constexpr ~DesktopWindowCloseEvent() noexcept = default;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Key events
    ////////////////////////////////////////////////////////////////////////////////////
    class KeyPressedEvent
    {
    public:
        constexpr KeyPressedEvent(int keycode, int repeatCount) noexcept
            : m_Keycode(static_cast<Key>(keycode)), m_RepeatCount(repeatCount)
        {
        }
        constexpr ~KeyPressedEvent() noexcept = default;

        [[nodiscard]] constexpr Key key_code() const noexcept
        {
            return m_Keycode;
        }

        [[nodiscard]] constexpr int repeat_count() const noexcept
        {
            return m_RepeatCount;
        }

    private:
        Key m_Keycode;
        int m_RepeatCount;
    };

    class KeyReleasedEvent
    {
    public:
        constexpr KeyReleasedEvent(int keycode) noexcept
            : m_Keycode(static_cast<Key>(keycode))
        {
        }
        constexpr ~KeyReleasedEvent() noexcept = default;

        [[nodiscard]] constexpr Key key_code() const noexcept
        {
            return m_Keycode;
        }

    private:
        Key m_Keycode;
    };

    class KeyTypedEvent
    {
    public:
        constexpr KeyTypedEvent(unsigned int keycode) noexcept
            : m_KeyCode(keycode)
        {
        }
        constexpr ~KeyTypedEvent() noexcept = default;

        [[nodiscard]] constexpr unsigned int key_code() const noexcept
        {
            return m_KeyCode;
        }

    private:
        unsigned int m_KeyCode;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Mouse events
    ////////////////////////////////////////////////////////////////////////////////////
    class MouseMovedEvent
    {
    public:
        constexpr MouseMovedEvent(float x, float y) noexcept
            : m_MouseX(x), m_MouseY(y)
        {
        }
        constexpr ~MouseMovedEvent() noexcept = default;

        [[nodiscard]] constexpr float x() const noexcept
        {
            return m_MouseX;
        }

        [[nodiscard]] constexpr float y() const noexcept
        {
            return m_MouseY;
        }

    private:
        float m_MouseX;
        float m_MouseY;
    };

    class MouseScrolledEvent
    {
    public:
        constexpr MouseScrolledEvent(float xOffset, float yOffset) noexcept
            : m_XOffset(xOffset), m_YOffset(yOffset)
        {
        }
        constexpr ~MouseScrolledEvent() noexcept = default;

        [[nodiscard]] constexpr float x_offset() const noexcept
        {
            return m_XOffset;
        }

        [[nodiscard]] constexpr float y_offset() const noexcept
        {
            return m_YOffset;
        }

    private:
        float m_XOffset;
        float m_YOffset;
    };

    class MouseButtonPressedEvent
    {
    public:
        constexpr MouseButtonPressedEvent(int button) noexcept
            : m_Button(static_cast<MouseButton>(button))
        {
        }
        constexpr ~MouseButtonPressedEvent() noexcept = default;

        [[nodiscard]] constexpr MouseButton button_code() const noexcept
        {
            return m_Button;
        }

    private:
        MouseButton m_Button;
    };

    class MouseButtonReleasedEvent
    {
    public:
        constexpr MouseButtonReleasedEvent(int button) noexcept
            : m_Button(static_cast<MouseButton>(button))
        {
        }
        constexpr ~MouseButtonReleasedEvent() noexcept = default;

        [[nodiscard]] constexpr MouseButton button_code() const noexcept
        {
            return m_Button;
        }

    private:
        MouseButton m_Button;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Event
    ////////////////////////////////////////////////////////////////////////////////////
    using DesktopEvent = std::variant<DesktopWindowResizeEvent, DesktopWindowCloseEvent, KeyPressedEvent, KeyReleasedEvent,
        KeyTypedEvent, MouseMovedEvent, MouseScrolledEvent, MouseButtonPressedEvent, MouseButtonReleasedEvent>;

}
