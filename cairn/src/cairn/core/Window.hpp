#pragma once

#include <string>
#include <cstdint>

#include "cairn/core/Result.hpp"
#include "cairn/core/Error.hpp"

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_ERROR(WindowPlatformInitError);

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
        static Result<Window, Error> create(const WindowSpecification& specs) noexcept;
        ~Window() noexcept;

        // Copy
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

    private:
        // Constructor
        Window(const WindowSpecification& specs, void* window);

    private:
        const WindowSpecification m_Specification;

        void* m_Window;
    };

}
