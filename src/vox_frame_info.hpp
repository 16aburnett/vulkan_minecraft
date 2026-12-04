#pragma once

#include "vox_camera.hpp"
#include "vox_game_object.hpp"
#include "point_light.hpp"

#include <vulkan/vulkan.h>

namespace vox {

struct FrameInfo {
    int frameIndex;
    float frameTime;
    VkCommandBuffer commandBuffer;
    VoxCamera& camera;
    VkDescriptorSet globalDescriptorSet;
    // Storing a map to all the game objects so any system has access to all the game objects
    VoxGameObject::Map &gameObjects;
    std::vector<PointLight> &pointLights;
};

} // namespace vox