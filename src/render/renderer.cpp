#include "ox/render/renderer.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/image_view.hpp"
#include "ox/gpu/memory.hpp"
#include "ox/render/scene.hpp"

#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace ox {
namespace render {

Renderer::Renderer(const gpu::Device &device) :
    _device{device},
    _tonemapper{device},
    _bvh{device},
    _imageAvailable{device},
    _renderComplete{device},
    _imageInFlight{device, true},
    _commandBuffer{device},
    _hdrImage{
        device,
        gpu::Image::Type::D2,
        gpu::Image::Format::R16g16b16a16Sfloat,
        gpu::Image::Usage::Storage,
        1,
        1,
    },
    _hdrImageMemory{device, _hdrImage, gpu::Memory::Properties::Empty},
    _hdrImageView{device, _hdrImage, _hdrImage.format()},
    _cameraBuffer{device},
    _debugBuffer{device},
    _renderTargetLayout{
        device,
        {
            {0, gpu::DescriptorType::StorageImage},
        }
    },
    _buffersLayout{
        device,
        {
            {0, gpu::DescriptorType::UniformBuffer},
            {1, gpu::DescriptorType::UniformBuffer},
        }
    },
    _renderTargetSet{device, _renderTargetLayout},
    _buffersSet{device, _buffersLayout},
    _renderShader{device, "out/shader/render.spv"},
    _renderLayout{
        device,
        {&_renderTargetLayout, &_buffersLayout, &_bvh.descriptorSetLayout()}
    },
    _renderPipeline{device, _renderLayout, _renderShader} {
    _buffersSet.setBuffer(0, _cameraBuffer);
    _buffersSet.setBuffer(1, _debugBuffer);
    _buffersSet.update();
}

void Renderer::render(const Scene &scene, Window &window) {
    _imageInFlight.wait();
    _imageInFlight.reset();

    auto          &image = window.aquireNextImage(&_imageAvailable, nullptr);
    gpu::ImageView imageView{_device, image, image.format()};

    if (image.width() != _hdrImage.width() ||
        image.height() != _hdrImage.height()) {
        resize(image.width(), image.height());
    }

    updateCamera(
        scene.camera,
        static_cast<std::float_t>(image.width()) /
            static_cast<std::float_t>(image.height())
    );

    _commandBuffer.reset();
    _commandBuffer.begin();

    _bvh.build(_commandBuffer, scene);

    _commandBuffer.imageBarrier(
        _hdrImage,
        gpu::Image::Layout::Undefined,
        gpu::Image::Layout::General
    );

    _commandBuffer.imageBarrier(
        image,
        gpu::Image::Layout::Undefined,
        gpu::Image::Layout::General
    );

    _commandBuffer.bindComputePipeline(_renderPipeline);
    _commandBuffer.bindDescriptorSet(_renderTargetSet, _renderLayout, 0);
    _commandBuffer.bindDescriptorSet(_buffersSet, _renderLayout, 1);
    _commandBuffer.bindDescriptorSet(_bvh.descriptorSet(), _renderLayout, 2);
    _commandBuffer.dispatch(image.width() / 16 + 1, image.height() / 16 + 1, 1);

    _tonemapper.tonemap(
        _commandBuffer,
        _hdrImageView,
        imageView,
        image.width(),
        image.height()
    );

    _commandBuffer.imageBarrier(
        image,
        gpu::Image::Layout::General,
        gpu::Image::Layout::PresentSrc
    );

    _commandBuffer.end();

    _device.submit(
        _commandBuffer,
        {&_imageAvailable},
        {&_renderComplete},
        &_imageInFlight
    );

    window.present({&_renderComplete});
}

void Renderer::updateCamera(const Camera &camera, std::float_t aspect) {
    glm::mat4 proj = glm::perspectiveLH(
        glm::radians(camera.fov),
        aspect,
        camera.near,
        camera.far
    );

    glm::mat4 view       = glm::inverse(camera.matrix);
    glm::mat4 viewProj   = proj * view;

    _cameraBuffer.data() = {
        .view        = view,
        .proj        = proj,
        .viewProj    = viewProj,

        .viewInv     = glm::inverse(view),
        .projInv     = glm::inverse(proj),
        .viewProjInv = glm::inverse(viewProj),
    };
}

void Renderer::resize(std::uint32_t width, std::uint32_t height) {
    _hdrImageMemory.~Memory();
    _hdrImageView.~ImageView();
    _hdrImage.~Image();

    new (&_hdrImage) gpu::Image{
        _device,
        gpu::Image::Type::D2,
        gpu::Image::Format::R16g16b16a16Sfloat,
        gpu::Image::Usage::Storage,
        width,
        height,
    };

    new (&_hdrImageMemory) gpu::Memory{
        _device,
        _hdrImage,
        gpu::Memory::Properties::Empty,
    };

    new (&_hdrImageView) gpu::ImageView{
        _device,
        _hdrImage,
        _hdrImage.format(),
    };

    _renderTargetSet.setImage(0, _hdrImageView, gpu::Image::Layout::General);
    _renderTargetSet.update();
}

} // namespace render
} // namespace ox
