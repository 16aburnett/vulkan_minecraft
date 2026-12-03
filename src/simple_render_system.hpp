#pragma once

#include "vox_pipeline.hpp"
#include "vox_device.hpp"
#include "vox_game_object.hpp"
#include "vox_camera.hpp"
#include "vox_frame_info.hpp"

#include <memory>
#include <vector>

namespace vox {

class SimpleRenderSystem {
public:
    SimpleRenderSystem(VoxDevice &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
    ~SimpleRenderSystem();

    SimpleRenderSystem(const SimpleRenderSystem &) = delete;
    SimpleRenderSystem &operator=(const SimpleRenderSystem &) = delete;
    void renderGameObjects(FrameInfo &frameInfo, std::vector<VoxGameObject> &gameObjects);

private:
    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
    void createPipeline(VkRenderPass renderPass);

    VoxDevice& device;
    std::unique_ptr<VoxPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
};

} // namespace vox