#include "ox/gpu/image_view.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/image.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

ImageView::ImageView(const Device &device, const Image &image) :
    _device{device},
    _imageView{nullptr} {
    ::VkImageViewCreateInfo createInfo{
        .sType    = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .pNext    = nullptr,
        .flags    = 0,
        .image    = image._image,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format   = VK_FORMAT_B8G8R8A8_UNORM,
        .components =
            ::VkComponentMapping{
                .r = VK_COMPONENT_SWIZZLE_R,
                .g = VK_COMPONENT_SWIZZLE_G,
                .b = VK_COMPONENT_SWIZZLE_B,
                .a = VK_COMPONENT_SWIZZLE_A,
            },
        .subresourceRange = ::VkImageSubresourceRange{
            .aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1,
        },
    };

    ensureSuccess(
        ::vkCreateImageView(_device._device, &createInfo, nullptr, &_imageView)
    );
}

ImageView::~ImageView() {
    ::vkDestroyImageView(_device._device, _imageView, nullptr);
}

} // namespace gpu
} // namespace ox
