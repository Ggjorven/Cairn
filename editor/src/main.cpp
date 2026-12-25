#include <cairn/core/Window.hpp>
#include <cairn/core/Logger.hpp>

using namespace cairn;
using namespace cairn::core;

int main()
{
    try
    {
        // Logger
        ConsoleSink console(LogLevel::Trace);
        std::vector<ISink*> sinks = {&console};
        Logger::init(sinks);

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
        ExceptionHandler handler(ex);
        handler.handle<WindowPlatformInitException>(
            [](WindowPlatformInitException& wex)
            {
                CAIRN_LOG_TRACE("Window platform init exception: {}", wex.debug_error());
                return true;
            });

        CAIRN_LOG_TRACE("{0}", ex.debug_error());
        return 1;
    }
}
