#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/exception.hpp"

#include <vector>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

PipelineLayout::PipelineLayout(
    const Device &device, std::vector<const DescriptorSetLayout *> layouts
) :
    _device{device},
    _pipelineLayout{nullptr} {
    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{};

    for (auto layout : layouts) {
        descriptorSetLayouts.emplace_back(layout->_descriptorSetLayout);
    }

    VkPipelineLayoutCreateInfo createInfo{
        .sType          = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pNext          = nullptr,
        .flags          = 0,
        .setLayoutCount = static_cast<std::uint32_t>(
            descriptorSetLayouts.size()
        ),
        .pSetLayouts            = descriptorSetLayouts.data(),
        .pushConstantRangeCount = 0,
        .pPushConstantRanges    = nullptr,
    };

    ensureSuccess(
        ::vkCreatePipelineLayout(
            _device._device,
            &createInfo,
            nullptr,
            &_pipelineLayout
        )
    );
}

PipelineLayout::~PipelineLayout() {
    if (_pipelineLayout) {
        ::vkDestroyPipelineLayout(_device._device, _pipelineLayout, nullptr);
    }
}

} // namespace gpu
} // namespace ox
