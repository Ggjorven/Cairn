#include <exception>

#include <cairn/core/Logger.hpp>
#include <cairn/window/Window.hpp>

using namespace cairn;

int main()
{
    // Logger
    ConsoleSink console(LogLevel::Trace);
    std::vector<ISink*> sinks = {&console};
    Logger::init(sinks);

    try
    {
        Window window =
            Window(WindowSpecification().set_title("Test window").set_size(1280, 720).set_flags(WindowFlags::Default));

        while (window.is_open())
        {
            Window::poll_events();
        }

        return 0;
    }
    catch (const Exception& ex)
    {
        CAIRN_LOG_FATAL(LogSystem::Core, "unhandled exception: {0}", ex.debug_error());
        return 1;
    }
    catch (const std::exception& ex)
    {
        CAIRN_LOG_FATAL(LogSystem::Core, "unhandled std exception: {0}", ex.what());
        return 2;
    }
}
