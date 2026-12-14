#include "ox/gpu/fence.hpp"
#include "ox/gpu/exception.hpp"

#include <limits>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

Fence::Fence(const Device &device, bool isSignalled) :
    _device{device},
    _fence{nullptr} {
    ::VkFenceCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .pNext = nullptr,
        .flags = isSignalled ? VK_FENCE_CREATE_SIGNALED_BIT : 0u,
    };

    ensureSuccess(
        ::vkCreateFence(_device._device, &createInfo, nullptr, &_fence)
    );
}

Fence::~Fence() { ::vkDestroyFence(_device._device, _fence, nullptr); }

void Fence::wait() const {
    ensureSuccess(
        ::vkWaitForFences(
            _device._device,
            1,
            &_fence,
            VK_TRUE,
            std::numeric_limits<std::uint64_t>::max()
        )
    );
}

void Fence::reset() const {
    ensureSuccess(::vkResetFences(_device._device, 1, &_fence));
}

} // namespace gpu
} // namespace ox
