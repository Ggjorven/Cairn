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
        uint32_t Width = 0;
        uint32_t Height = 0;
        std::string Title;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Window
    ////////////////////////////////////////////////////////////////////////////////////
    class Window
    {
    public:
        // Constructor & Destructor
        Window(const WindowSpecification& specs);
        ~Window() noexcept;

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

    private:
        const WindowSpecification m_Specification;

        void* m_Window = nullptr;
    };

}
