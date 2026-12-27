#pragma once

#include "cairn/maths/Vectors.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec2
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    inline Vec2<T>::Vec2(T x, T y) noexcept
        : m_Data(x, y)
    {
    }

    template<typename T>
    inline T Vec2<T>::x() const noexcept
    {
        return m_Data.x;
    }

    template<typename T>
    inline T Vec2<T>::y() const noexcept
    {
        return m_Data.y;
    }

    template<typename T>
    inline void Vec2<T>::set_x(T x) noexcept
    {
        m_Data.x = x;
    }

    template<typename T>
    inline void Vec2<T>::set_y(T y) noexcept
    {
        m_Data.y = y;
    }

}
