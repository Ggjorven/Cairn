#include "VulkanInstance.hpp"

#include "cairn/core/Logger.hpp"
#include "cairn/core/Version.hpp"
#include "cairn/graphics/api/vulkan/VulkanSurface.hpp"

#include <algorithm>
#include <cstring>

namespace
{

    // TODO: Move
    // // NOTE: Aliases 1.3 functions that are used to the 1.1+ KHR extension
    // // equivalents for the requested extensions.
    // void alias_vulkan_functions()
    // {
    //     // VK_KHR_synchronization2
    //     vkQueueSubmit2 = vkQueueSubmit2KHR;
    //     vkCmdPipelineBarrier2 = vkCmdPipelineBarrier2KHR;
    //
    //     // VK_KHR_copy_commands2
    //     vkCmdCopyBuffer2 = vkCmdCopyBuffer2KHR;
    //     vkCmdCopyImage2 = vkCmdCopyImage2KHR;
    //     vkCmdCopyBufferToImage2 = vkCmdCopyBufferToImage2KHR;
    // }

    VKAPI_ATTR VkBool32 VKAPI_CALL vk_debug_callback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT, const VkDebugUtilsMessengerCallbackDataEXT* data, void*)
    {
        if (static_cast<bool>(messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT))
        {
            // Note for future: Make sure to check if the vkQueuePresentKHR is NOT waiting on the imageAvailable semaphore, as it
            // will cause a deadlock and many errors.
            CAIRN_LOG_ERROR(cairn::LogSystem::Graphics, "{}", data->pMessage);
            // return VK_TRUE;
        }
        else if (static_cast<bool>(messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT))
        {
            CAIRN_LOG_WARN(cairn::LogSystem::Graphics, "{}", data->pMessage);
            // return VK_TRUE;
        }

        return VK_FALSE;
    }

    bool has_instance_extension(const std::vector<VkExtensionProperties>& list, const char* name)
    {
        for (const auto& extension : list)
        {
            if (std::strcmp(static_cast<const char*>(extension.extensionName), name) == 0)
            {
                return true;
            }
        }

        return false;
    }

    std::vector<const char*> get_instance_extensions(cairn::APIInstanceMode mode)
    {
        // Fetch all available extensions
        uint32_t extensionCount = 0;
        CAIRN_VK_VERIFY(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr));
        std::vector<VkExtensionProperties> available(extensionCount);
        CAIRN_VK_VERIFY(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, available.data()));

        // Define a lambda
        std::vector<const char*> instanceExtensions = {};
        auto addIfExists = [&](const char* extension, bool required) -> void
        {
            bool exists = has_instance_extension(available, extension);
            if (!exists)
            {
                if (required)
                {
                    throw cairn::APIInstanceFeatureUnavailableException(
                        std::source_location::current(), "unable to find instance extension: {0}", extension);
                }

                CAIRN_LOG_WARN(cairn::LogSystem::Graphics, "Unable to find instance extension: {0}.", extension);
                return;
            }
            instanceExtensions.push_back(extension);
        };

        // Add all extensions
        if (mode == cairn::APIInstanceMode::Windowed || mode == cairn::APIInstanceMode::Headless)
        {
            addIfExists(VK_KHR_SURFACE_EXTENSION_NAME, true);

            switch (mode)
            {
            case cairn::APIInstanceMode::Windowed:
                addIfExists(cairn::VulkanSurface::get_platform_surface_name().data(), true);
                break;
            case cairn::APIInstanceMode::Headless:
                addIfExists(VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME, true);
                break;

            default:
                break;
            }
        }

#ifdef CAIRN_CONFIG_DEBUG
        addIfExists(VK_EXT_DEBUG_UTILS_EXTENSION_NAME, false);
        addIfExists(VK_EXT_LAYER_SETTINGS_EXTENSION_NAME, false);
#endif

#ifdef CAIRN_PLATFORM_APPLE
        addIfExists(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME, true);
#endif

        return instanceExtensions;
    }

    bool has_instance_layer(const std::vector<VkLayerProperties>& list, const char* name)
    {
        for (const auto& layer : list)
        {
            if (std::strcmp(static_cast<const char*>(layer.layerName), name) == 0)
            {
                return true;
            }
        }

        return false;
    }

    // NOTE: Only adds validation
    std::vector<const char*> get_instance_layers()
    {
        // Fetch all available layers
        uint32_t layerCount = 0;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
        std::vector<VkLayerProperties> available(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, available.data());

        // Define a lambda
        std::vector<const char*> instanceLayers = {};
        auto addIfExists = [&](const char* layer) -> void
        {
            bool exists = has_instance_layer(available, layer);
            if (!exists)
            {
                CAIRN_LOG_WARN(cairn::LogSystem::Graphics, "Unable to find instance layer: {0}.", layer);
                return;
            }
            instanceLayers.push_back(layer);
        };

        // Add layers
        addIfExists("VK_LAYER_KHRONOS_validation");

        return instanceLayers;
    }

}

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // VulkanInstance
    ////////////////////////////////////////////////////////////////////////////////////
    VulkanInstance::VulkanInstance(APIInstanceMode mode)
        : m_Mode(mode)
    {
        load_vulkan();
        create_instance();
    }

    VulkanInstance::~VulkanInstance() noexcept
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Destroying vulkan instance...");

#ifdef CAIRN_CONFIG_DEBUG
        if (m_DebugMessenger != VK_NULL_HANDLE)
        {
            vkDestroyDebugUtilsMessengerEXT(m_Instance, m_DebugMessenger, nullptr);
        }
#endif

        vkDestroyInstance(m_Instance, nullptr);
        volkFinalize();
    }

    void VulkanInstance::load_vulkan()
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Loading vulkan...");

        volkInitialize();

        // Minimum 1.1
        auto apiVersion = volkGetInstanceVersion();
        if (apiVersion < VK_API_VERSION_1_1)
        {
            throw APIVersionUnsupportedException(
                std::source_location::current(), "loaded vulkan loader below the minimum version of 1.1");
        }

        CAIRN_LOG_TRACE(LogSystem::Graphics, "Loaded vulkan version: {0}.{1}.{2}", VK_VERSION_MAJOR(apiVersion),
            VK_VERSION_MINOR(apiVersion), VK_VERSION_PATCH(apiVersion));
    }

    void VulkanInstance::create_instance()
    {
        CAIRN_LOG_TRACE(LogSystem::Graphics, "Creating vulkan instance...");

        // App info
        VkApplicationInfo appInfo = {};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "";
        appInfo.applicationVersion = 0;
        appInfo.pEngineName = "Cairn Engine";
        appInfo.engineVersion = VK_MAKE_API_VERSION(0, detail::Version::Major, detail::Version::Minor, detail::Version::Patch);
        appInfo.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 0); // Maximum API version the app uses

        // Instance info
        std::vector<const char*> instanceExtensions = get_instance_extensions(m_Mode);
        std::vector<const char*> instanceLayers = get_instance_layers();

        VkInstanceCreateInfo createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
#ifdef CAIRN_PLATFORM_APPLE
        createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
#endif
        createInfo.enabledExtensionCount = static_cast<uint32_t>(instanceExtensions.size());
        createInfo.ppEnabledExtensionNames = instanceExtensions.data();
        createInfo.enabledLayerCount = static_cast<uint32_t>(instanceLayers.size());
        createInfo.ppEnabledLayerNames = (instanceLayers.empty() ? nullptr : instanceLayers.data());

        // Validation settings
        constexpr static uint32_t s_TrueValue = 1U;
        constexpr static uint32_t s_MessageLimit = 3U;
        constexpr static auto s_ValidationSettings = std::to_array<VkLayerSettingEXT>({
            // NOTE: Only the values that are not on by default have been set here
            // see: https://vulkan.lunarg.com/doc/view/latest/windows/khronos_validation_layer.html
            {"VK_LAYER_KHRONOS_validation", "validate_sync", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
            {"VK_LAYER_KHRONOS_validation", "validate_best_practices", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
            {"VK_LAYER_KHRONOS_validation", "validate_best_practices_arm", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
            {"VK_LAYER_KHRONOS_validation", "validate_best_practices_amd", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
#ifndef CAIRN_PLATFORM_APPLE
            {"VK_LAYER_KHRONOS_validation", "validate_best_practices_nvidia", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
#endif
#ifndef CAIRN_PLATFORM_MOBILE
            {"VK_LAYER_KHRONOS_validation", "gpuav_enable", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
            {"VK_LAYER_KHRONOS_validation", "gpuav_shader_instrumentation", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &s_TrueValue},
#endif
            {"VK_LAYER_KHRONOS_validation", "duplicate_message_limit", VK_LAYER_SETTING_TYPE_UINT32_EXT, 1, &s_MessageLimit},
        });

        VkLayerSettingsCreateInfoEXT layerSettings = {};
        layerSettings.sType = VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT;
        layerSettings.settingCount = static_cast<uint32_t>(s_ValidationSettings.size());
        layerSettings.pSettings = s_ValidationSettings.data();

        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {};
        debugCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        debugCreateInfo.messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        debugCreateInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                      VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                      VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        debugCreateInfo.pfnUserCallback = &vk_debug_callback;

#ifdef CAIRN_CONFIG_DEBUG
        if (std::ranges::contains(instanceExtensions, VK_EXT_LAYER_SETTINGS_EXTENSION_NAME))
        {
            createInfo.pNext = &layerSettings;

            if (std::ranges::contains(instanceExtensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
            {
                layerSettings.pNext = &debugCreateInfo;
            }
        }
        else if (std::ranges::contains(instanceExtensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
        {
            createInfo.pNext = &debugCreateInfo;
        }
#endif

        // Create instance
        CAIRN_VK_VERIFY(vkCreateInstance(&createInfo, nullptr, &m_Instance));
        volkLoadInstance(m_Instance);

        CAIRN_LOG_TRACE(LogSystem::Graphics, "Successfully created vulkan instance...");

        // Create debug messenger
#ifdef CAIRN_CONFIG_DEBUG
        if (std::ranges::contains(instanceExtensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
        {
            CAIRN_VK_VERIFY(vkCreateDebugUtilsMessengerEXT(m_Instance, &debugCreateInfo, nullptr, &m_DebugMessenger));
        }
#endif
    }

}
