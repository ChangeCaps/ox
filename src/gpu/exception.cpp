#include <vulkan/vk_enum_string_helper.h>

#include <stdexcept>

#include "ox/gpu/exception.hpp"

namespace ox {
namespace gpu {

void ensureSuccess(VkResult result) {
    if (result != VK_SUCCESS) {
        throw std::runtime_error{string_VkResult(result)};
    }
}

} // namespace gpu
} // namespace ox
