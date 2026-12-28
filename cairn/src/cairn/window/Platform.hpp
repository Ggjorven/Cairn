#pragma once

#include <mutex>
#include <cstdint>

#include "cairn/core/Logger.hpp"

namespace cairn::detail
{

    inline static std::mutex g_GLFWInitializerGuard; // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    inline static bool g_GLFWInitialized = false;    // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    inline static uint32_t g_GLFWActiveWindows = 0;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

    inline static void glfw_error_callback(int errorCode, const char* description)
    {
        CAIRN_LOG_ERROR(cairn::LogSystem::Graphics, "GLFW received error: {0} ({1})", description, errorCode);
    }

}
