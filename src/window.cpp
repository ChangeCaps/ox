#include "ox/window.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/instance.hpp"

#include <cstdint>
#include <stdexcept>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

namespace ox {

Window::Window(const gpu::Instance &instance, const gpu::Device &device) :
    _instance{&instance},
    _device{&device},
    _swapchain{nullptr} {
    ::glfwInit();
    ::glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    _window = ::glfwCreateWindow(640, 480, "title", nullptr, nullptr);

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
        .imageFormat     = VK_FORMAT_B8G8R8A8_UNORM,
        .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
        .imageExtent =
            VkExtent2D{
                .width  = 640,
                .height = 480,
            },
        .imageArrayLayers      = 1,
        .imageUsage            = VK_IMAGE_USAGE_STORAGE_BIT,
        .imageSharingMode      = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0,
        .pQueueFamilyIndices   = nullptr,
        .preTransform          = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha        = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode           = VK_PRESENT_MODE_FIFO_KHR,
        .clipped               = false,
        .oldSwapchain          = _swapchain,
    };

    recreateSwapchain();
}

Window::~Window() {
    ::vkDestroySurfaceKHR(_instance->_instance, _surface, nullptr);
    ::glfwDestroyWindow(_window);
}

void Window::recreateSwapchain() {
    ::vkCreateSwapchainKHR(
        _device->_device,
        &_swapchainCreateInfo,
        nullptr,
        &_swapchain
    );

    std::uint32_t imageCount;
    ::vkGetSwapchainImagesKHR(
        _device->_device,
        _swapchain,
        &imageCount,
        nullptr
    );

    _swapchainImages.resize(imageCount);
    ::vkGetSwapchainImagesKHR(
        _device->_device,
        _swapchain,
        &imageCount,
        nullptr
    );
}

bool Window::shouldClose() { return ::glfwWindowShouldClose(_window); }

void Window::pollEvents() { ::glfwPollEvents(); }

} // namespace ox
