#include <variant>

#include <catch2/catch_test_macros.hpp>

#include "cairn/window/Events.hpp"

namespace
{
    struct KeyEvent
    {
    public:
        int Key;
    };

    struct CloseEvent
    {
    };

    using Event = std::variant<KeyEvent, CloseEvent>;

    static_assert(cairn::InVariant<KeyEvent, Event>);
    static_assert(!cairn::InVariant<int, Event>);
}

TEST_CASE("EventHandler invokes the matching handler", "[Events]")
{
    Event event = KeyEvent(1);
    cairn::EventHandler handler(event);

    const bool handled = handler.handle<KeyEvent>(
        [](KeyEvent& key)
        {
            key.Key = 2;
            return false;
        });

    CHECK(handled);
    CHECK(std::get<KeyEvent>(event).Key == 2);
}

TEST_CASE("EventHandler skips a different event type", "[Events]")
{
    Event event = CloseEvent();
    cairn::EventHandler handler(event);
    bool called = false;

    const bool handled = handler.handle<KeyEvent>(
        [&called](KeyEvent&)
        {
            called = true;
            return true;
        });

    CHECK_FALSE(handled);
    CHECK_FALSE(called);
}
