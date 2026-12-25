#pragma once

#include <string>
#include <cstdint>

#include "cairn/core/Exception.hpp"

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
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
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Window
    ////////////////////////////////////////////////////////////////////////////////////
    class Window
    {
    public:
        // Create & Destructor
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
