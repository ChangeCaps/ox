#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/shader_module.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class ComputePipeline {
  public:
    ComputePipeline(
        const Device         &device,
        const PipelineLayout &layout,
        const ShaderModule   &module
    );
    ~ComputePipeline();

    ComputePipeline(const ComputePipeline &)            = delete;
    ComputePipeline &operator=(const ComputePipeline &) = delete;

  private:
    friend class CommandBuffer;

    const Device &_device;

    ::VkPipeline _pipeline;
};

} // namespace gpu
} // namespace ox
