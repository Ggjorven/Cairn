#pragma once

#include "cairn/core/Exception.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(PlatformInitException);

    ////////////////////////////////////////////////////////////////////////////////////
    // Platform
    ////////////////////////////////////////////////////////////////////////////////////
    class Platform
    {
    public:
        Platform() noexcept = default;
        virtual ~Platform() noexcept = default;

        /**
         * @brief Poll all platform events.
         *
         * @warning Must be called from the main thread.
         */
        virtual void poll_events() const noexcept = 0;
        /**
         * @brief Poll all platform events.
         *
         * @warning Must be called from the main thread.
         */
        virtual void wait_events() const noexcept = 0;
    };

}
