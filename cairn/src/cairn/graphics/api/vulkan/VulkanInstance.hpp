#pragma once

#include "cairn/graphics/APIInstance.hpp"

#include "cairn/graphics/api/vulkan/detail/Vulkan.hpp"

namespace cairn
{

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

        // clang-format off
        [[nodiscard]] APIInstanceMode get_mode() const noexcept { return m_Mode; }

        [[nodiscard]] VkInstance get_vk_instance() const noexcept { return m_Instance; }
#ifdef CAIRN_CONFIG_DEBUG
        [[nodiscard]] VkDebugUtilsMessengerEXT get_vk_debug_messenger() const noexcept { return m_DebugMessenger; }
#endif
        // clang-format on

    private:
        static void load_vulkan();
        void create_instance();

    private:
        APIInstanceMode m_Mode;

        VkInstance m_Instance = VK_NULL_HANDLE;
#ifdef CAIRN_CONFIG_DEBUG
        VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
#endif
    };

}
