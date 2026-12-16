#pragma once

#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/image_view.hpp"
#include "ox/gpu/instance.hpp"
#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/semaphore.hpp"
#include "ox/gpu/shader_module.hpp"
#include "ox/gpu/uniform_buffer.hpp"
#include "ox/render/bvh.hpp"
#include "ox/render/camera.hpp"
#include "ox/render/scene.hpp"
#include "ox/render/tonemapper.hpp"
#include "ox/window.hpp"

#include <cstdint>

#include <glm/glm.hpp>

namespace ox {
namespace render {

class Renderer {
  public:
    Renderer(const gpu::Device &device);

    void render(const Scene &scene, Window &window);

  private:
    void updateCamera(const Camera &camera, std::float_t aspect);
    void resize(std::uint32_t width, std::uint32_t height);

    const gpu::Device &_device;

    Tonemapper _tonemapper;
    Bvh        _bvh;

    gpu::Semaphore     _imageAvailable;
    gpu::Semaphore     _renderComplete;
    gpu::Fence         _imageInFlight;
    gpu::CommandBuffer _commandBuffer;

    gpu::Image     _hdrImage;
    gpu::Memory    _hdrImageMemory;
    gpu::ImageView _hdrImageView;

    struct CameraUniforms {
        glm::mat4 view;
        glm::mat4 proj;
        glm::mat4 viewProj;

        glm::mat4 viewInv;
        glm::mat4 projInv;
        glm::mat4 viewProjInv;
    };

    struct DebugUniforms {
        std::uint32_t flags;
    };

    gpu::UniformBuffer<CameraUniforms> _cameraBuffer;
    gpu::UniformBuffer<DebugUniforms>  _debugBuffer;

    gpu::DescriptorSetLayout _renderTargetLayout;
    gpu::DescriptorSetLayout _buffersLayout;

    gpu::DescriptorSet _renderTargetSet;
    gpu::DescriptorSet _buffersSet;

    gpu::ShaderModule    _renderShader;
    gpu::PipelineLayout  _renderLayout;
    gpu::ComputePipeline _renderPipeline;
};

} // namespace render
} // namespace ox
