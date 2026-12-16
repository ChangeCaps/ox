#include "ox/gpu/device.hpp"
#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/fence.hpp"
#include "ox/gpu/semaphore.hpp"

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

Device::Device(Instance &instance) :
    _device{nullptr},
    _computeQueue{nullptr},
    _presentQueue{nullptr} {
    PhysicalDevice *physicalDevice = instance.findPreferredPhysicalDevice(
        &_computeQueueIndex,
        &_presentQueueIndex
    );

    if (physicalDevice == nullptr) {
        throw std::runtime_error{"no suitable physical device available"};
    }

    _physical             = physicalDevice->_device;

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

    VkPhysicalDeviceVulkan13Features vk13Features{};
    vk13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    vk13Features.pNext = nullptr;
    vk13Features.synchronization2 = true;

    VkDeviceCreateInfo createInfo{
        .sType                = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                = &vk13Features,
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

void Device::submit(
    const CommandBuffer           &commandBuffer,
    std::vector<const Semaphore *> waitSemaphores,
    std::vector<const Semaphore *> signalSemaphores,
    const Fence                   *waitFence
) const {
    std::vector<::VkSemaphore>          vkWaitSemaphores{};
    std::vector<::VkSemaphore>          vkSignalSemaphores{};
    std::vector<::VkPipelineStageFlags> stageMasks{};

    for (auto semaphore : waitSemaphores) {
        vkWaitSemaphores.emplace_back(semaphore->_semaphore);
        stageMasks.emplace_back(VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
    }

    for (auto semaphore : signalSemaphores) {
        vkSignalSemaphores.emplace_back(semaphore->_semaphore);
    }

    ::VkSubmitInfo submitInfo{
        .sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext              = nullptr,
        .waitSemaphoreCount = static_cast<std::uint32_t>(
            vkWaitSemaphores.size()
        ),
        .pWaitSemaphores      = vkWaitSemaphores.data(),
        .pWaitDstStageMask    = stageMasks.data(),
        .commandBufferCount   = 1,
        .pCommandBuffers      = &commandBuffer._commandBuffer,
        .signalSemaphoreCount = static_cast<std::uint32_t>(
            vkSignalSemaphores.size()
        ),
        .pSignalSemaphores = vkSignalSemaphores.data(),
    };

    ensureSuccess(
        ::vkQueueSubmit(
            _computeQueue,
            1,
            &submitInfo,
            waitFence ? waitFence->_fence : nullptr
        )
    );
}

} // namespace gpu
} // namespace ox
