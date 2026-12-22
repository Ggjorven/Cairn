#pragma once

#include <cstdint>
#include <format>
#include <string_view>
#include <vector>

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

        // private:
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
