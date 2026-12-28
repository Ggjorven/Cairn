#include "Monitor.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "cairn/window/Platform.hpp"

namespace
{

    [[nodiscard]] cairn::MonitorSpecification glfw_monitor_to_specification(GLFWmonitor* monitor)
    {
        const char* name = glfwGetMonitorName(monitor);

        int physicalWidth = 0;
        int physicalHeight = 0;
        glfwGetMonitorPhysicalSize(monitor, &physicalWidth, &physicalHeight);

        int virtualXPos = 0;
        int virtualYPos = 0;
        glfwGetMonitorPos(monitor, &virtualXPos, &virtualYPos);

        int workAreaXPos = 0;
        int workAreaYPos = 0;
        int workAreaWidth = 0;
        int workAreaHeight = 0;
        glfwGetMonitorWorkarea(monitor, &workAreaXPos, &workAreaYPos, &workAreaWidth, &workAreaHeight);

        return cairn::MonitorSpecification(std::string(name), physicalWidth, physicalHeight, virtualXPos, virtualYPos,
            workAreaXPos, workAreaYPos, workAreaWidth, workAreaHeight, reinterpret_cast<cairn::Monitor*>(monitor));
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // MonitorSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    MonitorSpecification MonitorSpecification::get_primary_monitor()
    {
        return {};
    }

    std::vector<MonitorSpecification> MonitorSpecification::get_all_monitors()
    {
        // GLFW initialization
        {
            std::scoped_lock<std::mutex> lock(detail::g_GLFWInitializerGuard);
            if (!detail::g_GLFWInitialized && detail::g_GLFWActiveWindows == 0)
            {
                int result = glfwInit();
                if (result == GLFW_FALSE)
                {
                    const char* description = nullptr;
                    int errorCode = glfwGetError(&description);

                    throw MonitorPlatformInitException(std::source_location::current(), "failed to initialize glfw ({}): {}",
                        errorCode, ((description != nullptr) ? description : "no description available"));
                }
                detail::g_GLFWInitialized = true;

                glfwSetErrorCallback(detail::glfw_error_callback);
            }
        }

        // TODO: ...
    }

    MonitorSpecification::MonitorSpecification(const std::string& name, uint32_t physicalWidth, uint32_t physicalHeight,
        uint32_t virtualX, uint32_t virtualY, uint32_t workAreaX, uint32_t workAreaY, uint32_t workAreaWidth,
        uint32_t workAreaHeight, Monitor* handle) noexcept
        : Name(name),
          PhysicalSize({.Width = physicalWidth, .Height = physicalHeight}),
          Position({
              .X = virtualX,
              .Y = virtualY,
          }),
          WorkArea({.X = workAreaX, .Y = workAreaY, .Width = workAreaWidth, .Height = workAreaHeight}),
          m_Handle(handle)
    {
    }

}
