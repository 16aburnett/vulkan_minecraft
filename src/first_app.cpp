#include "first_app.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <array>
#include <stdexcept>

namespace vox {

// Push constants
// + quick to implement
// + high performance for frequently updating data
// - limited in size (typically 128 bytes)
// - tied to draw calls, making aggregation of draw calls difficult/impossible
// Most common use case is to pass transformation matrices or other small pieces of frequently changing data to shaders.
// Note: The color member is aligned to 16 bytes to satisfy Vulkan's std140 layout requirements for push constants.
struct SimplePushConstantData {
    glm::mat2 transform{1.0f};
    glm::vec2 offset;
    alignas(16) glm::vec3 color;
};

FirstApp::FirstApp() {
    loadGameObjects();
    createPipelineLayout();
    recreateSwapChain();
    createCommandBuffers();
}

FirstApp::~FirstApp() {
    vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
}

void FirstApp::run() {
    while (!window.shouldClose()) {
        glfwPollEvents();
        drawFrame();
    }

    // Wait for the device to finish all operations before exiting to ensure proper cleanup.
    vkDeviceWaitIdle(device.device());
}

VoxModel::Vertex midpoint(const VoxModel::Vertex& a, const VoxModel::Vertex& b) {
    return {{(a.position[0] + b.position[0]) / 2.0f, (a.position[1] + b.position[1]) / 2.0f}, {(a.color[0] + b.color[0]) / 2.0f, (a.color[1] + b.color[1]) / 2.0f, (a.color[2] + b.color[2]) / 2.0f}};
}

void generateSierpinskiTriangleVertices(int depth, std::vector<VoxModel::Vertex>& vertices) {
    if (depth == 0) {
        return;
    }

    std::vector<VoxModel::Vertex> newVertices;
    for (int i = static_cast<int>(vertices.size()) - 3; i >= 0; i -= 3) {
        const auto& a = vertices[i];
        const auto& b = vertices[i + 1];
        const auto& c = vertices[i + 2];

        auto ab = midpoint(a, b);
        auto bc = midpoint(b, c);
        auto ca = midpoint(c, a);

        newVertices.push_back(a);
        newVertices.push_back(ab);
        newVertices.push_back(ca);

        newVertices.push_back(b);
        newVertices.push_back(bc);
        newVertices.push_back(ab);

        newVertices.push_back(c);
        newVertices.push_back(ca);
        newVertices.push_back(bc);
    }

    vertices = std::move(newVertices);
    generateSierpinskiTriangleVertices(depth - 1, vertices);
}

void FirstApp::loadGameObjects() {
    std::vector<VoxModel::Vertex> vertices = {
        {{ 0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}}
    };
    generateSierpinskiTriangleVertices(5, vertices);
    auto model = std::make_shared<VoxModel>(device, vertices);
    VoxGameObject triangle = VoxGameObject::createGameObject();
    triangle.model = model;
    triangle.color = {1.0f, 1.0f, 1.0f};
    triangle.transform2d.translation = {0.2f, 0.0f};
    triangle.transform2d.scale = {2.0f, 0.5f};
    triangle.transform2d.rotation = 0.25f * glm::two_pi<float>();
    gameObjects.push_back(std::move(triangle));
}

void FirstApp::createPipelineLayout() {

    VkPushConstantRange pushConstantRange{};
    // Signifies that we want the constants available for both vertex and fragment shaders.
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(SimplePushConstantData);

    // Pipeline set layout is used to pass data to shaders, such as uniform buffers and textures.
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create pipeline layout!");
    }
}

void FirstApp::createPipeline() {
    assert(swapChain != nullptr && "Swap chain must be initialized before creating pipeline.");
    assert(pipelineLayout != VK_NULL_HANDLE && "Pipeline layout must be created before creating pipeline.");

    PipelineConfigInfo pipelineConfig{};
    VoxPipeline::defaultPipelineConfigInfo(pipelineConfig);
    // Render pass describes the attachments, subpasses, and dependencies used during rendering.
    // Example: buffer 0 is the color, and buffer 1 is the depth buffer.
    pipelineConfig.renderPass = swapChain->getRenderPass();
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipeline = std::make_unique<VoxPipeline>(
        device,
        "shaders/simple_shader.vert.spv",
        "shaders/simple_shader.frag.spv",
        pipelineConfig);
}

void FirstApp::recreateSwapChain() {
    auto extent = window.getExtent();
    while (extent.width == 0 || extent.height == 0) {
        extent = window.getExtent();
        glfwWaitEvents();
    }
    vkDeviceWaitIdle(device.device());

    if (swapChain == nullptr) {
        swapChain = std::make_unique<VoxSwapChain>(device, extent, nullptr);
    } else {
        swapChain = std::make_unique<VoxSwapChain>(device, extent, std::move(swapChain));
        if (swapChain->imageCount() != commandBuffers.size()) {
            freeCommandBuffers();
            createCommandBuffers();
        }
    }

    // If render pass compatible do nothing else
    createPipeline();
}

// Command Buffers:
// In Vulkan, we are not allowed to issue commands directly with function calls.
// Instead, we record commands into command buffers and submit them to the GPU for execution.
void FirstApp::createCommandBuffers() {
    commandBuffers.resize(swapChain->imageCount());

    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = device.getCommandPool();
    allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

    if (vkAllocateCommandBuffers(device.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS) {
        throw std::runtime_error("Failed to allocate command buffers!");
    }

}

void FirstApp::freeCommandBuffers() {
    vkFreeCommandBuffers(
        device.device(),
        device.getCommandPool(),
        static_cast<uint32_t>(commandBuffers.size()),
        commandBuffers.data()
    );
    commandBuffers.clear();
}

void FirstApp::recordCommandBuffer(int imageIndex) {
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(commandBuffers[imageIndex], &beginInfo) != VK_SUCCESS) {
        throw std::runtime_error("Failed to begin recording command buffer!");
    }

    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = swapChain->getRenderPass();
    renderPassInfo.framebuffer = swapChain->getFrameBuffer(imageIndex);
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = swapChain->getSwapChainExtent();

    std::array<VkClearValue, 2> clearValues{};
    clearValues[0].color = {{0.1f, 0.1f, 0.1f, 1.0f}};
    clearValues[1].depthStencil = {1.0f, 0};
    renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
    renderPassInfo.pClearValues = clearValues.data();

    vkCmdBeginRenderPass(commandBuffers[imageIndex], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(swapChain->getSwapChainExtent().width);
    viewport.height = static_cast<float>(swapChain->getSwapChainExtent().height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(commandBuffers[imageIndex], 0, 1, &viewport);
    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = swapChain->getSwapChainExtent();
    vkCmdSetScissor(commandBuffers[imageIndex], 0, 1, &scissor);

    renderGameObjects(commandBuffers[imageIndex]);

    vkCmdEndRenderPass(commandBuffers[imageIndex]);

    if (vkEndCommandBuffer(commandBuffers[imageIndex]) != VK_SUCCESS) {
        throw std::runtime_error("Failed to record command buffer!");
    }
}

void FirstApp::renderGameObjects(VkCommandBuffer commandBuffer) {
    pipeline->bind(commandBuffer);

    for (auto &gameObject : gameObjects) {
        gameObject.transform2d.rotation = glm::mod(gameObject.transform2d.rotation + 0.001f, glm::two_pi<float>());
        SimplePushConstantData push{};
        push.offset = gameObject.transform2d.translation;
        push.color = gameObject.color;
        push.transform = gameObject.transform2d.mat2();

        vkCmdPushConstants(
            commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(SimplePushConstantData),
            &push
        );
        gameObject.model->bind(commandBuffer);
        gameObject.model->draw(commandBuffer);
    }
}

void FirstApp::drawFrame() {
    uint32_t imageIndex;
    auto result = swapChain->acquireNextImage(&imageIndex);

    if (result == VK_ERROR_OUT_OF_DATE_KHR) {
        recreateSwapChain();
        return;
    }

    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
        // FIXME: Need to handle swap chain recreation if necessary (e.g., window resize)
        throw std::runtime_error("Failed to acquire swap chain image!");
    }

    recordCommandBuffer(imageIndex);
    result = swapChain->submitCommandBuffers(&commandBuffers[imageIndex], &imageIndex);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || window.wasResized()) {
        window.resetResizeFlag();
        recreateSwapChain();
        return;
    }
    if (result != VK_SUCCESS) {
        throw std::runtime_error("Failed to submit command buffer!");
    }
}

} // namespace vox