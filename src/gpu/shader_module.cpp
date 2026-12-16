#include "ox/gpu/shader_module.hpp"
#include "ox/gpu/exception.hpp"

#include <fstream>
#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

ShaderModule::ShaderModule(const Device &device, const char *path) :
    _device{device},
    _shaderModule{nullptr} {
    std::ifstream           file{path, std::ios::binary | std::ios::ate};
    std::ifstream::pos_type pos = file.tellg();

    std::vector<std::uint8_t> code(pos);

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char *>(code.data()), pos);

    VkShaderModuleCreateInfo createInfo{
        .sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext    = nullptr,
        .flags    = 0,
        .codeSize = code.size(),
        .pCode    = reinterpret_cast<std::uint32_t *>(code.data()),
    };

    ensureSuccess(
        ::vkCreateShaderModule(
            _device._device,
            &createInfo,
            nullptr,
            &_shaderModule
        )
    );
}

ShaderModule::~ShaderModule() {
    if (_shaderModule) {
        ::vkDestroyShaderModule(_device._device, _shaderModule, nullptr);
    }
}

} // namespace gpu
} // namespace ox
