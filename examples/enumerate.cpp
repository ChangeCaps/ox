#include <iostream>
#include <stdexcept>

#include "ox/gpu/device.hpp"
#include "ox/gpu/instance.hpp"

int main() {
    ox::gpu::Instance instance{"enumerate"};

    std::cout << "Available physical devices:" << std::endl;

    for (auto device : instance.physicalDevices()) {
        std::cout << '\t' << device.properties().deviceName << std::endl;
    }

    std::cout << std::endl;

    auto physicalDevice = instance.findPreferredPhysicalDevice();

    if (physicalDevice == nullptr) {
        throw std::runtime_error{"valid device not found"};
    }

    std::cout << "Preferred physical devices:" << std::endl;
    std::cout << '\t' << physicalDevice->properties().deviceName << std::endl;

    ox::gpu::Device device{instance, *physicalDevice};
}
