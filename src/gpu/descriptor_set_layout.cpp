#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/exception.hpp"

namespace ox {
namespace gpu {

DescriptorSetLayout::DescriptorSetLayout(
    const Device &device, std::vector<Binding> bindings
) :
    _device{device},
    _bindings{std::move(bindings)},
    _descriptorSetLayout{nullptr} {
    std::vector<VkDescriptorSetLayoutBinding> layoutBindings{};

    for (auto binding : bindings) {
        layoutBindings.emplace_back(
            VkDescriptorSetLayoutBinding{
                .binding         = binding.binding,
                .descriptorType  = static_cast<VkDescriptorType>(binding.type),
                .descriptorCount = binding.count,
                .stageFlags      = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                .pImmutableSamplers = nullptr,
            }
        );
    }

    VkDescriptorSetLayoutCreateInfo createInfo{
        .sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .pNext        = nullptr,
        .flags        = 0,
        .bindingCount = static_cast<std::uint32_t>(layoutBindings.size()),
        .pBindings    = layoutBindings.data(),
    };

    ensureSuccess(
        ::vkCreateDescriptorSetLayout(
            _device._device,
            &createInfo,
            nullptr,
            &_descriptorSetLayout
        )
    );
}

DescriptorSetLayout::~DescriptorSetLayout() {
    ::vkDestroyDescriptorSetLayout(
        _device._device,
        _descriptorSetLayout,
        nullptr
    );
}

} // namespace gpu
} // namespace ox
