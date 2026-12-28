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

    // template<typename T = float>
    // using Vec2 = typename detail::Vec2<T>::Type;
    // template<typename T = float>
    // using Vec3 = typename detail::Vec3<T>::Type;
    // template<typename T = float>
    // using Vec4 = typename detail::Vec4<T>::Type;

}

#include "cairn/maths/Vectors.inl"
