#include "ox/window.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/image.hpp"
#include "ox/gpu/instance.hpp"
#include "ox/gpu/memory.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

namespace ox {

struct SwapchainImageMemory : gpu::Memory {
    SwapchainImageMemory(std::uint32_t index) : index{index} {}

    std::uint32_t index;
};

void Window::pollEvents() { ::glfwPollEvents(); }

Window::Window(const gpu::Instance &instance, const gpu::Device &device) :
    _instance{instance},
    _device{device},
    _swapchain{nullptr},
    _inFlightFence{device} {
    ::glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    ::glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    ::glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);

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
        .imageArrayLayers = 1,
        .imageUsage       = VK_IMAGE_USAGE_STORAGE_BIT |
                      VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .imageSharingMode      = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0,
        .pQueueFamilyIndices   = nullptr,
        .preTransform          = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha        = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode           = VK_PRESENT_MODE_FIFO_KHR,
        .clipped               = VK_TRUE,
        .oldSwapchain          = _swapchain,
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
    ::vkCreateSwapchainKHR(
        _device._device,
        &_swapchainCreateInfo,
        nullptr,
        &_swapchain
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

    std::uint32_t index = 0;
    for (auto image : images) {
        std::unique_ptr<gpu::Memory> memory{new SwapchainImageMemory{index}};

        _swapchainImages.push_back(
            std::unique_ptr<gpu::Image>(new gpu::Image{
                _device,
                std::move(memory),
                image,
                false,
            })
        );

        index++;
    }
}

const gpu::Image &Window::aquireNextImage() const {
    std::uint32_t imageIndex = 0;

    gpu::ensureSuccess(
        ::vkAcquireNextImageKHR(
            _device._device,
            _swapchain,
            std::numeric_limits<std::uint64_t>::max(),
            nullptr,
            _inFlightFence._fence,
            &imageIndex
        )
    );

    _inFlightFence.wait();
    _inFlightFence.reset();

    return *_swapchainImages[imageIndex];
}

void Window::present(const gpu::Image &image) const {
    auto swapchainMemory = dynamic_cast<const SwapchainImageMemory *>(
        &image.memory()
    );

    if (swapchainMemory == nullptr) {
        throw std::runtime_error{""};
    }

    VkPresentInfoKHR presentInfo{
        .sType              = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .pNext              = nullptr,
        .waitSemaphoreCount = 0,
        .pWaitSemaphores    = nullptr,
        .swapchainCount     = 1,
        .pSwapchains        = &_swapchain,
        .pImageIndices      = &swapchainMemory->index,
        .pResults           = nullptr,
    };

    gpu::ensureSuccess(
        ::vkQueuePresentKHR(_device._presentQueue, &presentInfo)
    );
}

bool Window::shouldClose() const { return ::glfwWindowShouldClose(_window); }

} // namespace ox
