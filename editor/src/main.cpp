#include <cairn/core/Window.hpp>
#include <cairn/core/Logger.hpp>

using namespace cairn;

int main()
{
    core::ConsoleSink console(core::LogLevel::Trace);
    std::vector<core::ISink*> sinks = {&console};
    core::Logger::init(sinks);

    CAIRN_LOG_TRACE("hello {0}", "world");
    CAIRN_LOG_INFO("hello {0}", "world");
    CAIRN_LOG_WARN("hello {0}", "world");
    CAIRN_LOG_ERROR("hello {0}", "world");
    CAIRN_LOG_FATAL("hello {0}", "world");

    core::Window window(core::WindowSpecification{
        .Title = "Test window",
        .Width = 1280, // NOLINT
        .Height = 720, // NOLINT
    });

    CAIRN_VERIFY(false, "false {0}", false);
    CAIRN_ASSERT(false, "false {0}", false);

    return 0;
}
