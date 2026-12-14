#pragma once

#include "ox/gpu/device.hpp"

namespace ox {
namespace gpu {

class Fence {
  public:
    Fence(const Device &device, bool isSignalled = false);
    ~Fence();

    Fence(const Fence &)            = delete;
    Fence &operator=(const Fence &) = delete;

    void wait() const;
    void reset() const;

  private:
    friend Window;
    friend Device;

    const Device &_device;
    ::VkFence     _fence;
};

} // namespace gpu
} // namespace ox
