#pragma once

#include "vox_window.hpp"
#include "vox_pipeline.hpp"
#include "vox_device.hpp"
#include "vox_swap_chain.hpp"
#include "vox_model.hpp"
#include "vox_game_object.hpp"

#include <memory>
#include <vector>

namespace vox {

class FirstApp {
public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;

    FirstApp();
    ~FirstApp();

    FirstApp(const FirstApp &) = delete;
    FirstApp &operator=(const FirstApp &) = delete;

    void run();

private:
    void loadGameObjects();
    void createPipelineLayout();
    void createPipeline();
    void createCommandBuffers();
    void freeCommandBuffers();
    void drawFrame();
    void recreateSwapChain();
    void recordCommandBuffer(int imageIndex);
    void renderGameObjects(VkCommandBuffer commandBuffer);

    VoxWindow window{WIDTH, HEIGHT, "Vox Window"};
    VoxDevice device{window};
    std::unique_ptr<VoxSwapChain> swapChain;
    std::unique_ptr<VoxPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
    std::vector<VkCommandBuffer> commandBuffers;
    std::vector<VoxGameObject> gameObjects;
};

} // namespace vox