#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/image_view.hpp"

#include <stdexcept>
#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

DescriptorSet::DescriptorSet(
    const Device &device, const DescriptorSetLayout &layout
) :
    _device{device},
    _layout{layout},
    _descriptorPool{nullptr},
    _descriptorSet{nullptr} {
    std::vector<::VkDescriptorPoolSize> sizes{};

    for (auto &binding : layout._bindings) {
        bool found = false;

        for (auto &size : sizes) {
            if (size.type == static_cast<::VkDescriptorType>(binding.type)) {
                size.descriptorCount++;
                found = true;
            }
        }

        if (!found) {
            sizes.emplace_back(
                ::VkDescriptorPoolSize{
                    .type = static_cast<::VkDescriptorType>(binding.type),
                    .descriptorCount = 1,
                }
            );
        }
    }

    VkDescriptorPoolCreateInfo createInfo{
        .sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext         = nullptr,
        .flags         = 0,
        .maxSets       = 1,
        .poolSizeCount = static_cast<std::uint32_t>(sizes.size()),
        .pPoolSizes    = sizes.data(),
    };

    ensureSuccess(
        ::vkCreateDescriptorPool(
            _device._device,
            &createInfo,
            nullptr,
            &_descriptorPool
        )
    );

    VkDescriptorSetAllocateInfo allocateInfo{
        .sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext              = nullptr,
        .descriptorPool     = _descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts        = &layout._descriptorSetLayout,
    };

    ensureSuccess(
        ::vkAllocateDescriptorSets(
            _device._device,
            &allocateInfo,
            &_descriptorSet
        )
    );
}

DescriptorSet::~DescriptorSet() {
    ::vkDestroyDescriptorPool(_device._device, _descriptorPool, nullptr);
}

void DescriptorSet::setImage(
    std::uint32_t binding, const ImageView &image, Image::Layout layout
) {
    auto layoutBinding = _layout.findBinding(binding);

    if (!layoutBinding) {
        throw std::runtime_error{"binding not found in layout"};
    }

    std::unique_ptr<VkDescriptorImageInfo> info{
        new VkDescriptorImageInfo{
            .sampler     = nullptr,
            .imageView   = image._imageView,
            .imageLayout = static_cast<VkImageLayout>(layout),
        },
    };

    VkWriteDescriptorSet write{
        .sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext            = nullptr,
        .dstSet           = _descriptorSet,
        .dstBinding       = binding,
        .dstArrayElement  = 0,
        .descriptorCount  = 1,
        .descriptorType   = static_cast<VkDescriptorType>(layoutBinding->type),
        .pImageInfo       = &*info,
        .pBufferInfo      = nullptr,
        .pTexelBufferView = nullptr,
    };

    _imageInfos.emplace_back(std::move(info));
    _writes.emplace_back(write);
}

void DescriptorSet::setBuffer(
    std::uint32_t binding,
    const Buffer &buffer,
    std::uint64_t offset,
    std::uint64_t size
) {
    auto layoutBinding = _layout.findBinding(binding);

    if (!layoutBinding) {
        throw std::runtime_error{"binding not found in layout"};
    }

    std::unique_ptr<VkDescriptorBufferInfo> info{
        new VkDescriptorBufferInfo{
            .buffer = buffer._buffer,
            .offset = offset,
            .range  = size,
        },
    };

    VkWriteDescriptorSet write{
        .sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext            = nullptr,
        .dstSet           = _descriptorSet,
        .dstBinding       = binding,
        .dstArrayElement  = 0,
        .descriptorCount  = 1,
        .descriptorType   = static_cast<VkDescriptorType>(layoutBinding->type),
        .pImageInfo       = nullptr,
        .pBufferInfo      = &*info,
        .pTexelBufferView = nullptr,
    };

    _bufferInfos.emplace_back(std::move(info));
    _writes.emplace_back(write);
}

void DescriptorSet::update() {
    ::vkUpdateDescriptorSets(
        _device._device,
        _writes.size(),
        _writes.data(),
        0,
        nullptr
    );

    _imageInfos.clear();
    _bufferInfos.clear();
    _writes.clear();
}

} // namespace gpu
} // namespace ox
