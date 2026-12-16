#pragma once

#include "ox/gpu/device.hpp"

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

enum class DescriptorType {
    StorageImage  = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
    StorageBuffer = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
    UniformBuffer = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
};

class DescriptorSetLayout {
  public:
    struct Binding {
        std::uint32_t  binding;
        DescriptorType type;
    };

    DescriptorSetLayout(const Device &device, std::vector<Binding> bindings);
    ~DescriptorSetLayout();

    DescriptorSetLayout(const DescriptorSetLayout &)            = delete;
    DescriptorSetLayout &operator=(const DescriptorSetLayout &) = delete;

    const std::vector<Binding> &bindings() const { return _bindings; }

    const Binding *findBinding(std::uint32_t binding) const {
        for (auto &b : _bindings) {
            if (b.binding == binding) {
                return &b;
            }
        }

        return nullptr;
    }

  private:
    friend class DescriptorSet;
    friend class PipelineLayout;

    const Device &_device;

    std::vector<Binding> _bindings;

    ::VkDescriptorSetLayout _descriptorSetLayout;
};

} // namespace gpu
} // namespace ox
