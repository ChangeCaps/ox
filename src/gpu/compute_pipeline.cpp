#include "ox/gpu/compute_pipeline.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/shader_module.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

ComputePipeline::ComputePipeline(
    const Device         &device,
    const PipelineLayout &layout,
    const ShaderModule   &module
) :
    _device{device},
    _pipeline{nullptr} {
    VkComputePipelineCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0,
        .stage =
            {
                .sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                .pNext  = nullptr,
                .flags  = 0,
                .stage  = VK_SHADER_STAGE_COMPUTE_BIT,
                .module = module._shaderModule,
                .pName  = "main",
                .pSpecializationInfo = nullptr,
            },
        .layout             = layout._pipelineLayout,
        .basePipelineHandle = nullptr,
        .basePipelineIndex  = 0,
    };

    ensureSuccess(
        ::vkCreateComputePipelines(
            _device._device,
            nullptr,
            1,
            &createInfo,
            nullptr,
            &_pipeline
        )
    );
}

ComputePipeline::~ComputePipeline() {
    if (_pipeline) {
        ::vkDestroyPipeline(_device._device, _pipeline, nullptr);
    }
}

} // namespace gpu
} // namespace ox
