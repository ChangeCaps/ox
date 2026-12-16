#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/memory.hpp"

#include <cstdint>

namespace ox {
namespace gpu {

class Buffer {
  public:
    enum class Usage {
        Empty       = 0,
        TransferSrc = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        TransferDst = VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        Uniform     = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
        Storage     = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
    };

    Buffer(const Device &device, std::uint64_t size, Usage usage);
    ~Buffer();

    Buffer(const Buffer &)            = delete;
    Buffer &operator=(const Buffer &) = delete;

    std::uint64_t size() const { return _size; }

    std::uint64_t memorySize() const;
    std::uint32_t memoryTypeFilter() const;

    void bindMemory(const Memory &memory) const;

  private:
    friend class DescriptorSet;
    friend class CommandBuffer;

    const Device &_device;

    std::uint64_t _size;

    ::VkBuffer _buffer;
};

inline constexpr Buffer::Usage operator|(Buffer::Usage lhs, Buffer::Usage rhs) {
    return static_cast<Buffer::Usage>(
        static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs)
    );
}

} // namespace gpu
} // namespace ox
