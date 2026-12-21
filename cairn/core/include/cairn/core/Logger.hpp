#pragma once

namespace cairn::core
{

    class Logger
    {
    public:
        Logger();
        Logger(const Logger&) = default;
        Logger(Logger&&) = delete;
        Logger& operator=(const Logger&) = default;
        Logger& operator=(Logger&&) = delete;
        ~Logger();
    };

}
