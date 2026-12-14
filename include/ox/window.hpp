#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/fence.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"

#include <GLFW/glfw3.h>

namespace ox {

class Window {
  public:
    static void pollEvents();

    Window(const gpu::Instance &instance, const gpu::Device &device);
    ~Window();

    Window(const Window &)            = delete;
    Window &operator=(const Window &) = delete;

    void recreateSwapchain();

    const gpu::Image &aquireNextImage() const;
    void              present(const gpu::Image &image) const;

    bool shouldClose() const;

  private:
    const gpu::Instance &_instance;
    const gpu::Device   &_device;
    GLFWwindow          *_window;

    VkSurfaceKHR                             _surface;
    VkSwapchainKHR                           _swapchain;
    VkSwapchainCreateInfoKHR                 _swapchainCreateInfo;
    std::vector<std::unique_ptr<gpu::Image>> _swapchainImages;

    gpu::Fence _inFlightFence;
};

} // namespace ox
