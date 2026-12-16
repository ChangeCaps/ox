#pragma once

#include "ox/gpu/buffer.hpp"
#include "ox/gpu/coherent_memory.hpp"

namespace ox {
namespace gpu {

class CoherentBuffer : public Buffer {
  public:
    CoherentBuffer(
        const Device &device, std::uint64_t size, Buffer::Usage usage
    ) :
        Buffer{device, size, usage},
        _memory{device, *this, Memory::Properties::Empty} {}

    std::uint8_t *data() const { return _memory.data(); }

  private:
    CoherentMemory _memory;
};

} // namespace gpu
} // namespace ox
