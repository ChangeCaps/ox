#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/memory.hpp"

#include <memory>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class Image {
  public:
    enum class Layout {
        Undefined  = VK_IMAGE_LAYOUT_UNDEFINED,
        General    = VK_IMAGE_LAYOUT_GENERAL,
        PresentSrc = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    };

    ~Image();

    Image(const Image &)            = delete;
    Image &operator=(const Image &) = delete;

    const Memory &memory() const { return *_memory; }

  private:
    friend Window;
    friend class CommandBuffer;
    friend class ImageView;

    Image(
        const Device           &device,
        std::unique_ptr<Memory> memory,
        ::VkImage               image,
        bool                    needsDestroy
    );

    std::unique_ptr<Memory> _memory;
    bool                    _needsDestroy;

    const Device *_device;
    ::VkImage     _image;
};

} // namespace gpu
} // namespace ox
