#include "ox/gpu/command_buffer.hpp"
#include "ox/gpu/compute_pipeline.hpp"
#include "ox/gpu/device.hpp"
#include "ox/gpu/exception.hpp"
#include "ox/gpu/pipeline_layout.hpp"

#include <cstdint>

#include <vulkan/vulkan_core.h>

namespace ox {
namespace gpu {

CommandBuffer::CommandBuffer(const Device &device) :
    _device{device},
    _commandPool{nullptr},
    _commandBuffer{nullptr} {
    ::VkCommandPoolCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT |
                 VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
        .queueFamilyIndex = _device._computeQueueIndex,
    };

    ensureSuccess(
        ::vkCreateCommandPool(
            _device._device,
            &createInfo,
            nullptr,
            &_commandPool
        )
    );

    ::VkCommandBufferAllocateInfo allocateInfo{
        .sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext              = nullptr,
        .commandPool        = _commandPool,
        .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };

    ensureSuccess(
        ::vkAllocateCommandBuffers(
            _device._device,
            &allocateInfo,
            &_commandBuffer
        )
    );
}

CommandBuffer::~CommandBuffer() {
    ::vkDestroyCommandPool(_device._device, _commandPool, nullptr);
}

void CommandBuffer::reset() const {
    ensureSuccess(::vkResetCommandBuffer(_commandBuffer, 0));
}

void CommandBuffer::begin() const {
    ::VkCommandBufferBeginInfo beginInfo{
        .sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .pNext            = nullptr,
        .flags            = 0,
        .pInheritanceInfo = nullptr,
    };

    ensureSuccess(::vkBeginCommandBuffer(_commandBuffer, &beginInfo));
}

void CommandBuffer::end() const {
    ensureSuccess(::vkEndCommandBuffer(_commandBuffer));
}

void CommandBuffer::bindComputePipeline(const ComputePipeline &pipeline) const {
    ::vkCmdBindPipeline(
        _commandBuffer,
        VK_PIPELINE_BIND_POINT_COMPUTE,
        pipeline._pipeline
    );
}

void CommandBuffer::bindDescriptorSet(
    const DescriptorSet  &descriptorSet,
    const PipelineLayout &layout,
    std::uint32_t         set
) const {
    ::vkCmdBindDescriptorSets(
        _commandBuffer,
        VK_PIPELINE_BIND_POINT_COMPUTE,
        layout._pipelineLayout,
        set,
        1,
        &descriptorSet._descriptorSet,
        0,
        nullptr
    );
}

void CommandBuffer::dispatch(
    std::uint32_t x, std::uint32_t y, std::uint32_t z
) const {
    ::vkCmdDispatch(_commandBuffer, x, y, z);
}

void CommandBuffer::copyBuffer(
    const Buffer &src,
    const Buffer &dst,
    std::uint64_t srcOffset,
    std::uint64_t dstOffset,
    std::uint64_t size
) const {
    ::VkBufferCopy region{
        .srcOffset = srcOffset,
        .dstOffset = dstOffset,
        .size      = size,
    };

    ::vkCmdCopyBuffer(_commandBuffer, src._buffer, dst._buffer, 1, &region);
}

void CommandBuffer::imageBarrier(
    const Image &image, Image::Layout oldLayout, Image::Layout newLayout
) const {
    ::VkImageMemoryBarrier2 imageBarrier{
        .sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .pNext               = nullptr,
        .srcStageMask        = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
        .srcAccessMask       = VK_ACCESS_2_NONE,
        .dstStageMask        = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
        .dstAccessMask       = VK_ACCESS_2_NONE,
        .oldLayout           = static_cast<VkImageLayout>(oldLayout),
        .newLayout           = static_cast<VkImageLayout>(newLayout),
        .srcQueueFamilyIndex = _device._computeQueueIndex,
        .dstQueueFamilyIndex = _device._computeQueueIndex,
        .image               = image._image,
        .subresourceRange{
            .aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1,
        },
    };

    ::VkDependencyInfo dependencyInfo{
        .sType                    = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .pNext                    = nullptr,
        .dependencyFlags          = 0,
        .memoryBarrierCount       = 0,
        .pMemoryBarriers          = nullptr,
        .bufferMemoryBarrierCount = 0,
        .pBufferMemoryBarriers    = nullptr,
        .imageMemoryBarrierCount  = 1,
        .pImageMemoryBarriers     = &imageBarrier,
    };

    ::vkCmdPipelineBarrier2(_commandBuffer, &dependencyInfo);
}

void CommandBuffer::imageClear(
    const Image &image, Image::Layout layout, float r, float g, float b, float a
) const {
    ::VkClearColorValue value{
        .float32{r, g, b, a},
    };

    ::VkImageSubresourceRange range{
        .aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel   = 0,
        .levelCount     = 1,
        .baseArrayLayer = 0,
        .layerCount     = 1,
    };

    ::vkCmdClearColorImage(
        _commandBuffer,
        image._image,
        static_cast<VkImageLayout>(layout),
        &value,
        1,
        &range
    );
}

} // namespace gpu
} // namespace ox
