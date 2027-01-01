#pragma once

#include "cairn/graphics/APIException.hpp"

#include <cstdint>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_DERIVE_EXCEPTION(APIVersionUnsupportedException, APIException);
    CAIRN_DERIVE_EXCEPTION(APIInstanceFeatureUnavailableException, APIException);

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
        virtual ~APIInstance() noexcept = default;
    };

}
