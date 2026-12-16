#pragma once

#include "ox/gpu/device.hpp"

namespace ox {
namespace gpu {

class ShaderModule {
  public:
    ShaderModule(const Device &device, const char *path);
    ~ShaderModule();

    ShaderModule(const ShaderModule &)            = delete;
    ShaderModule &operator=(const ShaderModule &) = delete;

  private:
    friend class ComputePipeline;

    const Device &_device;

    ::VkShaderModule _shaderModule;
};

} // namespace gpu
} // namespace ox
