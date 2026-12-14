#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/instance.hpp"

namespace ox {

class App {
  public:
    App(const char *);
    virtual ~App();

    const gpu::Instance &gpuInstance() const { return _gpuInstance; }
    const gpu::Device   &gpuDevice() const { return _gpuDevice; }

    void run();
    void quit();

    virtual void update() = 0;

  private:
    gpu::Instance _gpuInstance;
    gpu::Device   _gpuDevice;
    bool          _isRunning = false;
};

} // namespace ox
