#pragma once

#include "ox/gpu/instance.hpp"

#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class CommandBuffer;
class Fence;

class Device {
  public:
    static const std::vector<const char *> requiredExtensions;

    Device(Instance &instance);
    ~Device();

    Device(const Device &)            = delete;
    Device &operator=(const Device &) = delete;

    void submit(CommandBuffer &commandBuffer, Fence &fence) const;

  private:
    friend Window;
    friend CommandBuffer;
    friend Fence;
    friend class Image;
    friend class ImageView;
    friend class DescriptorSetLayout;
    friend class DescriptorSet;

    ::VkDevice _device       = nullptr;
    ::VkQueue  _computeQueue = nullptr;
    ::VkQueue  _presentQueue = nullptr;

    std::uint32_t _computeQueueIndex;
    std::uint32_t _presentQueueIndex;
};

} // namespace gpu
} // namespace ox
