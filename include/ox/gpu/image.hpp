#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/memory.hpp"

#include <cstdint>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class Image {
  public:
    enum class Type : std::uint32_t {
        D1 = VK_IMAGE_TYPE_1D,
        D2 = VK_IMAGE_TYPE_2D,
        D3 = VK_IMAGE_TYPE_3D,
    };

    enum class Layout : std::uint32_t {
        Undefined  = VK_IMAGE_LAYOUT_UNDEFINED,
        General    = VK_IMAGE_LAYOUT_GENERAL,
        PresentSrc = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    };

    enum class Format : std::uint32_t {
        R8g8b8a8Unorm      = VK_FORMAT_R8G8B8A8_UNORM,
        R16g16b16a16Sfloat = VK_FORMAT_R16G16B16A16_SFLOAT,
    };

    enum class Usage : std::uint32_t {
        Empty       = 0,
        TransferSrc = VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        TransferDst = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        Sampled     = VK_IMAGE_USAGE_SAMPLED_BIT,
        Storage     = VK_IMAGE_USAGE_STORAGE_BIT,
    };

    Image(
        const Device &device,
        Type          type,
        Format        format,
        Usage         usage,
        std::uint32_t width  = 1,
        std::uint32_t height = 1,
        std::uint32_t depth  = 1
    );
    ~Image();

    Image(const Image &)            = delete;
    Image &operator=(const Image &) = delete;

    std::uint64_t memorySize() const;
    std::uint32_t memoryTypeFilter() const;

    Type          type() const { return _type; }
    Format        format() const { return _format; }
    std::uint32_t width() const { return _width; }
    std::uint32_t height() const { return _height; }
    std::uint32_t depth() const { return _depth; }

    void bindMemory(const Memory &memory) const;

  private:
    friend Window;
    friend class CommandBuffer;
    friend class ImageView;

    Image(
        const Device &device,
        ::VkImage     image,
        Format        format,
        std::uint32_t width,
        std::uint32_t height,
        std::uint32_t depth
    );

    const Device &_device;

    ::VkImage _image;
    bool      _needsDestroy;

    Type          _type;
    Format        _format;
    std::uint32_t _width;
    std::uint32_t _height;
    std::uint32_t _depth;
};

inline constexpr Image::Usage operator|(Image::Usage lhs, Image::Usage rhs) {
    return static_cast<Image::Usage>(
        static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs)
    );
}

} // namespace gpu
} // namespace ox
