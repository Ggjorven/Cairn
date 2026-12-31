#include "Logger.hpp"

#include <print>
#include <chrono>
#include <sstream>
#include <iomanip>

namespace
{

    inline constexpr const std::string_view g_ResetColours = "\033[0m";

    constexpr std::string_view logsystem_to_tag(cairn::LogSystem system) noexcept
    {
        switch (system)
        {
        case cairn::LogSystem::Core:
            return "CORE";
        case cairn::LogSystem::Client:
            return "CLIENT";
        case cairn::LogSystem::Platform:
            return "PLATFORM";
        case cairn::LogSystem::Graphics:
            return "GRAPHICS";
        case cairn::LogSystem::Renderer:
            return "RENDERER";
        }

        CAIRN_UNREACHABLE();
        return "UNREACHABLE";
    }

    constexpr std::string_view loglevel_to_tag(cairn::LogLevel level) noexcept
    {
        switch (level)
        {
        case cairn::LogLevel::Trace:
            return "TRACE";
        case cairn::LogLevel::Info:
            return "INFO";
        case cairn::LogLevel::Warning:
            return "WARN";
        case cairn::LogLevel::Error:
            return "ERROR";
        case cairn::LogLevel::Fatal:
            return "FATAL";
        }

        CAIRN_UNREACHABLE();
        return "UNREACHABLE";
    }

    constexpr std::string_view loglevel_to_colour(cairn::LogLevel level) noexcept
    {
        switch (level)
        {
        case cairn::LogLevel::Trace:
            return "\033[37m";
        case cairn::LogLevel::Info:
            return "\033[32m";
        case cairn::LogLevel::Warning:
            return "\033[33m";
        case cairn::LogLevel::Error:
            return "\033[31m";
        case cairn::LogLevel::Fatal:
            return "\033[101m\033[90m";
        }

        CAIRN_UNREACHABLE();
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

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // ConsoleSink
    ////////////////////////////////////////////////////////////////////////////////////
    ConsoleSink::ConsoleSink(LogLevel filter) noexcept
        : m_Filter(filter)
    {
    }

    void ConsoleSink::write(LogSystem system, LogLevel level, std::string_view content) const noexcept
    {
        if (level >= m_Filter)
        {
            std::println("{0}[{1}] [{2}] [{3}]: {4}{5}", loglevel_to_colour(level), time_to_string(), logsystem_to_tag(system),
                loglevel_to_tag(level), content, g_ResetColours);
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
