#pragma once

#include <string>

#include "cairn/maths/Vectors.hpp"
#include "cairn/window/platform/desktop/Keycodes.hpp"
#include "cairn/window/platform/desktop/Mousecodes.hpp"

namespace cairn
{

    class DesktopWindow;

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopInput
    ////////////////////////////////////////////////////////////////////////////////////
    class DesktopInput
    {
    public:
        explicit DesktopInput(DesktopWindow& window) noexcept;
        ~DesktopInput() noexcept = default;

        [[nodiscard]] bool is_key_pressed(Key keycode) const noexcept;
        [[nodiscard]] bool is_mouse_pressed(MouseButton button) const noexcept;

        [[nodiscard]] Vec2<double> get_cursor_position() const noexcept;
        void set_cursor_position(Vec2<double> position) const;
        void set_cursor_mode(CursorMode mode) const;

        [[nodiscard]] std::string get_clipboard() const noexcept;
        void set_clipboard(const std::string& input) const noexcept;

    private:
        DesktopWindow& m_Window;
    };

}
