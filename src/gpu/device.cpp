#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"

#include <cmath>
#include <cstdint>

#include <stdexcept>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

const std::vector<const char *> Device::requiredExtensions{
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
};

Device::Device(Instance &instance) {
    std::int32_t computeQueue;
    std::int32_t presentQueue;

    PhysicalDevice *physicalDevice = instance.findPreferredPhysicalDevice(
        &computeQueue,
        &presentQueue
    );

    if (physicalDevice == nullptr) {
        throw std::runtime_error{"no suitable physical device available"};
    }

    std::float_t priority = 1.0;

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos{
        VkDeviceQueueCreateInfo{
            .sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext            = nullptr,
            .flags            = 0,
            .queueFamilyIndex = static_cast<std::uint32_t>(computeQueue),
            .queueCount       = 1,
            .pQueuePriorities = &priority,
        },
    };

    VkPhysicalDeviceFeatures features{};

    VkDeviceCreateInfo createInfo{
        .sType                = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                = nullptr,
        .flags                = 0,
        .queueCreateInfoCount = static_cast<std::uint32_t>(
            queueCreateInfos.size()
        ),
        .pQueueCreateInfos     = queueCreateInfos.data(),
        .enabledLayerCount     = 0,
        .ppEnabledLayerNames   = nullptr,
        .enabledExtensionCount = static_cast<std::uint32_t>(
            Device::requiredExtensions.size()
        ),
        .ppEnabledExtensionNames = Device::requiredExtensions.data(),
        .pEnabledFeatures        = &features,
    };

    ensureSuccess(
        vkCreateDevice(physicalDevice->_device, &createInfo, nullptr, &_device)
    );

    vkGetDeviceQueue(_device, computeQueue, 0, &_computeQueue);
}

Device::~Device() { vkDestroyDevice(_device, nullptr); }

} // namespace gpu
} // namespace ox
