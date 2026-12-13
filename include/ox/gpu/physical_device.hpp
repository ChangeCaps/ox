#pragma once

#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class PhysicalDevice {
  public:
    ~PhysicalDevice();

    std::vector<VkExtensionProperties> availableExtensions() const;

    const VkPhysicalDeviceProperties &properties() const { return _properties; }
    const VkPhysicalDeviceFeatures   &features() const { return _features; }
    const std::vector<VkQueueFamilyProperties> &queueFamilies() const {
        return _queueFamilies;
    }

  private:
    friend class Instance;
    friend class Device;

    PhysicalDevice(VkInstance instance, VkPhysicalDevice device);

    VkPhysicalDevice                     _device;
    VkPhysicalDeviceProperties           _properties;
    VkPhysicalDeviceFeatures             _features;
    std::vector<VkQueueFamilyProperties> _queueFamilies;
};

} // namespace gpu
} // namespace ox
