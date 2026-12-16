#pragma once

#include "ox/gpu/coherent_buffer.hpp"

namespace ox {
namespace gpu {

template <typename T> class ArrayBuffer : public CoherentBuffer {
  public:
    ArrayBuffer(const Device &device, std::uint64_t size, Buffer::Usage usage) :
        CoherentBuffer{device, size * sizeof(T), usage} {}

    T *data() { return reinterpret_cast<T *>(CoherentBuffer::data()); }
};

} // namespace gpu
} // namespace ox
