#pragma once

#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/compute_pipeline.hpp"
#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/image_view.hpp"
#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/shader_module.hpp"

namespace ox {
namespace render {

class Tonemapper {
  public:
    Tonemapper(const gpu::Device &device);

    void tonemap(
        const gpu::CommandBuffer &commandBuffer,
        const gpu::ImageView     &hdrImage,
        const gpu::ImageView     &sdrImage,
        std::uint32_t             width,
        std::uint32_t             height
    );

  private:
    gpu::DescriptorSetLayout _imagesLayout;
    gpu::DescriptorSet       _images;

    gpu::ShaderModule    _shader;
    gpu::PipelineLayout  _layout;
    gpu::ComputePipeline _pipeline;
};

} // namespace render
} // namespace ox
