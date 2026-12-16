#pragma once

#include "ox/gpu/device.hpp"

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

class Memory {
  public:
    enum class Properties {
        Empty        = 0,
        DeviceLocal  = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        HostVisible  = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
        HostCoherent = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        HostCached   = VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
    };

    Memory(
        const Device &device, const class Buffer &buffer, Properties properties
    );

    Memory(
        const Device &device, const class Image &image, Properties properties
    );

    Memory(
        const Device &device,
        std::uint64_t size,
        std::uint32_t typeFilter,
        Properties    properties
    );
    ~Memory();

    Memory(const Memory &)            = delete;
    Memory &operator=(const Memory &) = delete;

    std::uint64_t size() const { return _size; }

    std::uint8_t *map() const;
    void          unmap() const;

  private:
    friend class Buffer;
    friend class Image;

    const Device &_device;

    std::uint64_t _size;

    ::VkDeviceMemory _memory;
};

inline constexpr Memory::Properties
operator|(Memory::Properties lhs, Memory::Properties rhs) {
    return static_cast<Memory::Properties>(
        static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs)
    );
}

} // namespace gpu
} // namespace ox
