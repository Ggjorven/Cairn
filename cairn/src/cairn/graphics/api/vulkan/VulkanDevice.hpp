#pragma once

#include "cairn/graphics/APIDevice.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanInstance;
    class VulkanSurface;

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanDevice
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanDevice : public APIDevice
    {
    public:
        /*
         * @throws APIOperationFailed When a vulkan expression returns anything but VK_SUCCESS.
         * @throws APIDeviceFeatureUnavailableException When a required vulkan extension cannot be found.
         */
        explicit VulkanDevice(VulkanInstance& instance, VulkanSurface& surface);
        ~VulkanDevice() noexcept override;

    private:
        VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
        VkDevice m_LogicalDevice = VK_NULL_HANDLE;
    };

}
