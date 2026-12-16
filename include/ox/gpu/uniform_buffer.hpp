#pragma once

#include "ox/gpu/buffer.hpp"
#include "ox/gpu/coherent_buffer.hpp"
#include "ox/gpu/device.hpp"

namespace ox {
namespace gpu {

template <typename T> class UniformBuffer : public CoherentBuffer {
  public:
    UniformBuffer(const Device &device) :
        CoherentBuffer{device, sizeof(T), Buffer::Usage::Uniform} {}

    UniformBuffer(const Device &device, T data) :
        CoherentBuffer{device, sizeof(T), Buffer::Usage::Uniform, data} {}

    T &data() const { return *reinterpret_cast<T *>(CoherentBuffer::data()); }
};

} // namespace gpu
} // namespace ox
