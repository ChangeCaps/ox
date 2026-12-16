#pragma once

#include "ox/gpu/instance.hpp"

#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class CommandBuffer;
class Semaphore;
class Fence;

class Device {
  public:
    static const std::vector<const char *> requiredExtensions;

    Device(Instance &instance);
    ~Device();

    Device(const Device &)            = delete;
    Device &operator=(const Device &) = delete;

    void submit(
        const CommandBuffer           &commandBuffer,
        std::vector<const Semaphore *> waitSemaphores,
        std::vector<const Semaphore *> signalSemaphores,
        const Fence                   *waitFence
    ) const;

  private:
    friend Window;
    friend CommandBuffer;
    friend Fence;
    friend Semaphore;
    friend class Memory;
    friend class Buffer;
    friend class Image;
    friend class ImageView;
    friend class DescriptorSetLayout;
    friend class DescriptorSet;
    friend class ShaderModule;
    friend class PipelineLayout;
    friend class ComputePipeline;

    ::VkPhysicalDevice _physical;

    ::VkDevice _device;
    ::VkQueue  _computeQueue;
    ::VkQueue  _presentQueue;

    std::uint32_t _computeQueueIndex;
    std::uint32_t _presentQueueIndex;
};

} // namespace gpu
} // namespace ox
