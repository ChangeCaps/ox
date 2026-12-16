#include "ox/render/bvh.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/memory.hpp"
#include "ox/render/scene.hpp"

#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

enum class Axis { X, Y, Z };

struct Bounds {
    glm::vec3 min;
    glm::vec3 max;

    Bounds(glm::mat4 matrix) {
        glm::vec3 center = glm::vec3{matrix[3]};

        glm::vec3 extents{
            std::abs(matrix[0][0]) + std::abs(matrix[1][0]) +
                std::abs(matrix[2][0]),
            std::abs(matrix[0][1]) + std::abs(matrix[1][1]) +
                std::abs(matrix[2][1]),
            std::abs(matrix[0][2]) + std::abs(matrix[1][2]) +
                std::abs(matrix[2][2])
        };

        min = center - extents * 0.5f;
        max = center + extents * 0.5f;
    }
};

void chooseSplitAxis(
    glm::vec3 min, glm::vec3 max, Axis *axis, std::float_t *split
) {
    auto size    = max - min;
    auto center  = (max + min) / 2.0f;

    auto maxAxis = std::max(std::max(size.x, size.y), size.z);

    if (maxAxis == size.x) {
        *axis  = Axis::X;
        *split = center.x;
    } else if (maxAxis == size.y) {
        *axis  = Axis::Y;
        *split = center.y;
    } else {
        *axis  = Axis::Z;
        *split = center.z;
    }
}

std::float_t getAxisSplit(glm::vec3 center, Axis axis) {
    switch (axis) {
    case Axis::X:
        return center.x;

    case Axis::Y:
        return center.y;

    case Axis::Z:
        return center.z;
    };
}

} // namespace

namespace ox {
namespace render {

Bvh::Bvh(
    const gpu::Device &device, std::uint32_t maxDepth, std::uint32_t maxLeaves
) :
    _maxDepth{maxDepth},
    _maxLeaves{maxLeaves},
    _nodeHostBuffer{device, maxLeaves * 2, gpu::Buffer::Usage::TransferSrc},
    _volumeHostBuffer{device, maxLeaves, gpu::Buffer::Usage::TransferSrc},
    _nodeDeviceBuffer{
        device,
        _nodeHostBuffer.size(),
        gpu::Buffer::Usage::Storage | gpu::Buffer::Usage::TransferDst,
    },
    _volumeDeviceBuffer{
        device,
        _volumeHostBuffer.size(),
        gpu::Buffer::Usage::Storage | gpu::Buffer::Usage::TransferDst,
    },
    _nodeBufferMemory{
        device,
        _nodeDeviceBuffer,
        gpu::Memory::Properties::DeviceLocal,
    },
    _volumeBufferMemory{
        device,
        _volumeDeviceBuffer,
        gpu::Memory::Properties::DeviceLocal,
    },
    _descriptorSetLayout{
        device,
        {
            {0, gpu::DescriptorType::StorageBuffer},
            {1, gpu::DescriptorType::StorageBuffer},
        }
    },
    _descriptorSet{device, _descriptorSetLayout} {
    _descriptorSet.setBuffer(0, _nodeDeviceBuffer);
    _descriptorSet.setBuffer(1, _volumeDeviceBuffer);
    _descriptorSet.update();
}

void Bvh::build(const gpu::CommandBuffer &commandBuffer, const Scene &scene) {
    std::uint32_t nodes = 1;

    NodeData *root      = &_nodeHostBuffer.data()[0];
    root->min = glm::vec3{+std::numeric_limits<std::float_t>::infinity()};
    root->max = glm::vec3{-std::numeric_limits<std::float_t>::infinity()};
    root->idx = 0;
    root->end = 0;

    for (auto pair : scene.nodes()) {
        glm::mat4 matrix   = pair.second.matrix;

        VolumeData *volume = &_volumeHostBuffer.data()[root->end++];
        volume->matrix     = matrix;
        volume->matrixInv  = glm::inverse(matrix);

        Bounds bounds{matrix};
        root->min = glm::min(root->min, bounds.min);
        root->max = glm::max(root->max, bounds.max);
    }

    split(root, &nodes, 0);

    commandBuffer.copyBuffer(
        _nodeHostBuffer,
        _nodeDeviceBuffer,
        0,
        0,
        _nodeHostBuffer.size()
    );

    commandBuffer.copyBuffer(
        _volumeHostBuffer,
        _volumeDeviceBuffer,
        0,
        0,
        _volumeHostBuffer.size()
    );
}

void Bvh::split(NodeData *parent, std::uint32_t *nodes, std::uint32_t depth) {
    std::uint32_t idx = parent->idx;
    std::uint32_t end = parent->end;

    if (depth >= _maxDepth || (end - idx) <= 1) {
        return;
    }

    parent->idx = *nodes;
    parent->end = 0;

    Axis         axis;
    std::float_t split;
    chooseSplitAxis(parent->min, parent->max, &axis, &split);

    NodeData *aChild = &_nodeHostBuffer.data()[(*nodes)++];
    NodeData *bChild = &_nodeHostBuffer.data()[(*nodes)++];

    aChild->min = glm::vec3{+std::numeric_limits<std::float_t>::infinity()};
    aChild->max = glm::vec3{-std::numeric_limits<std::float_t>::infinity()};
    aChild->idx = idx;
    aChild->end = idx;

    bChild->min = glm::vec3{+std::numeric_limits<std::float_t>::infinity()};
    bChild->max = glm::vec3{-std::numeric_limits<std::float_t>::infinity()};
    bChild->idx = idx;
    bChild->end = end;

    for (std::uint32_t i = idx; i < end; i++) {
        auto      volume = &_volumeHostBuffer.data()[i];
        glm::vec3 center{volume->matrix[3]};

        bool      isSideA = getAxisSplit(center, axis) < split;
        NodeData *child   = isSideA ? aChild : bChild;

        Bounds bounds{volume->matrix};
        child->min = glm::min(child->min, bounds.min);
        child->max = glm::max(child->max, bounds.max);

        if (isSideA) {
            std::uint32_t swapIndex = child->end;
            std::swap(
                _volumeHostBuffer.data()[i],
                _volumeHostBuffer.data()[swapIndex]
            );
            aChild->end++;
            bChild->idx++;
        }
    }

    Bvh::split(aChild, nodes, depth + 1);
    Bvh::split(bChild, nodes, depth + 1);
}

} // namespace render
} // namespace ox
