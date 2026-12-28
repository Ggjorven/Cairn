#pragma once

#include <variant>
#include <type_traits>

#include "cairn/utils/Concepts.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // EventHandler
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename EventVariant>
    class EventHandler
    {
    public:
        explicit EventHandler(EventVariant& ev)
            : m_Event(ev)
        {
        }

        template<typename TEvent, typename F>
        bool handle(const F& func)
            requires(
                InVariant<TEvent, EventVariant> && std::is_same_v<std::invoke_result_t<F, std::remove_cvref_t<TEvent>&>, bool>)
        {
            using TClean = std::remove_cvref_t<TEvent>;

            if (std::holds_alternative<TClean>(m_Event))
            {
                func(std::get<TClean>(m_Event));
                return true;
            }

            return false;
        }

    private:
        EventVariant& m_Event;
    };

}
