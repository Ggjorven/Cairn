#include <iostream>

#include <cairn/core/Logger.hpp>

int main()
{
    cairn::core::Logger logger({new cairn::core::ConsoleSink(cairn::core::LogLevel::Trace)});

    logger.log(cairn::core::LogLevel::Trace, "hello");
    logger.log(cairn::core::LogLevel::Info, "hello");
    logger.log(cairn::core::LogLevel::Warning, "hello");
    logger.log(cairn::core::LogLevel::Error, "hello");
    logger.log(cairn::core::LogLevel::Fatal, "hello");
    return 0;
}
