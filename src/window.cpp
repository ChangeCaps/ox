#include "ox/window.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"
#include "ox/gpu/semaphore.hpp"

#include <cstdint>
#include <glm/glm.hpp>
#include <limits>
#include <stdexcept>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

namespace {} // namespace

namespace ox {

void Window::pollEvents() { ::glfwPollEvents(); }

Window::Window(
    const gpu::Instance &instance,
    const gpu::Device   &device,
    std::uint32_t        width,
    std::uint32_t        height
) :
    _instance{instance},
    _device{device},
    _swapchain{nullptr} {
    ::glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    ::glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);

    _window = ::glfwCreateWindow(width, height, "Ox Window", nullptr, nullptr);
    ::glfwSetWindowUserPointer(_window, this);
    ::glfwSetKeyCallback(_window, keyCallback);
    ::glfwSetCursorPosCallback(_window, cursorPositionCallback);
    ::glfwSetMouseButtonCallback(_window, mouseButtonCallback);

    if (_window == nullptr) {
        throw std::runtime_error{"failed creating Window"};
    }

    gpu::ensureSuccess(
        ::glfwCreateWindowSurface(
            instance._instance,
            _window,
            nullptr,
            &_surface
        )
    );

    _swapchainCreateInfo = {
        .sType           = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .pNext           = nullptr,
        .flags           = 0,
        .surface         = _surface,
        .minImageCount   = 3,
        .imageFormat     = VK_FORMAT_R8G8B8A8_UNORM,
        .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
        .imageExtent =
            VkExtent2D{
                .width  = width,
                .height = height,
            },
        .imageArrayLayers      = 1,
        .imageUsage            = VK_IMAGE_USAGE_STORAGE_BIT,
        .imageSharingMode      = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0,
        .pQueueFamilyIndices   = nullptr,
        .preTransform          = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha        = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode           = VK_PRESENT_MODE_FIFO_KHR,
        .clipped               = VK_TRUE,
        .oldSwapchain          = nullptr,
    };

    recreateSwapchain();
}

Window::~Window() {
    ::vkDeviceWaitIdle(_device._device);

    ::vkDestroySwapchainKHR(_device._device, _swapchain, nullptr);
    ::vkDestroySurfaceKHR(_instance._instance, _surface, nullptr);
    ::glfwDestroyWindow(_window);
}

void Window::recreateSwapchain() {
    ::vkDeviceWaitIdle(_device._device);
    _swapchainCreateInfo.oldSwapchain = _swapchain;

    ::vkCreateSwapchainKHR(
        _device._device,
        &_swapchainCreateInfo,
        nullptr,
        &_swapchain
    );

    ::vkDestroySwapchainKHR(
        _device._device,
        _swapchainCreateInfo.oldSwapchain,
        nullptr
    );

    std::uint32_t imageCount;
    ::vkGetSwapchainImagesKHR(
        _device._device,
        _swapchain,
        &imageCount,
        nullptr
    );

    std::vector<VkImage> images{imageCount};
    ::vkGetSwapchainImagesKHR(
        _device._device,
        _swapchain,
        &imageCount,
        images.data()
    );

    _swapchainImages.clear();

    for (auto image : images) {
        _swapchainImages.emplace_back(new gpu::Image{
            _device,
            image,
            static_cast<gpu::Image::Format>(_swapchainCreateInfo.imageFormat),
            _swapchainCreateInfo.imageExtent.width,
            _swapchainCreateInfo.imageExtent.height,
            1,
        });
    }
}

std::uint32_t Window::width() const {
    return _swapchainCreateInfo.imageExtent.width;
}

std::uint32_t Window::height() const {
    return _swapchainCreateInfo.imageExtent.height;
}

void Window::updateInput() {
    _keys.update();
    _mousePreviousPosition = _mousePosition;
    _mouseDelta            = glm::vec2{0.0};
}

const gpu::Image &Window::aquireNextImage(
    const gpu::Semaphore *semaphore, const gpu::Fence *fence
) {
    std::int32_t width, height;
    ::glfwGetWindowSize(_window, &width, &height);

    if (_swapchainCreateInfo.imageExtent.width !=
            static_cast<std::uint32_t>(width) ||
        _swapchainCreateInfo.imageExtent.height !=
            static_cast<std::uint32_t>(height)) {
        _swapchainCreateInfo.imageExtent.width  = width;
        _swapchainCreateInfo.imageExtent.height = height;

        recreateSwapchain();
    }

    gpu::ensureSuccess(
        ::vkAcquireNextImageKHR(
            _device._device,
            _swapchain,
            std::numeric_limits<std::uint64_t>::max(),
            semaphore ? semaphore->_semaphore : nullptr,
            fence ? fence->_fence : nullptr,
            &_aquiredImage
        )
    );

    return *_swapchainImages[_aquiredImage];
}

void Window::present(std::vector<const gpu::Semaphore *> waitSemaphores) {

    std::vector<::VkSemaphore> vkWaitSemaphores{};

    for (auto semaphore : waitSemaphores) {
        vkWaitSemaphores.emplace_back(semaphore->_semaphore);
    }

    VkPresentInfoKHR presentInfo{
        .sType              = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .pNext              = nullptr,
        .waitSemaphoreCount = static_cast<std::uint32_t>(
            vkWaitSemaphores.size()
        ),
        .pWaitSemaphores = vkWaitSemaphores.data(),
        .swapchainCount  = 1,
        .pSwapchains     = &_swapchain,
        .pImageIndices   = &_aquiredImage,
        .pResults        = nullptr,
    };

    auto result = ::vkQueuePresentKHR(_device._presentQueue, &presentInfo);

    vkDeviceWaitIdle(_device._device);

    if (result == VK_ERROR_OUT_OF_DATE_KHR) {
        recreateSwapchain();
    }
}

bool Window::shouldClose() const { return ::glfwWindowShouldClose(_window); }

void Window::keyCallback(
    GLFWwindow  *handle,
    std::int32_t key,
    std::int32_t scancode,
    std::int32_t action,
    std::int32_t mods
) {
    (void)scancode;
    (void)mods;

    auto window = reinterpret_cast<Window *>(
        ::glfwGetWindowUserPointer(handle)
    );

    switch (action) {
    case GLFW_PRESS: {
        window->_keys.press(static_cast<Key>(key));
        break;
    }

    case GLFW_RELEASE: {
        window->_keys.release(static_cast<Key>(key));
        break;
    }

    default: {
        break;
    }
    }
}

void Window::cursorPositionCallback(
    GLFWwindow *handle, std::double_t x, std::double_t y

) {
    auto window = reinterpret_cast<Window *>(
        ::glfwGetWindowUserPointer(handle)
    );

    window->_mousePosition = glm::vec2{x, y};
    window->_mouseDelta    = window->_mousePosition -
                          window->_mousePreviousPosition;
}

void Window::mouseButtonCallback(
    GLFWwindow  *handle,
    std::int32_t button,
    std::int32_t action,
    std::int32_t mods

) {
    (void)mods;

    auto window = reinterpret_cast<Window *>(
        ::glfwGetWindowUserPointer(handle)
    );

    switch (action) {
    case GLFW_PRESS: {
        window->_mouse.press(static_cast<Button>(button));
        break;
    }

    case GLFW_RELEASE: {
        window->_mouse.release(static_cast<Button>(button));
        break;
    }

    default: {
        break;
    }
    }
}

} // namespace ox
