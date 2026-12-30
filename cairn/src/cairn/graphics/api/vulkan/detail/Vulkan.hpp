#pragma once

#include <vulkan/vulkan.h>
#include <vulkan/vk_enum_string_helper.h>
#include <vk_mem_alloc.h>

#include "cairn/core/Exception.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exception
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(VulkanException);

}

////////////////////////////////////////////////////////////////////////////////////
// Helper macro
////////////////////////////////////////////////////////////////////////////////////
#ifdef CAIRN_CONFIG_DEBUG
    #define CAIRN_VK_VERIFY_IMPL2(expr, str, num)                                                                                \
        VkResult verify##num = expr;                                                                                             \
        if (verify##num != VK_SUCCESS)                                                                                           \
        {                                                                                                                        \
            throw ::cairn::VulkanException(std::source_location::current(), "vulkan failed with error {0}.\n  expression: {1}.", \
                string_VkResult(verify##num), str);                                                                              \
        }
    #define CAIRN_VK_VERIFY_IMPL(expr, str, num) CAIRN_VK_VERIFY_IMPL2(expr, str, num) // NOLINT

    #define CAIRN_VK_VERIFY(expr) CAIRN_VK_VERIFY_IMPL((expr), #expr, __COUNTER__) // NOLINT
#else
    #define CAIRN_VK_VERIFY(expr) expr // NOLINT
#endif
