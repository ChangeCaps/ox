#pragma once

#include "ox/gpu/buffer.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/image_view.hpp"

#include <cstdint>
#include <memory>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class DescriptorSet {
  public:
    DescriptorSet(const Device &device, const DescriptorSetLayout &layout);
    ~DescriptorSet();

    DescriptorSet(const DescriptorSet &)            = delete;
    DescriptorSet &operator=(const DescriptorSet &) = delete;

    void setImage(
        std::uint32_t binding, const ImageView &image, Image::Layout layout
    );

    void setBuffer(std::uint32_t binding, const Buffer &buffer) {
        setBuffer(binding, buffer, 0, buffer.size());
    }

    void setBuffer(
        std::uint32_t binding,
        const Buffer &buffer,
        std::uint64_t offset,
        std::uint64_t size
    );

    void update();

  private:
    friend class CommandBuffer;

    const Device              &_device;
    const DescriptorSetLayout &_layout;

    std::vector<std::unique_ptr<::VkDescriptorImageInfo>>  _imageInfos;
    std::vector<std::unique_ptr<::VkDescriptorBufferInfo>> _bufferInfos;
    std::vector<::VkWriteDescriptorSet>                    _writes;

    ::VkDescriptorPool _descriptorPool;
    ::VkDescriptorSet  _descriptorSet;
};

} // namespace gpu
} // namespace ox
