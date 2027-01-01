#pragma once

#include <cstdint>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // APIInstanceMode
    ////////////////////////////////////////////////////////////////////////////////////
    enum class APIInstanceMode : uint8_t
    {
        /*
         * @brief For a regular windowed application.
         */
        Windowed = 0,
        /*
         * @brief For an instance which supports headless surfaces.
         */
        Headless,
        /*
         * @brief For just offscreen rendering (no surfaces).
         */
        Offscreen,
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // APIInstance
    ////////////////////////////////////////////////////////////////////////////////////
    class APIInstance
    {
    public:
        explicit APIInstance() noexcept = default;
        ~APIInstance() noexcept = default;
    };

}
