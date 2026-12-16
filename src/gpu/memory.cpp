#include "ox/gpu/memory.hpp"
#include "ox/gpu/buffer.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/image.hpp"

#include <stdexcept>
#include <vulkan/vulkan_core.h>

namespace {

std::uint32_t findMemoryType(
    ::VkPhysicalDevice      physicalDevice,
    std::uint32_t           typeFilter,
    ::VkMemoryPropertyFlags properties
) {
    ::VkPhysicalDeviceMemoryProperties memoryProperties;
    ::vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memoryProperties);

    for (std::uint32_t i = 0; i < memoryProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i)) &&
            (memoryProperties.memoryTypes[i].propertyFlags & properties) ==
                properties) {
            return i;
        }
    }

    throw std::runtime_error{"suitable memory type not found"};
}

} // namespace

namespace ox {
namespace gpu {

Memory::Memory(
    const Device &device, const Buffer &buffer, Properties properties
) :
    Memory{device, buffer.memorySize(), buffer.memoryTypeFilter(), properties} {
    buffer.bindMemory(*this);
}

Memory::Memory(
    const Device &device, const Image &image, Properties properties
) :
    Memory{device, image.memorySize(), image.memoryTypeFilter(), properties} {
    image.bindMemory(*this);
}

Memory::Memory(
    const Device &device,
    std::uint64_t size,
    std::uint32_t typeFilter,
    Properties    properties
) :
    _device{device},
    _size{size},
    _memory{nullptr} {
    ::VkMemoryAllocateInfo allocateInfo{
        .sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .pNext           = nullptr,
        .allocationSize  = size,
        .memoryTypeIndex = findMemoryType(
            _device._physical,
            typeFilter,
            static_cast<::VkMemoryPropertyFlags>(properties)
        ),
    };

    ensureSuccess(
        ::vkAllocateMemory(_device._device, &allocateInfo, nullptr, &_memory)
    );
}

Memory::~Memory() {
    if (_memory) {
        ::vkFreeMemory(_device._device, _memory, nullptr);
    }
}

std::uint8_t *Memory::map() const {
    void *data;
    ensureSuccess(::vkMapMemory(_device._device, _memory, 0, _size, 0, &data));
    return static_cast<std::uint8_t *>(data);
}

void Memory::unmap() const { ::vkUnmapMemory(_device._device, _memory); }

} // namespace gpu
} // namespace ox
