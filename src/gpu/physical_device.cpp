#include "ox/gpu/physical_device.hpp"

#include <cstdint>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

PhysicalDevice::PhysicalDevice(VkInstance instance, VkPhysicalDevice device) :
    _device{device} {
    (void)instance;

    vkGetPhysicalDeviceProperties(device, &_properties);
    vkGetPhysicalDeviceFeatures(device, &_features);

    std::uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &queueFamilyCount,
        nullptr
    );

    _queueFamilies.resize(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &queueFamilyCount,
        _queueFamilies.data()
    );
}

PhysicalDevice::~PhysicalDevice() {}

std::vector<VkExtensionProperties> PhysicalDevice::availableExtensions() const {
    std::uint32_t count;
    vkEnumerateDeviceExtensionProperties(_device, nullptr, &count, nullptr);

    std::vector<VkExtensionProperties> extensions{count};
    vkEnumerateDeviceExtensionProperties(
        _device,
        nullptr,
        &count,
        extensions.data()
    );

    return extensions;
}

} // namespace gpu
} // namespace ox
