#pragma once

////////////////////////////////////////////////////////////////////////////////////
// Debug-break macro
////////////////////////////////////////////////////////////////////////////////////
#if defined(CAIRN_PLATFORM_WINDOWS)
    #include <intrin.h>
    #define CAIRN_DEBUG_BREAK() __debugbreak() // NOLINT
#elif defined(CAIRN_PLATFORM_LINUX) || defined(CAIRN_PLATFORM_APPLE)
    #include <csignal>
    #define CAIRN_DEBUG_BREAK() (void)std::raise(SIGTRAP) // NOLINT
#else
    #include <cstdlib>
    #define CAIRN_DEBUG_BREAK() std::abort() // NOLINT
#endif

// Alias for Debug-break
#define CAIRN_ABORT() CAIRN_DEBUG_BREAK() // NOLINT

////////////////////////////////////////////////////////////////////////////////////
// Bitwise macros
////////////////////////////////////////////////////////////////////////////////////
#define BIT(x) (1 << x) // NOLINT

// NOTE: Enum class bitwise operators
#define EC_DEFINE_BITWISE(TEnum)                                                                                                 \
    constexpr auto operator&(TEnum lhs, TEnum rhs) noexcept                                                                      \
    {                                                                                                                            \
        using U = std::underlying_type_t<TEnum>;                                                                                 \
        return static_cast<TEnum>((static_cast<U>(lhs) & static_cast<U>(rhs)));                                                  \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr auto operator|(TEnum lhs, TEnum rhs) noexcept                                                                      \
    {                                                                                                                            \
        using U = std::underlying_type_t<TEnum>;                                                                                 \
        return static_cast<TEnum>((static_cast<U>(lhs) | static_cast<U>(rhs)));                                                  \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr auto operator^(TEnum lhs, TEnum rhs) noexcept                                                                      \
    {                                                                                                                            \
        using U = std::underlying_type_t<TEnum>;                                                                                 \
        return static_cast<TEnum>((static_cast<U>(lhs) ^ static_cast<U>(rhs)));                                                  \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr TEnum operator~(TEnum value) noexcept                                                                              \
    {                                                                                                                            \
        using U = std::underlying_type_t<TEnum>;                                                                                 \
        return TEnum(~static_cast<U>(value));                                                                                    \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr TEnum& operator&=(TEnum& lhs, TEnum rhs) noexcept                                                                  \
    {                                                                                                                            \
        return lhs = (lhs & rhs);                                                                                                \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr TEnum& operator|=(TEnum& lhs, TEnum rhs) noexcept                                                                  \
    {                                                                                                                            \
        return lhs = (lhs | rhs);                                                                                                \
    }                                                                                                                            \
                                                                                                                                 \
    constexpr TEnum& operator^=(TEnum& lhs, TEnum rhs) noexcept                                                                  \
    {                                                                                                                            \
        return lhs = (lhs ^ rhs);                                                                                                \
    }
