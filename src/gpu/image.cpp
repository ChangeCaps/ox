#include "ox/gpu/image.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

Image::Image(
    const Device &device,
    Type          type,
    Format        format,
    Usage         usage,
    std::uint32_t width,
    std::uint32_t height,
    std::uint32_t depth
) :
    _device{device},
    _needsDestroy{true},
    _type{type},
    _format{format},
    _width{width},
    _height{height},
    _depth{depth} {
    ::VkImageCreateInfo createInfo{
        .sType     = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .pNext     = nullptr,
        .flags     = 0,
        .imageType = static_cast<::VkImageType>(type),
        .format    = static_cast<::VkFormat>(format),
        .extent =
            {
                .width  = width,
                .height = height,
                .depth  = depth,
            },
        .mipLevels             = 1,
        .arrayLayers           = 1,
        .samples               = VK_SAMPLE_COUNT_1_BIT,
        .tiling                = VK_IMAGE_TILING_OPTIMAL,
        .usage                 = static_cast<::VkImageUsageFlags>(usage),
        .sharingMode           = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0,
        .pQueueFamilyIndices   = nullptr,
        .initialLayout         = VK_IMAGE_LAYOUT_UNDEFINED,
    };

    ensureSuccess(
        ::vkCreateImage(_device._device, &createInfo, nullptr, &_image)
    );
}

Image::Image(
    const Device &device,
    ::VkImage     image,
    Format        format,
    std::uint32_t width,
    std::uint32_t height,
    std::uint32_t depth
) :
    _device{device},
    _image{image},
    _needsDestroy{false},
    _type{Type::D2},
    _format{format},
    _width{width},
    _height{height},
    _depth{depth} {}

Image::~Image() {
    if (_needsDestroy && _image) {
        ::vkDestroyImage(_device._device, _image, nullptr);
    }
}

std::uint64_t Image::memorySize() const {
    ::VkMemoryRequirements memoryRequirements;

    ::vkGetImageMemoryRequirements(
        _device._device,
        _image,
        &memoryRequirements
    );

    return memoryRequirements.size;
}

std::uint32_t Image::memoryTypeFilter() const {
    ::VkMemoryRequirements memoryRequirements;

    ::vkGetImageMemoryRequirements(
        _device._device,
        _image,
        &memoryRequirements
    );

    return memoryRequirements.memoryTypeBits;
}

void Image::bindMemory(const Memory &memory) const {
    ensureSuccess(
        ::vkBindImageMemory(_device._device, _image, memory._memory, 0)
    );
}

} // namespace gpu
} // namespace ox
