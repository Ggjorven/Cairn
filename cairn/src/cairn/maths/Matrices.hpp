#pragma once

#include <cstdint>

#include <glm/glm.hpp>

namespace cairn::detail
{

    // clang-format off
    ////////////////////////////////////////////////////////////////////////////////////
    // Mat3
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    struct Mat3;

    template<> struct Mat3<float>           { using Type = glm::mat3; };
    template<> struct Mat3<double>          { using Type = glm::dmat3; };

    ////////////////////////////////////////////////////////////////////////////////////
    // Mat4
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    struct Mat4;

    template<> struct Mat4<int>             { using Type = glm::imat4x4; };
    template<> struct Mat4<unsigned int>    { using Type = glm::umat4x4; };
    template<> struct Mat4<float>           { using Type = glm::mat4; };
    template<> struct Mat4<double>          { using Type = glm::dmat4; };
    // clang-format on

}

namespace cairn
{

    // template<typename T = float>
    // using Mat3 = typename detail::Mat3<T>::Type;
    // template<typename T = float>
    // using Mat4 = typename detail::Mat4<T>::Type;

}
