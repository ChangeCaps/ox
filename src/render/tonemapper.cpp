#include "ox/render/tonemapper.hpp"

namespace ox {
namespace render {

Tonemapper::Tonemapper(const gpu::Device &device) :
    _imagesLayout{
        device,
        {
            {
                .binding = 0,
                .type    = gpu::DescriptorType::StorageImage,
            },
            {
                .binding = 1,
                .type    = gpu::DescriptorType::StorageImage,
            },
        }
    },
    _images{device, _imagesLayout},
    _shader{device, "out/shader/tonemap.spv"},
    _layout{device, {&_imagesLayout}},
    _pipeline{device, _layout, _shader} {}

void Tonemapper::tonemap(
    const gpu::CommandBuffer &commandBuffer,
    const gpu::ImageView     &hdrImage,
    const gpu::ImageView     &sdrImage,
    std::uint32_t             width,
    std::uint32_t             height
) {
    _images.setImage(0, hdrImage, gpu::Image::Layout::General);
    _images.setImage(1, sdrImage, gpu::Image::Layout::General);
    _images.update();

    commandBuffer.bindComputePipeline(_pipeline);
    commandBuffer.bindDescriptorSet(_images, _layout, 0);
    commandBuffer.dispatch(width / 16 + 1, height / 16 + 1, 1);
}

} // namespace render
} // namespace ox
