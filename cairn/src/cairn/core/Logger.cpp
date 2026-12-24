#include "Logger.hpp"

#include <print>
#include <chrono>
#include <sstream>
#include <iomanip>

namespace
{

    inline constexpr const std::string_view g_ResetColours = "\033[0m";

    constexpr std::string_view loglevel_to_tag(cairn::core::LogLevel level) noexcept
    {
        switch (level)
        {
        case cairn::core::LogLevel::Trace:
            return "TRACE";
        case cairn::core::LogLevel::Info:
            return "INFO";
        case cairn::core::LogLevel::Warning:
            return "WARN";
        case cairn::core::LogLevel::Error:
            return "ERROR";
        case cairn::core::LogLevel::Fatal:
            return "FATAL";
        }

        return "UNREACHABLE";
    }

    constexpr std::string_view loglevel_to_colour(cairn::core::LogLevel level) noexcept
    {
        switch (level)
        {
        case cairn::core::LogLevel::Trace:
            return "\033[37m";
        case cairn::core::LogLevel::Info:
            return "\033[32m";
        case cairn::core::LogLevel::Warning:
            return "\033[33m";
        case cairn::core::LogLevel::Error:
            return "\033[31m";
        case cairn::core::LogLevel::Fatal:
            return "\033[101m\033[90m";
        }

        return "UNREACHABLE";
    }

    std::string time_to_string() noexcept
    {
        auto now = std::chrono::system_clock::now();
        std::time_t nowTime = std::chrono::system_clock::to_time_t(now);

        std::ostringstream oss;
        oss << std::put_time(std::localtime(&nowTime), "%H:%M:%S");

        return oss.str();
    }

}

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // ConsoleSink
    ////////////////////////////////////////////////////////////////////////////////////
    ConsoleSink::ConsoleSink(LogLevel filter) noexcept
        : m_Filter(filter)
    {
    }

    void ConsoleSink::write(LogLevel level, std::string_view content) noexcept
    {
        if (level >= m_Filter)
        {
            std::println("{0}[{1}] [{2}]: {3}{4}", loglevel_to_colour(level), time_to_string(), loglevel_to_tag(level), content,
                g_ResetColours);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////
    // Logger
    ////////////////////////////////////////////////////////////////////////////////////
    std::vector<ISink*> Logger::s_Sinks = {};

    void Logger::init(std::vector<ISink*> sinks) noexcept
    {
        s_Sinks = std::move(sinks);
    }

}
