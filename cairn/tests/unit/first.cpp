#include <catch2/catch_test_macros.hpp>

TEST_CASE("first", "[first category]")
{
    REQUIRE(1 == 1);
    CHECK(1 + 1 == 1 + 1);
}
