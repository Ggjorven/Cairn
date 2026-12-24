#pragma once

#include <vector>
#include <format>
#include <cstdint>
#include <string_view>

#include <cairn/core/Core.hpp>

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // LogLevel
    ////////////////////////////////////////////////////////////////////////////////////
    enum class LogLevel : uint8_t
    {
        Trace = 0,
        Info,
        Warning,
        Error,
        Fatal,
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // ISink
    ////////////////////////////////////////////////////////////////////////////////////
    class ISink
    {
    public:
        // Constructor & Destructor
        ISink() noexcept = default;
        virtual ~ISink() noexcept = default;

        // Methods
        virtual void write(LogLevel level, std::string_view content) noexcept = 0;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // ConsoleSink
    ////////////////////////////////////////////////////////////////////////////////////
    class ConsoleSink final : public ISink
    {
    public:
        // Constructor & Destructor
        explicit ConsoleSink(LogLevel filter = LogLevel::Info) noexcept;
        ~ConsoleSink() noexcept = default;

        // Methods
        void write(LogLevel level, std::string_view content) noexcept override;

    private:
        const LogLevel m_Filter;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Logger
    ////////////////////////////////////////////////////////////////////////////////////
    class Logger
    {
    public:
        // Static methods
        static void init(std::vector<ISink*> sinks) noexcept;

        // Static methods
        template<typename... TArgs>
        static void trace(std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log(LogLevel::Trace, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void info(std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log(LogLevel::Info, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void warn(std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log(LogLevel::Warning, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void error(std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log(LogLevel::Error, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void fatal(std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log(LogLevel::Fatal, fmt, std::forward<TArgs>(args)...);
        }

    private:
        // Private methods
        template<typename... TArgs>
        static void log(LogLevel level, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            std::string line = std::format(fmt, std::forward<TArgs>(args)...);
            for (ISink* sink : s_Sinks)
            {
                sink->write(level, line);
            }
        }

    private:
        static std::vector<ISink*> s_Sinks;
    };

}

////////////////////////////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////////////////////////////
#ifdef CAIRN_CONFIG_DEBUG
    #define CAIRN_LOG_TRACE(fmt, ...) ::cairn::core::Logger::trace(fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT
    #define CAIRN_LOG_INFO(fmt, ...) ::cairn::core::Logger::info(fmt __VA_OPT__(, ) __VA_ARGS__)   // NOLINT
    #define CAIRN_LOG_WARN(fmt, ...) ::cairn::core::Logger::warn(fmt __VA_OPT__(, ) __VA_ARGS__)   // NOLINT
    #define CAIRN_LOG_ERROR(fmt, ...) ::cairn::core::Logger::error(fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT
    #define CAIRN_LOG_FATAL(fmt, ...) ::cairn::core::Logger::fatal(fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT

    #ifndef CAIRN_ASSERT
        #define CAIRN_ASSERT(x, fmt, ...)                                                                                        \
            do                                                                                                                   \
            {                                                                                                                    \
                if (!(x))                                                                                                        \
                {                                                                                                                \
                    CAIRN_LOG_FATAL("assert: {0}, failed.\n  message: {1}.\n  location: {2}:{3}\n  function: {4}", #x,           \
                        std::format(fmt __VA_OPT__(, ) __VA_ARGS__), __FILE__, __LINE__, __func__);                              \
                    CAIRN_ABORT();                                                                                               \
                }                                                                                                                \
            }                                                                                                                    \
            while (false)
    #endif

    #define CAIRN_VERIFY(x, fmt, ...)                                                                                            \
        do                                                                                                                       \
        {                                                                                                                        \
            if (!(x))                                                                                                            \
            {                                                                                                                    \
                CAIRN_LOG_FATAL("verify: {0}, failed.\n  message: {1}.\n  location: {2}:{3}\n  function: {4}", #x,               \
                    std::format(fmt __VA_OPT__(, ) __VA_ARGS__), __FILE__, __LINE__, __func__);                                  \
            }                                                                                                                    \
        }                                                                                                                        \
        while (false)

    #define CAIRN_UNREACHABLE() CAIRN_ASSERT(false, "Unreachable code reached.") // NOLINT

#else
    #define CAIRN_LOG_TRACE(fmt, ...)
    #define CAIRN_LOG_INFO(fmt, ...)
    #define CAIRN_LOG_WARN(fmt, ...)
    #define CAIRN_LOG_ERROR(fmt, ...)
    #define CAIRN_LOG_FATAL(fmt, ...)

    #define CAIRN_ASSERT(x, fmt, ...)
    #define CAIRN_VERIFY(x, fmt, ...)
    #define CAIRN_UNREACHABLE()
#endif
