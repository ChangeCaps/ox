#pragma once

#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"

#include <vector>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class PipelineLayout {
  public:
    PipelineLayout(
        const Device &device, std::vector<const DescriptorSetLayout *> layouts
    );
    ~PipelineLayout();

    PipelineLayout(const PipelineLayout &)            = delete;
    PipelineLayout &operator=(const PipelineLayout &) = delete;

  private:
    friend class ComputePipeline;
    friend class CommandBuffer;

    const Device &_device;

    ::VkPipelineLayout _pipelineLayout;
};

} // namespace gpu
} // namespace ox
