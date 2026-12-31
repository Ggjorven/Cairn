#include <exception>

#include <cairn/core/Logger.hpp>

#include <cairn/platform/desktop/DesktopPlatform.hpp>

#include <cairn/window/Events.hpp>
#include <cairn/window/platform/desktop/DesktopWindow.hpp>

#include <cairn/graphics/api/vulkan/VulkanInstance.hpp>
#include <cairn/graphics/api/vulkan/VulkanSurface.hpp>

using namespace cairn;

int main()
{
    // Logger
    ConsoleSink console(LogLevel::Trace);
    Logger::init({&console});

    try
    {
        DesktopPlatform platform;
        DesktopWindow window = DesktopWindow(DesktopWindowSpecification()
                .set_title("Test window")
                .set_size(1280, 720)
                .set_flags(DesktopWindowFlags::Default)
                .set_event_callback(
                    [&](DesktopEvent e)
                    {
                        EventHandler handler(e);
                        handler.handle<DesktopWindowResizeEvent>(
                            [](DesktopWindowResizeEvent& wre)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Client, "Resizing window to {{ Width: {0}, Height: {1} }}",
                                    wre.width(), wre.height());
                                return true;
                            });
                        handler.handle<DesktopWindowCloseEvent>(
                            [&](DesktopWindowCloseEvent&)
                            {
                                CAIRN_LOG_TRACE(LogSystem::Client, "Closing window...");
                                window.force_close();
                                return true;
                            });
                    }));

        VulkanInstance instance;
        VulkanSurface surface(instance, window);

        while (window.is_open())
        {
            platform.poll_events();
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
