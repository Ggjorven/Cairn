#pragma once

#include <string>
#include <cstdint>
#include <functional>

#include "cairn/core/Core.hpp"
#include "cairn/core/Exception.hpp"
#include "cairn/window/Monitor.hpp"
#include "cairn/window/Events.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(WindowInvalidSpecificationException);
    CAIRN_EXCEPTION(WindowPlatformInitException);
    CAIRN_EXCEPTION(WindowCreateException);

    ////////////////////////////////////////////////////////////////////////////////////
    // WindowSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    enum class WindowFlags : uint16_t
    {
        None = 0,

        Resizable = BIT(0),
        Decorated = BIT(1),
        Visible = BIT(2),
        Maximized = BIT(3),
        AlwaysOnTop = BIT(4),
        TransparentFramebuffer = BIT(5), // NOTE: This is not supported on all platforms and can be checked with
                                         // has_transparent_framebuffer()
        Focused = BIT(6),
        FocusOnShow = BIT(7),
        CenterCursor = BIT(8),

        Default = Resizable | Decorated | Visible | Focused | FocusOnShow,
    };
    EC_DEFINE_BITWISE(WindowFlags);

    struct WindowSpecification
    {
    public:
        using EventCallbackFn = std::function<void(Event e)>;

    public:
        std::string Title;
        uint32_t Width = 0;
        uint32_t Height = 0;

        WindowFlags Flags = WindowFlags::None;

        Monitor* FullscreenDisplay =
            nullptr; // NOTE: When this is set to a display it creates a fullscreen window on that display

        EventCallbackFn EventCallback = nullptr;

    public:
        // clang-format off
        WindowSpecification& set_title(const std::string& title) { Title = title; return *this; }
        WindowSpecification& set_width(uint32_t width) { Width = width; return *this; }
        WindowSpecification& set_height(uint32_t height) { Height = height; return *this; }
        WindowSpecification& set_size(uint32_t width, uint32_t height) { Width = width; Height = height; return *this; }
        WindowSpecification& set_flags(WindowFlags flags) { Flags = flags; return *this; }
        WindowSpecification& add_flags(WindowFlags flags) { Flags |= flags; return *this; }
        WindowSpecification& set_fullscreen_display(Monitor* display) { FullscreenDisplay = display; return *this; }
        WindowSpecification& set_event_callback(EventCallbackFn callback) { EventCallback = std::move(callback); return *this; }
        // clang-format on
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Window
    ////////////////////////////////////////////////////////////////////////////////////
    class Window
    {
    public:
        /**
         * @throws WindowInvalidSpecificationException if specification is invalid.
         * @throws WindowPlatformInitException if unable to initialize windowing platform.
         */
        explicit Window(const WindowSpecification& specs);
        ~Window() noexcept;

        /**
         * @brief Polls window events for all windows.
         *
         * @warning Must be called from the main thread.
         */
        static void poll_events() noexcept;

        /**
         * @brief Sets the close flag for the window.
         *
         * This function doesn't actually close or destroy the window.
         * It just sets the close flag which causes is_open() to return false.
         */
        void close() noexcept;
        /**
         * @brief Force closes the window.
         *
         * This function set the window close flag, but also immediately destroys the window.
         */
        void force_close() noexcept;

        [[nodiscard]] bool is_open() const noexcept;
        /**
         * @brief Checks if the window's framebuffer is actually transparent.
         *
         * This is a function because not all systems
         */
        [[nodiscard]] bool has_transparent_framebuffer() const noexcept;

    private:
        WindowSpecification m_Specification;

        void* m_Window = nullptr;
        bool m_Open = true;
    };

}
