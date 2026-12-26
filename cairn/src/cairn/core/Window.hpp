#pragma once

#include <string>
#include <cstdint>

#include "cairn/core/Exception.hpp"

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(WindowInvalidSpecificationException);
    CAIRN_EXCEPTION(WindowPlatformInitException);

    ////////////////////////////////////////////////////////////////////////////////////
    // WindowSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    enum class WindowFlags : uint8_t
    {
        None = 0,
    };

    struct WindowSpecification
    {
    public:
        std::string Title;
        uint32_t Width = 0;
        uint32_t Height = 0;

    public:
        // clang-format off
        WindowSpecification& set_title(const std::string& title) { Title = title; return *this; }
        WindowSpecification& set_width(uint32_t width) { Width = width; return *this; }
        WindowSpecification& set_height(uint32_t height) { Height = height; return *this; }
        WindowSpecification& set_size(uint32_t width, uint32_t height) { Width = width; Height = height; return *this; }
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
        Window(const WindowSpecification& specs);
        ~Window() noexcept;

        // Copy
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

    private:
        WindowSpecification m_Specification;

        void* m_Window = nullptr;
    };

}
