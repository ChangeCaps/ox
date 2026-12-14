#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

DescriptorSet::DescriptorSet(
    const Device &device, const DescriptorSetLayout &layout
) :
    _device{device},
    _descriptorPool{nullptr},
    _descriptorSet{nullptr} {

    VkDescriptorPoolCreateInfo createInfo{
        .sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext         = nullptr,
        .flags         = 0,
        .maxSets       = 1,
        .poolSizeCount = 0,
        .pPoolSizes    = nullptr,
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

void DescriptorSet::update(std::vector<Binding> bindings) const {
    std::vector<VkWriteDescriptorSet> writeInfos{};

    std::vector<std::unique_ptr<VkDescriptorImageInfo>> imageInfos;

    for (auto binding : bindings) {
        std::unique_ptr<VkDescriptorImageInfo> imageInfo{
            new VkDescriptorImageInfo{
                .sampler     = nullptr,
                .imageView   = binding.image->_imageView,
                .imageLayout = static_cast<VkImageLayout>(binding.layout),
            },
        };

        imageInfos.emplace_back(std::move(imageInfo));

        writeInfos.emplace_back(
            VkWriteDescriptorSet{
                .sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                .pNext            = nullptr,
                .dstSet           = _descriptorSet,
                .dstBinding       = binding.binding,
                .dstArrayElement  = binding.arrayElement,
                .descriptorCount  = binding.count,
                .descriptorType   = static_cast<VkDescriptorType>(binding.type),
                .pImageInfo       = &*imageInfo,
                .pBufferInfo      = nullptr,
                .pTexelBufferView = nullptr,
            }
        );
    }

    ::vkUpdateDescriptorSets(
        _device._device,
        writeInfos.size(),
        writeInfos.data(),
        0,
        nullptr
    );
}

} // namespace gpu
} // namespace ox
