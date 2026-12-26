#pragma once

#include <variant>
#include <concepts>

namespace cairn
{

    template<typename T, typename Variant>
    concept InVariant = []<typename... Alternatives>(std::variant<Alternatives...>*)
    { return (std::same_as<T, Alternatives> || ...); }(static_cast<Variant*>(nullptr));

}
