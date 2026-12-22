#pragma once

#include <vector>
#include <format>
#include <cstdint>
#include <string_view>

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
        ISink() = default;
        virtual ~ISink() = default;

        // Methods
        virtual void write(LogLevel level, std::string_view content) = 0;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // ConsoleSink
    ////////////////////////////////////////////////////////////////////////////////////
    class ConsoleSink : public ISink
    {
    public:
        // Constructor & Destructor
        ConsoleSink(LogLevel filter = LogLevel::Info);
        ~ConsoleSink() = default;

        // Methods
        void write(LogLevel level, std::string_view content) override;

    private:
        LogLevel m_Filter;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Logger
    ////////////////////////////////////////////////////////////////////////////////////
    class Logger
    {
    public:
        // Constructor & Destructor
        Logger(std::vector<ISink*> sinks);
        ~Logger() = default;

        // Methods
        template<typename... TArgs>
        void trace(std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            log(LogLevel::Trace, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        void info(std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            log(LogLevel::Info, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        void warn(std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            log(LogLevel::Warning, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        void error(std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            log(LogLevel::Error, fmt, std::forward<TArgs>(args)...);
        }

        template<typename... TArgs>
        void fatal(std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            log(LogLevel::Fatal, fmt, std::forward<TArgs>(args)...);
        }

    private:
        // Private methods
        template<typename... TArgs>
        void log(LogLevel level, std::format_string<TArgs...> fmt, TArgs&&... args)
        {
            std::string line = std::format(fmt, std::forward<TArgs>(args)...);
            for (ISink* sink : m_Sinks)
            {
                sink->write(level, line);
            }
        }

    private:
        std::vector<ISink*> m_Sinks;
    };

}
