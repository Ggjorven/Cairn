#include "DesktopPlatform.hpp"
#include "cairn/platform/Platform.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "cairn/core/Logger.hpp"
#include "cairn/profiler/Profiler.hpp"

namespace
{

    void glfw_error_callback(int errorCode, const char* description)
    {
        CAIRN_LOG_ERROR(cairn::LogSystem::Platform, "GLFW received error: {0} ({1})", description, errorCode);
    }

}

namespace cairn
{

    DesktopPlatform::DesktopPlatform()
    {
        CAIRN_LOG_TRACE(LogSystem::Platform, "Initializing desktop platform...");

        int result = glfwInit();
        if (result == GLFW_FALSE)
        {
            const char* description = nullptr;
            int errorCode = glfwGetError(&description);

            throw PlatformInitException(std::source_location::current(), "failed to initialize glfw ({}): {}", errorCode,
                ((description != nullptr) ? description : "no description available"));
        }

        glfwSetErrorCallback(glfw_error_callback);
    }

    DesktopPlatform::~DesktopPlatform() noexcept
    {
        CAIRN_LOG_TRACE(LogSystem::Platform, "Destroying desktop platform...");

        glfwTerminate();
    }

    void DesktopPlatform::poll_events() const noexcept
    {
        CAIRN_PROFILE_SCOPE("Platform::poll_events()");
        glfwPollEvents();
    }

    void DesktopPlatform::wait_events() const noexcept
    {
        CAIRN_PROFILE_SCOPE("Platform::wait_events()");
        glfwWaitEvents();
    }

}
