#pragma once

#include "ox/gpu/buffer.hpp"
#include "ox/gpu/memory.hpp"

#include <cstdint>

namespace ox {
namespace gpu {

class CoherentMemory : public Memory {
  public:
    CoherentMemory(
        const Device &device, const Buffer &buffer, Properties properties
    ) :
        CoherentMemory{
            device, buffer.memorySize(), buffer.memoryTypeFilter(), properties
        } {
        buffer.bindMemory(*this);
    }

    CoherentMemory(
        const Device &device,
        std::uint64_t size,
        std::uint32_t typeFilter,
        Properties    properties
    ) :
        Memory{
            device,
            size,
            typeFilter,
            properties | Properties::HostVisible | Properties::HostCoherent |
                Properties::HostCached
        } {
        _data = map();
    }

    ~CoherentMemory() { unmap(); }

    CoherentMemory(const CoherentMemory &)            = delete;
    CoherentMemory &operator=(const CoherentMemory &) = delete;

    std::uint8_t *data() const { return _data; }

  private:
    std::uint8_t *_data;
};

} // namespace gpu
} // namespace ox
