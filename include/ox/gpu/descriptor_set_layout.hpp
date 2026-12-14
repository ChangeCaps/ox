#pragma once

#include "ox/gpu/device.hpp"

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

enum class DescriptorType {
    StorageImage = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
};

class DescriptorSetLayout {
  public:
    struct Binding {
        std::uint32_t  binding;
        DescriptorType type;
        std::uint32_t  count;
    };

    DescriptorSetLayout(const DescriptorSetLayout &)            = delete;
    DescriptorSetLayout &operator=(const DescriptorSetLayout &) = delete;

    DescriptorSetLayout(const Device &device, std::vector<Binding> bindings);
    ~DescriptorSetLayout();

  private:
    friend class DescriptorSet;

    const Device &_device;

    std::vector<Binding> _bindings;

    ::VkDescriptorSetLayout _descriptorSetLayout;
};

} // namespace gpu
} // namespace ox
