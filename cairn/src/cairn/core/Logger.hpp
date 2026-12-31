#pragma once

#include <vector>
#include <format>
#include <cstdint>
#include <string_view>

#include "cairn/core/Core.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // LogSystem
    ////////////////////////////////////////////////////////////////////////////////////
    enum class LogSystem : uint8_t
    {
        Core = 0,
        Client,

        Platform,
        Graphics,
        Renderer,
    };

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
        ISink() noexcept = default;
        virtual ~ISink() noexcept = default;

        virtual void write(LogSystem system, LogLevel level, std::string_view content) const noexcept = 0;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // ConsoleSink
    ////////////////////////////////////////////////////////////////////////////////////
    class ConsoleSink final : public ISink
    {
    public:
        explicit ConsoleSink(LogLevel filter = LogLevel::Info) noexcept;
        ~ConsoleSink() noexcept = default;

        void write(LogSystem system, LogLevel level, std::string_view content) const noexcept override;

    private:
        const LogLevel m_Filter;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Logger
    ////////////////////////////////////////////////////////////////////////////////////
    class Logger
    {
    public:
        static void init(std::vector<ISink*> sinks) noexcept;

        template<typename... TArgs>
        static void trace(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log<LogLevel::Trace>(system, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void info(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log<LogLevel::Info>(system, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void warn(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log<LogLevel::Warning>(system, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void error(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log<LogLevel::Error>(system, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        static void fatal(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            log<LogLevel::Fatal>(system, fmt, std::forward<TArgs>(args)...);
        }

    private:
        template<LogLevel level, typename... TArgs>
        static void log(LogSystem system, std::format_string<TArgs...> fmt, TArgs&&... args) noexcept
        {
            std::string line = std::format(fmt, std::forward<TArgs>(args)...);
            for (ISink* sink : s_Sinks)
            {
                sink->write(system, level, line);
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
    #define CAIRN_LOG_TRACE(system, fmt, ...) ::cairn::Logger::trace(system, fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT
    #define CAIRN_LOG_INFO(system, fmt, ...) ::cairn::Logger::info(system, fmt __VA_OPT__(, ) __VA_ARGS__)   // NOLINT
    #define CAIRN_LOG_WARN(system, fmt, ...) ::cairn::Logger::warn(system, fmt __VA_OPT__(, ) __VA_ARGS__)   // NOLINT
    #define CAIRN_LOG_ERROR(system, fmt, ...) ::cairn::Logger::error(system, fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT
    #define CAIRN_LOG_FATAL(system, fmt, ...) ::cairn::Logger::fatal(system, fmt __VA_OPT__(, ) __VA_ARGS__) // NOLINT

    #ifndef CAIRN_ASSERT
        #define CAIRN_ASSERT(x, fmt, ...)                                                                                        \
            do                                                                                                                   \
            {                                                                                                                    \
                if (!(x))                                                                                                        \
                {                                                                                                                \
                    CAIRN_LOG_FATAL(::cairn::LogSystem::Core,                                                                    \
                        "assert: {0}, failed.\n  message: {1}\n  location: {2}:{3}\n  function: {4}", #x,                        \
                        std::format(fmt __VA_OPT__(, ) __VA_ARGS__), __FILE__, __LINE__, __func__);                              \
                    CAIRN_ABORT();                                                                                               \
                }                                                                                                                \
            }                                                                                                                    \
            while (false)
    #endif

    #define CAIRN_UNREACHABLE() CAIRN_ASSERT(false, "Unreachable code reached.") // NOLINT

#else
    #define CAIRN_LOG_TRACE(system, fmt, ...)
    #define CAIRN_LOG_INFO(system, fmt, ...)
    #define CAIRN_LOG_WARN(system, fmt, ...)
    #define CAIRN_LOG_ERROR(system, fmt, ...)
    #define CAIRN_LOG_FATAL(system, fmt, ...)

    #define CAIRN_ASSERT(x, fmt, ...)
    #define CAIRN_UNREACHABLE()
#endif
