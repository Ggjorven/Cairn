#pragma once

#include <glm/glm.hpp>

namespace cairn::detail
{

    // clang-format off
    ////////////////////////////////////////////////////////////////////////////////////
    // Vec2
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    struct Vec2;

    template<> struct Vec2<bool>            { using Type = glm::bvec2; };
    template<> struct Vec2<int>             { using Type = glm::ivec2; };
    template<> struct Vec2<unsigned int>    { using Type = glm::uvec2; };
    template<> struct Vec2<float>           { using Type = glm::vec2; };
    template<> struct Vec2<double>          { using Type = glm::dvec2; };

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec3
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    struct Vec3;

    template<> struct Vec3<bool>            { using Type = glm::bvec3; };
    template<> struct Vec3<int>             { using Type = glm::ivec3; };
    template<> struct Vec3<unsigned int>    { using Type = glm::uvec3; };
    template<> struct Vec3<float>           { using Type = glm::vec3; };
    template<> struct Vec3<double>          { using Type = glm::dvec3; };

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec4
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T>
    struct Vec4;

    template<> struct Vec4<bool>            { using Type = glm::bvec4; };
    template<> struct Vec4<int>             { using Type = glm::ivec4; };
    template<> struct Vec4<unsigned int>    { using Type = glm::uvec4; };
    template<> struct Vec4<float>           { using Type = glm::vec4; };
    template<> struct Vec4<double>          { using Type = glm::dvec4; };
    // clang-format on

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Vec2
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = float>
    class Vec2
    {
    public:
        Vec2() noexcept = default;
        Vec2(T x, T y) noexcept;
        ~Vec2() noexcept = default;

        T x() const noexcept;
        T y() const noexcept;

        void set_x(T x) noexcept;
        void set_y(T y) noexcept;

    private:
        detail::Vec2<T>::Type m_Data;
    };

    // template<typename T = float>
    // using Vec2 = typename detail::Vec2<T>::Type;
    // template<typename T = float>
    // using Vec3 = typename detail::Vec3<T>::Type;
    // template<typename T = float>
    // using Vec4 = typename detail::Vec4<T>::Type;

}

#include "cairn/maths/Vectors.inl"
