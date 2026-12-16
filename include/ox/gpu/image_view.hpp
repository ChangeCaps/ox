#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/image.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class ImageView {
  public:
    ImageView(const Device &device, const Image &image, Image::Format format);
    ~ImageView();

    ImageView(const ImageView &)            = delete;
    ImageView &operator=(const ImageView &) = delete;

  private:
    friend class DescriptorSet;

    const Device &_device;

    ::VkImageView _imageView;
};

} // namespace gpu
} // namespace ox
