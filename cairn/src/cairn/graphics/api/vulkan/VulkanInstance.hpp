#pragma once

#include "cairn/graphics/APIInstance.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanSurface;
    class VulkanDevice;

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanInstance
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanInstance : public APIInstance
    {
    public:
        /*
         * @throws APIOperationFailed When a vulkan expression returns anything but VK_SUCCESS.
         * @throws APIVersionUnsupportedException When the found vulkan version is below 1.1.
         * not found.
         * @throws APIInstanceFeatureUnavailableException When a required vulkan extension cannot be found.
         */
        explicit VulkanInstance(APIInstanceMode mode = APIInstanceMode::Windowed);
        ~VulkanInstance() noexcept override;

    private:
        static void load_vulkan();
        void create_instance();

    private:
        APIInstanceMode m_Mode;

        VkInstance m_Instance = VK_NULL_HANDLE;
#ifdef CAIRN_CONFIG_DEBUG
        VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
#endif

        friend class VulkanSurface;
        friend class VulkanDevice;
    };

}
