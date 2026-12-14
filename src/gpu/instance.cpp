#include "ox/gpu/instance.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"

#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <vector>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

namespace {

std::vector<VkExtensionProperties> availableInstanceExtensions() {
    std::uint32_t count = 0;
    ::vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr);

    std::vector<VkExtensionProperties> extensions{count};
    ::vkEnumerateInstanceExtensionProperties(
        nullptr,
        &count,
        extensions.data()
    );

    return extensions;
}

std::vector<const char *> requiredExtensions() {
    std::uint32_t count          = 0;
    auto          glfwExtensions = ::glfwGetRequiredInstanceExtensions(&count);

    std::vector<const char *>
        extensions = ox::gpu::Instance::requiredExtensions;

    for (std::uint32_t i = 0; i < count; i++) {
        extensions.emplace_back(glfwExtensions[i]);
    }

    return extensions;
}

std::vector<const char *> missingExtensions(
    const std::vector<VkExtensionProperties> &availableExtensions,
    const std::vector<const char *>          &requiredExtensions
) {
    std::vector<const char *> missingExtensions{};

    for (auto required : requiredExtensions) {
        bool found = false;

        for (auto available : availableExtensions) {
            found |= std::strcmp(available.extensionName, required) == 0;
        }

        if (!found) {
            missingExtensions.emplace_back(required);
        }
    }

    return missingExtensions;
}

std::vector<VkLayerProperties> availableLayers() {
    std::uint32_t count = 0;
    ::vkEnumerateInstanceLayerProperties(&count, nullptr);

    std::vector<VkLayerProperties> layers{count};
    ::vkEnumerateInstanceLayerProperties(&count, layers.data());

    return layers;
}

const std::vector<const char *> requiredLayers{
    "VK_LAYER_KHRONOS_validation",
};

bool areLayersAvailable(const std::vector<const char *> &requiredLayers) {
    auto availableLayers = ::availableLayers();

    for (auto required : requiredLayers) {
        bool found = false;

        for (auto available : availableLayers) {
            found |= std::strcmp(available.layerName, required) == 0;
        }

        if (!found)
            return false;
    }

    return true;
}

std::uint32_t physicalDeviceScore(
    ox::gpu::PhysicalDevice &device,
    ::VkPhysicalDevice       physicalDevice,
    ::VkSurfaceKHR           surface,
    std::uint32_t           *computeQueue,
    std::uint32_t           *presentQueue
) {
    std::uint32_t score = 1;

    bool hasCompute     = false;
    bool hasPresent     = false;

    std::uint32_t index = 0;
    for (auto &queueFamily : device.queueFamilies()) {
        if (queueFamily.queueFlags & VK_QUEUE_COMPUTE_BIT && !hasCompute) {
            hasCompute    = true;
            *computeQueue = index;
        }

        std::uint32_t presentSupport;
        ::vkGetPhysicalDeviceSurfaceSupportKHR(
            physicalDevice,
            index,
            surface,
            &presentSupport
        );

        if (presentSupport && !hasPresent) {
            hasPresent    = true;
            *presentQueue = index;
        }

        index++;
    }

    if (device.properties().deviceType ==
        VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
        score += 1000;
    }

    if (device.properties().deviceType ==
        VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
        score += 100;
    }

    auto availableExtensions = device.availableExtensions();
    auto missingExtensions   = ::missingExtensions(
        availableExtensions,
        ox::gpu::Device::requiredExtensions
    );

    if (!hasCompute || !hasPresent) {
        return 0;
    }

    return score;
}

} // namespace

namespace ox {
namespace gpu {

const std::vector<const char *> Instance::requiredExtensions{
    VK_KHR_SURFACE_EXTENSION_NAME,
};

Instance::Instance(const char *appName) {
    static bool isGlfwInitialized = false;

    if (!isGlfwInitialized) {
        ::glfwInit();
        isGlfwInitialized = true;
    }

    std::uint32_t apiVersion;
    ::vkEnumerateInstanceVersion(&apiVersion);

    if (apiVersion < VK_API_VERSION_1_3) {
        throw std::runtime_error{"no suitable version of Vulkan available"};
    }

    auto availableExtensions = ::availableInstanceExtensions();
    auto requiredExtensions  = ::requiredExtensions();
    auto missingExtensions   = ::missingExtensions(
        availableExtensions,
        requiredExtensions
    );

    if (!missingExtensions.empty()) {
        throw std::runtime_error{"required instance extensions not available"};
    }

    auto requiredLayers = ::requiredLayers;

    if (!areLayersAvailable(requiredLayers)) {
        requiredLayers.clear();
    }

    VkApplicationInfo applicationInfo{
        .sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext              = nullptr,
        .pApplicationName   = appName,
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName        = "ox",
        .engineVersion      = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion         = VK_API_VERSION_1_3,
    };

    VkInstanceCreateInfo createInfo{
        .sType             = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext             = nullptr,
        .flags             = 0,
        .pApplicationInfo  = &applicationInfo,
        .enabledLayerCount = static_cast<std::uint32_t>(requiredLayers.size()),
        .ppEnabledLayerNames   = requiredLayers.data(),
        .enabledExtensionCount = static_cast<std::uint32_t>(
            requiredExtensions.size()
        ),
        .ppEnabledExtensionNames = requiredExtensions.data(),
    };

    ensureSuccess(::vkCreateInstance(&createInfo, nullptr, &_instance));

    std::uint32_t count;
    ::vkEnumeratePhysicalDevices(_instance, &count, nullptr);

    std::vector<VkPhysicalDevice> physicalDevices{count};
    ::vkEnumeratePhysicalDevices(_instance, &count, physicalDevices.data());

    for (auto physicalDevice : physicalDevices) {
        _physicalDevices.push_back(PhysicalDevice{_instance, physicalDevice});
    }
}

Instance::~Instance() { vkDestroyInstance(_instance, nullptr); }

PhysicalDevice *Instance::findPreferredPhysicalDevice(
    std::uint32_t *computeQueue, std::uint32_t *presentQueue
) {
    std::int32_t  index    = -1;
    std::uint32_t maxScore = 0;

    ::glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    ::glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    GLFWwindow *window = ::glfwCreateWindow(1, 1, "", nullptr, nullptr);

    ::VkSurfaceKHR surface;
    ensureSuccess(
        ::glfwCreateWindowSurface(_instance, window, nullptr, &surface)
    );

    for (std::uint32_t i = 0; i < _physicalDevices.size(); i++) {
        auto score = physicalDeviceScore(
            _physicalDevices[i],
            _physicalDevices[i]._device,
            surface,
            computeQueue,
            presentQueue
        );

        if (score > maxScore) {
            maxScore = score;
            index    = i;
        }
    }

    ::vkDestroySurfaceKHR(_instance, surface, nullptr);
    ::glfwDestroyWindow(window);

    if (index != -1) {
        return &_physicalDevices[index];
    } else {
        return nullptr;
    }
}

} // namespace gpu
} // namespace ox
