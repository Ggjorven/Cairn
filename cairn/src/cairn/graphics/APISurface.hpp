#pragma once

#include "cairn/window/Window.hpp"

#include "cairn/graphics/APIException.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_DERIVE_EXCEPTION(APISurfaceIncompatibleException, APIException);

    ////////////////////////////////////////////////////////////////////////////////////
    // APISurface
    ////////////////////////////////////////////////////////////////////////////////////
    class APISurface
    {
    public:
        explicit APISurface() noexcept = default;
        virtual ~APISurface() noexcept = default;

        virtual void release() noexcept = 0;
        /*
         * @brief Create a new surface based on the (new) window.
         *
         * @throws APIOperationFailed When an API operation fails.
         * @throws APISurfaceIncompatibleException When the instance wasn't created with APIInstanceMode::Windowed.
         */
        virtual void reattach(Window& window) = 0;
    };

}
