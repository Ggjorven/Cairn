#include <catch2/catch_test_macros.hpp>

#include <cairn/core/Exception.hpp>

#include <source_location>
#include <string>

namespace
{
    CAIRN_EXCEPTION(TestException);
    CAIRN_EXCEPTION(OtherException);
    CAIRN_DERIVE_EXCEPTION(DerivedException, TestException);
    CAIRN_DERIVE_EXCEPTION(NestedException, DerivedException);
}

TEST_CASE("Exception formats its message", "[Exceptions]")
{
    TestException exception(std::source_location::current(), "Missing item {}.", 42);

    CHECK(exception.flat_error() == "missing item 42");
    CHECK(exception.error_sentence() == "Missing item 42.");
    CHECK(exception.debug_error().find("Missing item 42.\n  location: ") == 0);
    CHECK(exception.static_type() == std::type_index(typeid(TestException)));
}

TEST_CASE("Exception supplies a message when it is empty", "[Exceptions]")
{
    TestException exception(std::source_location::current(), "");

    CHECK(exception.flat_error() == cairn::Exception::s_EmptyMessage);
    CHECK(exception.error_sentence() == "Developer left error message empty.");
}

TEST_CASE("Derived exceptions preserve their most-derived type", "[Exceptions]")
{
    NestedException exception(std::source_location::current(), "Missing item {}", 42);
    cairn::ExceptionHandler<cairn::Exception> handler(exception);
    bool called = false;

    CHECK(exception.flat_error() == "missing item 42");
    CHECK(exception.static_type() == std::type_index(typeid(NestedException)));
    CHECK_FALSE(handler.handle<DerivedException>([](DerivedException&) { return true; }));
    CHECK(handler.handle<NestedException>(
        [&called](NestedException&)
        {
            called = true;
            return true;
        }));
    CHECK(called);
}

TEST_CASE("ExceptionHandler dispatches only the matching type", "[Exceptions]")
{
    TestException exception(std::source_location::current(), "Error");
    cairn::ExceptionHandler<cairn::Exception> handler(exception);
    bool called = false;

    CHECK_FALSE(handler.handle<OtherException>(
        [&called](OtherException&)
        {
            called = true;
            return true;
        }));
    CHECK_FALSE(called);
    CHECK(handler.handle<TestException>(
        [&called](TestException&)
        {
            called = true;
            return false;
        }));
    CHECK(called);
}

TEST_CASE("Verify macro throws only when its condition fails", "[Exceptions]")
{
    CHECK_NOTHROW([] { CAIRN_VERIFY(true, TestException, "Error"); }());
    CHECK_THROWS_AS([] { CAIRN_VERIFY(false, TestException, "Error {}", 42); }(), TestException);
}
