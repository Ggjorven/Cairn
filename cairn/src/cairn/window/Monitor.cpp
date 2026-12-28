#include "Monitor.hpp"
#include "cairn/core/Exception.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "cairn/window/Platform.hpp"

namespace
{

    void ensure_glfw_initialized()
    {
        std::scoped_lock<std::mutex> lock(cairn::detail::g_GLFWInitializerGuard);
        if (!cairn::detail::g_GLFWInitialized && cairn::detail::g_GLFWActiveWindows == 0)
        {
            if (glfwInit() == GLFW_FALSE)
            {
                const char* description = nullptr;
                int errorCode = glfwGetError(&description);

                throw cairn::MonitorPlatformInitException(std::source_location::current(), "failed to initialize glfw ({}): {}",
                    errorCode, ((description != nullptr) ? description : "no description available"));
            }
            cairn::detail::g_GLFWInitialized = true;

            glfwSetErrorCallback(cairn::detail::glfw_error_callback);
        }
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // MonitorSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    MonitorSpecification MonitorSpecification::get_primary_monitor()
    {
        ensure_glfw_initialized();

        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        CAIRN_VERIFY(monitor != nullptr, MonitorNotFoundException, "failed to find primary monitor");

        return from_handle(reinterpret_cast<Monitor*>(monitor));
    }

    std::vector<MonitorSpecification> MonitorSpecification::get_all_monitors()
    {
        ensure_glfw_initialized();

        int count = 0;
        GLFWmonitor** monitors = glfwGetMonitors(&count);

        std::vector<MonitorSpecification> result;
        result.reserve(static_cast<size_t>(count));
        for (int i = 0; i < count; ++i)
        {
            result.push_back(from_handle(reinterpret_cast<Monitor*>(monitors[i])));
        }

        return result;
    }

    MonitorSpecification::MonitorSpecification(const std::string& name, uint32_t physicalWidth, uint32_t physicalHeight,
        int32_t virtualX, int32_t virtualY, int32_t workAreaX, int32_t workAreaY, uint32_t workAreaWidth, uint32_t workAreaHeight,
        Monitor* handle)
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

    MonitorSpecification MonitorSpecification::from_handle(Monitor* handle)
    {
        GLFWmonitor* underlying = reinterpret_cast<GLFWmonitor*>(handle);

        const char* name = glfwGetMonitorName(underlying);

        int physicalWidth = 0;
        int physicalHeight = 0;
        glfwGetMonitorPhysicalSize(underlying, &physicalWidth, &physicalHeight);

        int virtualXPos = 0;
        int virtualYPos = 0;
        glfwGetMonitorPos(underlying, &virtualXPos, &virtualYPos);

        int workAreaXPos = 0;
        int workAreaYPos = 0;
        int workAreaWidth = 0;
        int workAreaHeight = 0;
        glfwGetMonitorWorkarea(underlying, &workAreaXPos, &workAreaYPos, &workAreaWidth, &workAreaHeight);

        return cairn::MonitorSpecification(std::string(name), physicalWidth, physicalHeight, virtualXPos, virtualYPos,
            workAreaXPos, workAreaYPos, workAreaWidth, workAreaHeight, handle);
    }

}
