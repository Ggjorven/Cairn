#pragma once

#include "cairn/maths/Vectors.hpp"

namespace cairn
{

    template<typename T>
    inline Vec2<T>::Vec2(T x, T y) noexcept
        : m_Data(x, y)
    {
    }

}
