#pragma once

#include "ox/gpu/device.hpp"
#include "ox/gpu/fence.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"
#include "ox/input.hpp"

#include <cmath>
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include <GLFW/glfw3.h>

namespace ox {

class Window {
  public:
    static void pollEvents();

    Window(
        const gpu::Instance &instance,
        const gpu::Device   &device,
        std::uint32_t        width  = 640,
        std::uint32_t        height = 480
    );
    ~Window();

    Window(const Window &)            = delete;
    Window &operator=(const Window &) = delete;

    void          recreateSwapchain();
    std::uint32_t width() const;
    std::uint32_t height() const;

    const Input<Key>    keys() const { return _keys; }
    const Input<Button> mouse() const { return _mouse; }
    glm::vec2           mousePosition() const { return _mousePosition; }
    glm::vec2           mouseDelta() const { return _mouseDelta; }

    void updateInput();

    const gpu::Image &
    aquireNextImage(const gpu::Semaphore *semaphore, const gpu::Fence *fence);

    void present(std::vector<const gpu::Semaphore *> waitSemaphores);

    bool shouldClose() const;

  private:
    static void keyCallback(
        GLFWwindow  *window,
        std::int32_t key,
        std::int32_t scancode,
        std::int32_t action,
        std::int32_t mods
    );

    static void cursorPositionCallback(
        GLFWwindow *window, std::double_t x, std::double_t y
    );

    static void mouseButtonCallback(
        GLFWwindow  *window,
        std::int32_t button,
        std::int32_t action,
        std::int32_t mods
    );

    const gpu::Instance &_instance;
    const gpu::Device   &_device;
    GLFWwindow          *_window;

    Input<Key>    _keys;
    Input<Button> _mouse;

    glm::vec2 _mousePreviousPosition;
    glm::vec2 _mousePosition;
    glm::vec2 _mouseDelta;

    VkSurfaceKHR                             _surface;
    VkSwapchainKHR                           _swapchain;
    VkSwapchainCreateInfoKHR                 _swapchainCreateInfo;
    std::vector<std::unique_ptr<gpu::Image>> _swapchainImages;
    std::uint32_t                            _aquiredImage;
};

} // namespace ox
