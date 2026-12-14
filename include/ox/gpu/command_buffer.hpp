#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/image.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class CommandBuffer {
  public:
    CommandBuffer(const Device &device);
    ~CommandBuffer();

    CommandBuffer(const CommandBuffer &)            = delete;
    CommandBuffer &operator=(const CommandBuffer &) = delete;

    void reset() const;
    void begin() const;
    void end() const;

    void imageBarrier(
        const Image &image, Image::Layout oldLayout, Image::Layout newLayout
    ) const;

    void imageClear(
        const Image  &image,
        Image::Layout layout,
        float         r,
        float         g,
        float         b,
        float         a
    ) const;

  private:
    friend Device;

    const Device     &_device;
    ::VkCommandPool   _commandPool;
    ::VkCommandBuffer _commandBuffer;
};

} // namespace gpu
} // namespace ox
