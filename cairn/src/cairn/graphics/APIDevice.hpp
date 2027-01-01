#pragma once

#include "cairn/graphics/APIException.hpp"

namespace cairn
{

    class APISurface;

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_DERIVE_EXCEPTION(APIDeviceFeatureUnavailableException, APIException);

    ////////////////////////////////////////////////////////////////////////////////////
    // APIDeviceRequirements
    ////////////////////////////////////////////////////////////////////////////////////
    // NOTE: This will grow as the API evolves
    struct APIDeviceRequirements
    {
    public:
        bool Graphics : 4 = false;
        bool Compute : 4 = false;

        APISurface* PresentationSurface = nullptr;

    public:
        // clang-format off
        constexpr APIDeviceRequirements& require_graphics() noexcept { Graphics = true; return *this; }
        constexpr APIDeviceRequirements& no_graphics() noexcept { Graphics = false; return *this; }
        constexpr APIDeviceRequirements& require_compute() noexcept { Compute = true; return *this; }
        constexpr APIDeviceRequirements& no_compute() noexcept { Compute = false; return *this; }
        constexpr APIDeviceRequirements& set_presentation_surface(APISurface& surface) noexcept { PresentationSurface = &surface; return *this; }
        // clang-format on

        constexpr static APIDeviceRequirements standard(APISurface& surface) noexcept
        {
            return APIDeviceRequirements().require_graphics().no_compute().set_presentation_surface(surface);
        }
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // APIDevice
    ////////////////////////////////////////////////////////////////////////////////////
    class APIDevice
    {
    public:
        explicit APIDevice() noexcept = default;
        virtual ~APIDevice() noexcept = default;
    };

}
