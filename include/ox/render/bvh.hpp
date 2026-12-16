#pragma once

#include "ox/gpu/array_buffer.hpp"
#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/descriptor_set.hpp"
#include "ox/gpu/descriptor_set_layout.hpp"
#include "ox/gpu/device.hpp"
#include "ox/render/scene.hpp"

namespace ox {
namespace render {

class Bvh {
  public:
    Bvh(const gpu::Device &device,
        std::uint32_t      maxDepth  = 16,
        std::uint32_t      maxLeaves = 1 << 16);

    std::uint32_t maxDepth() const { return _maxDepth; }
    std::uint32_t maxLeaves() const { return _maxLeaves; }

    const gpu::DescriptorSetLayout &descriptorSetLayout() const {
        return _descriptorSetLayout;
    }

    const gpu::DescriptorSet &descriptorSet() const { return _descriptorSet; }

    void build(const gpu::CommandBuffer &commandBuffer, const Scene &scene);

  private:
    struct NodeData {
        glm::vec3     min;
        std::uint32_t idx;
        glm::vec3     max;
        std::uint32_t end;
    };

    struct VolumeData {
        glm::mat4 matrix;
        glm::mat4 matrixInv;
    };

    void split(NodeData *parent, std::uint32_t *nodes, std::uint32_t depth);

    std::uint32_t _maxDepth;
    std::uint32_t _maxLeaves;

    gpu::ArrayBuffer<NodeData>   _nodeHostBuffer;
    gpu::ArrayBuffer<VolumeData> _volumeHostBuffer;

    gpu::Buffer _nodeDeviceBuffer;
    gpu::Buffer _volumeDeviceBuffer;

    gpu::Memory _nodeBufferMemory;
    gpu::Memory _volumeBufferMemory;

    gpu::DescriptorSetLayout _descriptorSetLayout;
    gpu::DescriptorSet       _descriptorSet;
};

} // namespace render
} // namespace ox
