#pragma once

#include "ox/gpu/device.hpp"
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

    bool shouldClose();

  private:
    const gpu::Instance     *_instance;
    const gpu::Device       *_device;
    GLFWwindow              *_window;
    VkSurfaceKHR             _surface;
    VkSwapchainKHR           _swapchain;
    VkSwapchainCreateInfoKHR _swapchainCreateInfo;
    std::vector<VkImage>     _swapchainImages;
};

} // namespace ox
