#include "cairn/window/Monitor.hpp"
#include <exception>

#include <cairn/core/Logger.hpp>
#include <cairn/window/Window.hpp>

using namespace cairn;

int main()
{
    // Logger
    ConsoleSink console(LogLevel::Trace);
    Logger::init({&console});

    try
    {
        auto monitors = MonitorSpecification::get_all_monitors();

        Window window = Window(WindowSpecification()
                .set_title("Test window")
                .set_size(1280, 720)
                .set_flags(WindowFlags::Default)
                .set_event_callback(
                    [&](Event e)
                    {
                        EventHandler handler(e);
                        handler.handle<WindowResizeEvent>(
                            [](WindowResizeEvent& wre)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Graphics, "Resizing window to {{ Width: {0}, Height: {1} }}",
                                    wre.width(), wre.height());
                                return true;
                            });
                        handler.handle<WindowCloseEvent>(
                            [&](WindowCloseEvent&)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Graphics, "Closing window...");
                                window.force_close();
                                return true;
                            });
                    }));

        Window window2 = Window(WindowSpecification()
                .set_title("Test window")
                .set_size(1280, 720)
                .set_flags(WindowFlags::Visible | WindowFlags::Resizable | WindowFlags::Focused | WindowFlags::FocusOnShow |
                           WindowFlags::TransparentFramebuffer)
                .set_event_callback(
                    [&](Event e)
                    {
                        EventHandler handler(e);
                        handler.handle<WindowResizeEvent>(
                            [](WindowResizeEvent& wre)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Graphics, "Resizing window to {{ Width: {0}, Height: {1} }}",
                                    wre.width(), wre.height());
                                return true;
                            });
                        handler.handle<WindowCloseEvent>(
                            [&](WindowCloseEvent&)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Graphics, "Closing window...");
                                window2.force_close();
                                return true;
                            });
                    }));

        CAIRN_LOG_TRACE(LogSystem::Core, "window is transparent: {}", window2.has_transparent_framebuffer());

        while (window.is_open() || window2.is_open())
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
