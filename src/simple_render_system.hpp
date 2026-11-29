#pragma once

#include "vox_pipeline.hpp"
#include "vox_device.hpp"
#include "vox_game_object.hpp"
#include "vox_camera.hpp"

#include <memory>
#include <vector>

namespace vox {

class SimpleRenderSystem {
public:
    SimpleRenderSystem(VoxDevice &device, VkRenderPass renderPass);
    ~SimpleRenderSystem();

    SimpleRenderSystem(const SimpleRenderSystem &) = delete;
    SimpleRenderSystem &operator=(const SimpleRenderSystem &) = delete;
    void renderGameObjects(VkCommandBuffer commandBuffer, std::vector<VoxGameObject> &gameObjects, const VoxCamera &camera);

private:
    void createPipelineLayout();
    void createPipeline(VkRenderPass renderPass);

    VoxDevice& device;
    std::unique_ptr<VoxPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
};

} // namespace vox