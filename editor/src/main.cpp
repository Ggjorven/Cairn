#include <cairn/core/Logger.hpp>

using namespace cairn;

int main()
{
    core::Logger logger({new cairn::core::ConsoleSink(cairn::core::LogLevel::Trace)});

    logger.trace("hello");
    logger.info("hello");
    logger.warn("hello");
    logger.error("hello");
    logger.fatal("hello");
    return 0;
}
