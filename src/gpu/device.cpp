#include "ox/gpu/device.hpp"
#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/fence.hpp"

#include <cmath>
#include <cstdint>

#include <set>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

const std::vector<const char *> Device::requiredExtensions{
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
};

Device::Device(Instance &instance) {
    PhysicalDevice *physicalDevice = instance.findPreferredPhysicalDevice(
        &_computeQueueIndex,
        &_presentQueueIndex
    );

    if (physicalDevice == nullptr) {
        throw std::runtime_error{"no suitable physical device available"};
    }

    std::float_t priority = 1.0;

    std::set<std::uint32_t> queueFamilies{
        _computeQueueIndex,
        _presentQueueIndex
    };

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos{};

    for (auto queueFamilyIndex : queueFamilies) {
        queueCreateInfos.emplace_back(
            VkDeviceQueueCreateInfo{
                .sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .pNext            = nullptr,
                .flags            = 0,
                .queueFamilyIndex = queueFamilyIndex,
                .queueCount       = 1,
                .pQueuePriorities = &priority,
            }
        );
    };

    VkPhysicalDeviceFeatures features{};

    VkPhysicalDeviceSynchronization2Features synchronization2Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES,
        .pNext = nullptr,
        .synchronization2 = true,
    };

    VkDeviceCreateInfo createInfo{
        .sType                = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                = &synchronization2Features,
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
        ::vkCreateDevice(
            physicalDevice->_device,
            &createInfo,
            nullptr,
            &_device
        )
    );

    ::vkGetDeviceQueue(_device, _computeQueueIndex, 0, &_computeQueue);
    ::vkGetDeviceQueue(_device, _presentQueueIndex, 0, &_presentQueue);
}

Device::~Device() { vkDestroyDevice(_device, nullptr); }

void Device::submit(CommandBuffer &commandBuffer, Fence &fence) const {
    ::VkSubmitInfo submitInfo{
        .sType                = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext                = nullptr,
        .waitSemaphoreCount   = 0,
        .pWaitSemaphores      = nullptr,
        .pWaitDstStageMask    = nullptr,
        .commandBufferCount   = 1,
        .pCommandBuffers      = &commandBuffer._commandBuffer,
        .signalSemaphoreCount = 0,
        .pSignalSemaphores    = nullptr,
    };

    ensureSuccess(::vkQueueSubmit(_computeQueue, 1, &submitInfo, fence._fence));
}

} // namespace gpu
} // namespace ox
