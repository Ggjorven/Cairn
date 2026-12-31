#include "VulkanInstance.hpp"

#include "cairn/core/Logger.hpp"

namespace
{

    // NOTE: Aliases 1.3 functions that are used to the 1.1+ KHR equivalents
    // for the requested extensions.
    void alias_vulkan_functions()
    {
        // VK_KHR_synchronization2
        vkQueueSubmit2 = vkQueueSubmit2KHR;
        vkCmdPipelineBarrier2 = vkCmdPipelineBarrier2KHR;

        // VK_KHR_copy_commands2
        vkCmdCopyBuffer2 = vkCmdCopyBuffer2KHR;
        vkCmdCopyImage2 = vkCmdCopyImage2KHR;
        vkCmdCopyBufferToImage2 = vkCmdCopyBufferToImage2KHR;
    }

    VKAPI_ATTR VkBool32 VKAPI_CALL vk_debug_callback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT, const VkDebugUtilsMessengerCallbackDataEXT* data, void*)
    {
        if (static_cast<bool>(messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT))
        {
            // Note for future: Make sure to check if the vkQueuePresentKHR is NOT waiting on the imageAvailable semaphore, as it
            // will cause a deadlock and many errors.
            CAIRN_LOG_ERROR(cairn::LogSystem::Graphics, "{}", data->pMessage);
            return VK_TRUE;
        }
        if (static_cast<bool>(messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT))
        {
            CAIRN_LOG_WARN(cairn::LogSystem::Graphics, "{}", data->pMessage);
            return VK_TRUE;
        }

        return VK_FALSE;
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanInstance
    ////////////////////////////////////////////////////////////////////////////////////
    VulkanInstance::VulkanInstance()
    {
        volkInitialize();
        // ...
    }

    VulkanInstance::~VulkanInstance() noexcept(false)
    {
        // ..
    }

}
