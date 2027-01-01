#pragma once

#include "cairn/graphics/APIInstance.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

    class VulkanSurface;

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(VulkanVersionOutdatedException);
    CAIRN_EXCEPTION(VulkanExtensionNotFoundException);

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanInstance
    ////////////////////////////////////////////////////////////////////////////////////
    class VulkanInstance : public APIInstance
    {
    public:
        /*
         * @throws VulkanException When a vulkan expression return anything but VK_SUCCESS.
         * @throws VulkanVersionOutdatedException When the found vulkan version is below 1.1.
         * not found.
         * @throws VulkanExtensionNotFoundException When a required vulkan extension cannot be found.
         */
        explicit VulkanInstance(APIInstanceMode mode = APIInstanceMode::Windowed);
        /*
         * @throws VulkanException When a vulkan expression return anything but VK_SUCCESS.
         * */
        ~VulkanInstance() noexcept;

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
    };

}
