#pragma once

#include "ox/gpu/device.hpp"

namespace ox {
namespace gpu {

class Semaphore {
  public:
    Semaphore(const Device &device);
    ~Semaphore();

    Semaphore(const Semaphore &)            = delete;
    Semaphore &operator=(const Semaphore &) = delete;

  private:
    friend Window;
    friend Device;

    const Device &_device;

    ::VkSemaphore _semaphore;
};

} // namespace gpu
} // namespace ox
