#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/instance.hpp"

#include <chrono>
#include <cmath>

namespace ox {

class App {
  public:
    App(const char *);
    virtual ~App();

    const gpu::Instance &gpuInstance() const { return _gpuInstance; }
    const gpu::Device   &gpuDevice() const { return _gpuDevice; }

    void run();
    void quit();

    virtual void update(std::float_t delta) { (void)delta; }

  private:
    std::chrono::time_point<std::chrono::steady_clock> _startTime;
    std::chrono::time_point<std::chrono::steady_clock> _previousFrame;

    gpu::Instance _gpuInstance;
    gpu::Device   _gpuDevice;
    bool          _isRunning = false;
};

} // namespace ox
