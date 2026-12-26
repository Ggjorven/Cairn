#pragma once

////////////////////////////////////////////////////////////////////////////////////
// Compiler
////////////////////////////////////////////////////////////////////////////////////
#if defined(_MSC_VER)
    #define CAIRN_COMPILER_MSVC 1 // NOLINT
#elif defined(__clang__)
    #define CAIRN_COMPILER_CLANG
#elif defined(__GNUC__)
    #define CAIRN_COMPILER_GCC 1 // NOLINT
#else
    #define CAIRN_COMPILER_UNKNOWN 1 // NOLINT
#endif

////////////////////////////////////////////////////////////////////////////////////
// Platform
////////////////////////////////////////////////////////////////////////////////////
#if (defined(_WIN32) || defined(_WIN64)) && (!defined(CAIRN_PLATFORM_WINDOWS) && !defined(CAIRN_PLATFORM_DESKTOP))
    #define CAIRN_PLATFORM_WINDOWS 1 // NOLINT
    #define CAIRN_PLATFORM_DESKTOP 1 // NOLINT
#elif defined(__ANDROID__) && (!defined(CAIRN_PLATFORM_ANDROID) && !defined(CAIRN_PLATFORM_MOBILE))
    #define CAIRN_PLATFORM_ANDROID 1 // NOLINT
    #define CAIRN_PLATFORM_MOBILE 1  // NOLINT
#elif defined(__APPLE__) && ((!defined(CAIRN_PLATFORM_MACOS) || defined(CAIRN_PLATFORM_IOS)) &&                                  \
                                (!defined(CAIRN_PLATFORM_DESKTOP) || !defined(CAIRN_PLATFORM_MOBILE)))
    #include <TargetConditionals.h>
    #if TARGET_OS_IPHONE
        #define CAIRN_PLATFORM_IOS 1    // NOLINT
        #define CAIRN_PLATFORM_MOBILE 1 // NOLINT
    #elif TARGET_OS_MAC
        #define CAIRN_PLATFORM_MACOS 1   // NOLINT
        #define CAIRN_PLATFORM_DESKTOP 1 // NOLINT
    #endif
#elif defined(__linux__) && (!defined(CAIRN_PLATFORM_LINUX) && !defined(CAIRN_PLATFORM_DESKTOP))
    #define CAIRN_PLATFORM_LINUX 1   // NOLINT
    #define CAIRN_PLATFORM_DESKTOP 1 // NOLINT
#endif

#if defined(__ANDROID__) || defined(__linux__) || defined(__APPLE__)
    #define CAIRN_PLATFORM_POSIX 1 // NOLINT
#endif

#if defined(__APPLE__)
    #define CAIRN_PLATFORM_APPLE 1 // NOLINT
#endif

////////////////////////////////////////////////////////////////////////////////////
// Configuration
////////////////////////////////////////////////////////////////////////////////////
#if !defined(CAIRN_CONFIG_DEBUG) && !defined(CAIRN_CONFIG_RELEASE)
    #if defined(NDEBUG)
        #define CAIRN_CONFIG_RELEASE 1 // NOLINT
    #else
        #define CAIRN_CONFIG_DEBUG 1 // NOLINT
    #endif
#endif

////////////////////////////////////////////////////////////////////////////////////
// Debug-break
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
// Helper macros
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
