#pragma once

#include "ox/gpu/instance.hpp"

#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class Device {
  public:
    static const std::vector<const char *> requiredExtensions;

    Device(Instance &instance);
    ~Device();

    Device(const Device &)            = delete;
    Device &operator=(const Device &) = delete;

    VkQueue computeQueue() const { return _computeQueue; }

  private:
    friend Window;

    ::VkDevice _device       = nullptr;
    ::VkQueue  _computeQueue = nullptr;
    ::VkQueue  _presentQueue = nullptr;
};

} // namespace gpu
} // namespace ox
