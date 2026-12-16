#pragma once

#include "ox/gpu/compute_pipeline.hpp"
#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/pipeline_layout.hpp"

#include <cstdint>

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

    void bindComputePipeline(const ComputePipeline &pipeline) const;
    void bindDescriptorSet(
        const DescriptorSet  &descriptorSet,
        const PipelineLayout &layout,
        std::uint32_t         set
    ) const;

    void dispatch(std::uint32_t x, std::uint32_t y, std::uint32_t z) const;

    void copyBuffer(
        const Buffer &src,
        const Buffer &dst,
        std::uint64_t srcOffset,
        std::uint64_t dstOffset,
        std::uint64_t size
    ) const;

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
