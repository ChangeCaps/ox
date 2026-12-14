#include "ox/gpu/image.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/memory.hpp"

#include <memory>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

Image::Image(
    const Device &device, std::unique_ptr<Memory> memory, ::VkImage image
) :
    _memory{std::move(memory)},
    _device{&device},
    _image{image} {}

Image::~Image() { ::vkDestroyImage(_device->_device, _image, nullptr); }

} // namespace gpu
} // namespace ox
