#pragma once

#include "vox_camera.hpp"

#include <vulkan/vulkan.h>

namespace vox {

struct FrameInfo {
    int frameIndex;
    float frameTime;
    VkCommandBuffer commandBuffer;
    VoxCamera& camera;
    VkDescriptorSet globalDescriptorSet;
};

} // namespace vox