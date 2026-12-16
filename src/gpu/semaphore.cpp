
#include "ox/gpu/semaphore.hpp"
#include "ox/gpu/exception.hpp"
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

Semaphore::Semaphore(const Device &device) :
    _device{device},
    _semaphore{nullptr} {
    ::VkSemaphoreCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0,
    };

    ensureSuccess(
        ::vkCreateSemaphore(_device._device, &createInfo, nullptr, &_semaphore)
    );
}

Semaphore::~Semaphore() {
    if (_semaphore) {
        ::vkDestroySemaphore(_device._device, _semaphore, nullptr);
    }
}

} // namespace gpu
} // namespace ox
