#pragma once

#include "cairn/platform/Platform.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // DesktopPlatform
    ////////////////////////////////////////////////////////////////////////////////////
    class DesktopPlatform : public Platform
    {
    public:
        /**
         * @throws PlatformInitException if unable to initialize the platform.
         */
        explicit DesktopPlatform();
        ~DesktopPlatform() noexcept;

        void poll_events() const noexcept override;
        void wait_events() const noexcept override;
    };

}
