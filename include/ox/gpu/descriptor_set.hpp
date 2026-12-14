#pragma once

#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/image_view.hpp"

#include <cstdint>

namespace ox {
namespace gpu {

class DescriptorSet {
  public:
    struct Binding {
        std::uint32_t    binding;
        std::uint32_t    arrayElement;
        std::uint32_t    count;
        DescriptorType   type;
        const ImageView *image;
        Image::Layout    layout;
    };

    DescriptorSet(const Device &device, const DescriptorSetLayout &layout);
    ~DescriptorSet();

    DescriptorSet(const DescriptorSet &)            = delete;
    DescriptorSet &operator=(const DescriptorSet &) = delete;

    void update(std::vector<Binding> bindings) const;

  private:
    const Device &_device;

    ::VkDescriptorPool _descriptorPool;
    ::VkDescriptorSet  _descriptorSet;
};

} // namespace gpu
} // namespace ox
