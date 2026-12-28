#pragma once

#include <glm/glm.hpp>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec2
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Vec2 : public glm::vec<2, T>
    {
    public:
        using Base = glm::vec<2, T>;
        using Base::Base;

    public:
        constexpr Vec2() noexcept = default;
        constexpr Vec2(T x, T y) noexcept
            : Base(x, y)
        {
        }
        constexpr ~Vec2() noexcept = default;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec3
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Vec3 : public glm::vec<3, T>
    {
    public:
        using Base = glm::vec<3, T>;
        using Base::Base;

    public:
        constexpr Vec3() noexcept = default;
        constexpr Vec3(T x, T y, T z) noexcept
            : Base(x, y, z)
        {
        }
        constexpr ~Vec3() noexcept = default;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec4
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Vec4 : public glm::vec<4, T>
    {
    public:
        using Base = glm::vec<4, T>;
        using Base::Base;

    public:
        constexpr Vec4() noexcept = default;
        constexpr Vec4(T x, T y, T z, T w) noexcept
            : Base(x, y, z, w)
        {
        }
        constexpr ~Vec4() noexcept = default;
    };

}
