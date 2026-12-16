#include "ox/app.hpp"
#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/compute_pipeline.hpp"
#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"
#include "ox/gpu/pipeline_layout.hpp"
#include "ox/gpu/semaphore.hpp"
#include "ox/gpu/shader_module.hpp"
#include "ox/gpu/uniform_buffer.hpp"
#include "ox/window.hpp"

class App : public ox::App {
  public:
    App() :
        ox::App{"hello"},
        _window{gpuInstance(), gpuDevice()},
        _imageAvailable{gpuDevice()},
        _renderingDone{gpuDevice()},
        _commandBuffer{gpuDevice()},
        _uniforms{gpuDevice(), 0.0},
        _descriptorSetLayout{
            gpuDevice(),
            {
                {
                    .binding = 0,
                    .type    = ox::gpu::DescriptorType::StorageImage,
                },
                {
                    .binding = 1,
                    .type    = ox::gpu::DescriptorType::UniformBuffer,
                },
            }
        },
        _descriptorSet{gpuDevice(), _descriptorSetLayout},
        _shader(gpuDevice(), "out/shader/mandelbrot.spv"),
        _pipelineLayout{gpuDevice(), {&_descriptorSetLayout}},
        _pipeline{gpuDevice(), _pipelineLayout, _shader} {
        _uniforms.data() = 0.0;
    }

    void update(double delta) override {
        _uniforms.data() += delta;

        auto &image = _window.aquireNextImage(&_imageAvailable, nullptr);
        ox::gpu::ImageView view{gpuDevice(), image, image.format()};

        _descriptorSet.setImage(0, view, ox::gpu::Image::Layout::General);
        _descriptorSet.setBuffer(1, _uniforms, 0, _uniforms.size());
        _descriptorSet.update();

        _commandBuffer.reset();
        _commandBuffer.begin();

        _commandBuffer.imageBarrier(
            image,
            ox::gpu::Image::Layout::Undefined,
            ox::gpu::Image::Layout::General
        );

        _commandBuffer.bindComputePipeline(_pipeline);
        _commandBuffer.bindDescriptorSet(_descriptorSet, _pipelineLayout, 0);
        _commandBuffer
            .dispatch(_window.width() / 16 + 1, _window.height() / 16 + 1, 1);

        _commandBuffer.imageBarrier(
            image,
            ox::gpu::Image::Layout::General,
            ox::gpu::Image::Layout::PresentSrc
        );

        _commandBuffer.end();

        gpuDevice().submit(
            _commandBuffer,
            {&_imageAvailable},
            {&_renderingDone},
            nullptr
        );

        _window.present({&_renderingDone});

        if (_window.shouldClose()) {
            quit();
        }
    }

  private:
    ox::Window             _window;
    ox::gpu::Semaphore     _imageAvailable;
    ox::gpu::Semaphore     _renderingDone;
    ox::gpu::CommandBuffer _commandBuffer;

    ox::gpu::UniformBuffer<float> _uniforms;

    ox::gpu::DescriptorSetLayout _descriptorSetLayout;
    ox::gpu::DescriptorSet       _descriptorSet;
    ox::gpu::ShaderModule        _shader;
    ox::gpu::PipelineLayout      _pipelineLayout;
    ox::gpu::ComputePipeline     _pipeline;
};

int main() {
    App app{};
    app.run();
}
