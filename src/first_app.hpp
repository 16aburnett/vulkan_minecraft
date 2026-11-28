#pragma once

#include "vox_window.hpp"
#include "vox_pipeline.hpp"
#include "vox_device.hpp"
#include "vox_swap_chain.hpp"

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
    void createPipelineLayout();
    void createPipeline();
    void createCommandBuffers();
    void drawFrame();

    VoxWindow window{WIDTH, HEIGHT, "Vox Window"};
    VoxDevice device{window};
    VoxSwapChain swapChain{device, window.getExtent()};
    std::unique_ptr<VoxPipeline> pipeline;
    VkPipelineLayout pipelineLayout;
    std::vector<VkCommandBuffer> commandBuffers;
};

} // namespace vox