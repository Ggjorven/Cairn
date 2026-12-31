#include <catch2/catch_test_macros.hpp>

#include <cairn/maths/Matrices.hpp>
#include <cairn/maths/Vectors.hpp>

TEST_CASE("Vectors preserve their components", "[Maths]")
{
    const cairn::Vec2<int> vec2(1, 2);
    const cairn::Vec3<int> vec3(1, 2, 3);
    const cairn::Vec4<int> vec4(1, 2, 3, 4);

    CHECK(vec2.x == 1);
    CHECK(vec2.y == 2);
    CHECK(vec3.z == 3);
    CHECK(vec4.w == 4);
}

TEST_CASE("Matrices support diagonal construction", "[Maths]")
{
    const cairn::Mat3<float> mat3(2.0F);
    const cairn::Mat4<float> mat4(3.0F);

    CHECK(mat3[0][0] == 2.0F); // NOLINT
    CHECK(mat3[2][2] == 2.0F); // NOLINT
    CHECK(mat3[0][1] == 0.0F); // NOLINT
    CHECK(mat4[0][0] == 3.0F); // NOLINT
    CHECK(mat4[3][3] == 3.0F); // NOLINT
    CHECK(mat4[0][1] == 0.0F); // NOLINT
}
