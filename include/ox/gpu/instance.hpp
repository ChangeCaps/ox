#pragma once

#include "ox/gpu/physical_device.hpp"

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {

class Window;

namespace gpu {

class Instance {
  public:
    static const std::vector<const char *> requiredExtensions;

    Instance(const char *appName);
    ~Instance();

    Instance(const Instance &)            = delete;
    Instance &operator=(const Instance &) = delete;

    const std::vector<PhysicalDevice> &physicalDevices() const {
        return _physicalDevices;
    }

    PhysicalDevice *findPreferredPhysicalDevice(
        std::uint32_t *computeQueue, std::uint32_t *presentQueue
    );

  private:
    friend Window;

    ::VkInstance                _instance = nullptr;
    std::vector<PhysicalDevice> _physicalDevices;
};

} // namespace gpu
} // namespace ox
