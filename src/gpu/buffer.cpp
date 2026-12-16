#include "ox/gpu/buffer.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/memory.hpp"

#include <cstdint>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

Buffer::Buffer(const Device &device, std::uint64_t size, Usage usage) :
    _device{device},
    _size{size},
    _buffer{nullptr} {
    ::VkBufferCreateInfo createInfo{
        .sType                 = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext                 = nullptr,
        .flags                 = 0,
        .size                  = size,
        .usage                 = static_cast<::VkBufferUsageFlags>(usage),
        .sharingMode           = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0,
        .pQueueFamilyIndices   = nullptr,
    };

    ensureSuccess(
        ::vkCreateBuffer(_device._device, &createInfo, nullptr, &_buffer)
    );
}

Buffer::~Buffer() {
    if (_buffer) {
        ::vkDestroyBuffer(_device._device, _buffer, nullptr);
    }
}

std::uint64_t Buffer::memorySize() const {
    ::VkMemoryRequirements memoryRequirements;

    ::vkGetBufferMemoryRequirements(
        _device._device,
        _buffer,
        &memoryRequirements
    );

    return memoryRequirements.size;
}

std::uint32_t Buffer::memoryTypeFilter() const {
    ::VkMemoryRequirements memoryRequirements;

    ::vkGetBufferMemoryRequirements(
        _device._device,
        _buffer,
        &memoryRequirements
    );

    return memoryRequirements.memoryTypeBits;
}

void Buffer::bindMemory(const Memory &memory) const {
    ensureSuccess(
        ::vkBindBufferMemory(_device._device, _buffer, memory._memory, 0)
    );
}

} // namespace gpu
} // namespace ox
