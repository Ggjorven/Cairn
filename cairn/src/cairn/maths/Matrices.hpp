#pragma once

#include <glm/glm.hpp>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Mat3
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Mat3 : public glm::mat<3, 3, T>
    {
    public:
        using Base = glm::mat<3, 3, T>;
        using Base::Base;

    public:
        constexpr Mat3() noexcept = default;
        constexpr ~Mat3() noexcept = default;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Mat4
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Mat4 : public glm::mat<4, 4, T>
    {
    public:
        using Base = glm::mat<4, 4, T>;
        using Base::Base;

    public:
        constexpr Mat4() noexcept = default;
        constexpr ~Mat4() noexcept = default;
    };

}
