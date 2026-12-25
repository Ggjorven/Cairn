#include <cairn/core/Window.hpp>
#include <cairn/core/Logger.hpp>

using namespace cairn;
using namespace cairn::core;

int main()
{
    // Logger
    ConsoleSink console(LogLevel::Trace);
    std::vector<ISink*> sinks = {&console};
    Logger::init(sinks);

    try
    {
        // Window
        Window window = Window(WindowSpecification{
            .Title = "Test window",
            .Width = 1280, // NOLINT
            .Height = 720, // NOLINT
        });

        return 0;
    }
    catch (Exception& ex)
    {
        CAIRN_LOG_FATAL("unhandled exception: {0}", ex.debug_error());
        return 1;
    }
}
