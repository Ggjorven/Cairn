#pragma once

#include <string>
#include <cstdint>
#include <functional>

#include "cairn/core/Core.hpp"

#include "cairn/window/Window.hpp"
#include "cairn/window/platform/desktop/DesktopInput.hpp"
#include "cairn/window/platform/desktop/DesktopEvents.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanSurface;

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopWindowFlags
    ////////////////////////////////////////////////////////////////////////////////////
    enum class DesktopWindowFlags : uint16_t
    {
        None = 0,

        Resizable = BIT(0),
        Decorated = BIT(1),
        Visible = BIT(2),
        Maximized = BIT(3),
        AlwaysOnTop = BIT(4),
        /*
         * @warning This is not supported on all platforms and can be checked with has_transparent_framebuffer()
         * For example on X11 with a graphics API other than OpenGL:
         * https://github.com/glfw/glfw/issues/1683
         */
        TransparentFramebuffer = BIT(5),
        Focused = BIT(6),
        FocusOnShow = BIT(7),
        CenterCursor = BIT(8),

        Default = Resizable | Decorated | Visible | Focused | FocusOnShow,
    };
    EC_DEFINE_BITWISE(DesktopWindowFlags);

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopWindowSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    struct DesktopWindowSpecification
    {
    public:
        using EventCallbackFn = std::function<void(DesktopEvent e)>;

    public:
        std::string Title;
        uint32_t Width = 0;
        uint32_t Height = 0;
        DesktopWindowFlags Flags = DesktopWindowFlags::None;

        EventCallbackFn EventCallback = nullptr;

    public:
        // clang-format off
        DesktopWindowSpecification& set_title(const std::string& title) noexcept { Title = title; return *this; }
        DesktopWindowSpecification& set_width(uint32_t width) noexcept { Width = width; return *this; }
        DesktopWindowSpecification& set_height(uint32_t height) noexcept { Height = height; return *this; }
        DesktopWindowSpecification& set_size(uint32_t width, uint32_t height) noexcept { Width = width; Height = height; return *this; }
        DesktopWindowSpecification& set_flags(DesktopWindowFlags flags) noexcept { Flags = flags; return *this; }
        DesktopWindowSpecification& add_flags(DesktopWindowFlags flags) noexcept { Flags |= flags; return *this; }
        DesktopWindowSpecification& set_event_callback(EventCallbackFn callback) noexcept { EventCallback = std::move(callback); return *this; }
        // clang-format on
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopWindow
    ////////////////////////////////////////////////////////////////////////////////////
    class DesktopWindow : public Window
    {
    public:
        /*
         * @throws WindowInvalidSpecificationException if specification is invalid.
         * @throws WindowPlatformNotInitializedException if DesktopPlatform was not created/initialized beforehand.
         * @throws WindowCreateException if the platform fails to create the window according to the required specifications.
         *
         * @warning DesktopPlatform must have been initialized beforehand.
         */
        explicit DesktopWindow(const DesktopWindowSpecification& specs);
        ~DesktopWindow() noexcept;

        /*
         * @brief Sets the close flag for the window.
         *
         * This function doesn't actually close or destroy the window.
         * It just sets the close flag which causes is_open() to return false.
         */
        void close() noexcept;
        /*
         * @brief Force closes the window.
         *
         * This function set the window close flag, but also immediately destroys the window.
         */
        void force_close() noexcept;

        [[nodiscard]] bool is_open() const noexcept;
        /*
         * @brief Checks if the window's framebuffer is actually transparent.
         *
         * This is a function because not all systems
         */
        [[nodiscard]] bool has_transparent_framebuffer() const noexcept;

        /*
         * @brief Checks if the window's framebuffer is actually transparent.
         */
        [[nodiscard]] const DesktopInput& get_input() const noexcept;

        /*
         * @throws APIOperationFailedException When a vulkan command returns anything but VK_SUCCESS.
         *
         * @warning This is an internal method.
         */
        [[nodiscard]] VkSurfaceKHR create_vk_surface(VkInstance instance) const;

    private:
        DesktopWindowSpecification m_Specification;
        void* m_Window = nullptr;
        bool m_Open = true;

        DesktopInput m_Input;

        friend class DesktopInput;
        friend class VulkanSurface;
    };

}
