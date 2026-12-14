#include "ox/window.hpp"
#include "ox/app.hpp"
#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/fence.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"

class App : public ox::App {
  public:
    App() :
        ox::App{"hello"},
        _window{gpuInstance(), gpuDevice()},
        _fence{gpuDevice()},
        _commandBuffer{gpuDevice()},
        _layout(
            gpuDevice(),
            {
                {
                    .binding = 0,
                    .type    = ox::gpu::DescriptorType::StorageImage,
                    .count   = 1,
                },
            }
        ),
        _set{gpuDevice(), _layout} {}

    void update() override {
        auto &image = _window.aquireNextImage();

        ox::gpu::ImageView view{gpuDevice(), image};

        _commandBuffer.reset();
        _commandBuffer.begin();

        _commandBuffer.imageBarrier(
            image,
            ox::gpu::Image::Layout::Undefined,
            ox::gpu::Image::Layout::General
        );

        _commandBuffer.imageClear(
            image,
            ox::gpu::Image::Layout::General,
            1.0,
            0.5,
            0.0,
            1.0
        );

        _commandBuffer.imageBarrier(
            image,
            ox::gpu::Image::Layout::General,
            ox::gpu::Image::Layout::PresentSrc
        );

        _commandBuffer.end();

        gpuDevice().submit(_commandBuffer, _fence);

        _fence.wait();
        _fence.reset();

        _window.present(image);

        if (_window.shouldClose()) {
            quit();
        }
    }

  private:
    ox::Window             _window;
    ox::gpu::Fence         _fence;
    ox::gpu::CommandBuffer _commandBuffer;

    ox::gpu::DescriptorSetLayout _layout;
    ox::gpu::DescriptorSet       _set;
};

int main() {
    App app{};
    app.run();
}
