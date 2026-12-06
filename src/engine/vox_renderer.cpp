#include "vox_renderer.hpp"

#include <array>
#include <stdexcept>

namespace vox {

VoxRenderer::VoxRenderer(VoxWindow& window, VoxDevice& device) : window{window}, device{device} {
    recreateSwapChain();
    createCommandBuffers();
}

VoxRenderer::~VoxRenderer() {
    freeCommandBuffers();
}

void VoxRenderer::recreateSwapChain() {
    auto extent = window.getExtent();
    while (extent.width == 0 || extent.height == 0) {
        extent = window.getExtent();
        glfwWaitEvents();
    }
    vkDeviceWaitIdle(device.device());

    if (swapChain == nullptr) {
        swapChain = std::make_unique<VoxSwapChain>(device, extent, nullptr);
    } else {
        std::shared_ptr<VoxSwapChain> oldSwapChain = std::move(swapChain);
        swapChain = std::make_unique<VoxSwapChain>(device, extent, oldSwapChain);

        if (!oldSwapChain->compareSwapFormats(*swapChain.get())) {
            // FIXME: Handle swap chain recreation properly if formats have changed
            throw std::runtime_error("Swap chain image or depth format has changed!");
        }
    }

    // If render pass compatible do nothing else
    // FIXME
}

// Command Buffers:
// In Vulkan, we are not allowed to issue commands directly with function calls.
// Instead, we record commands into command buffers and submit them to the GPU for execution.
void VoxRenderer::createCommandBuffers() {
    commandBuffers.resize(VoxSwapChain::MAX_FRAMES_IN_FLIGHT);

    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = device.getCommandPool();
    allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

    if (vkAllocateCommandBuffers(device.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS) {
        throw std::runtime_error("Failed to allocate command buffers!");
    }

}

void VoxRenderer::freeCommandBuffers() {
    vkFreeCommandBuffers(
        device.device(),
        device.getCommandPool(),
        static_cast<uint32_t>(commandBuffers.size()),
        commandBuffers.data()
    );
    commandBuffers.clear();
}

VkCommandBuffer VoxRenderer::beginFrame () {
    assert(!isFrameStarted && "Frame already started! Can't call VoxRenderer::beginFrame");
    auto result = swapChain->acquireNextImage(&currentImageIndex);

    if (result == VK_ERROR_OUT_OF_DATE_KHR) {
        recreateSwapChain();
        return nullptr;
    }

    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
        // FIXME: Need to handle swap chain recreation if necessary (e.g., window resize)
        throw std::runtime_error("Failed to acquire swap chain image!");
    }
    isFrameStarted = true;
    auto commandBuffer = getCurrentCommandBuffer();

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
        throw std::runtime_error("Failed to begin recording command buffer!");
    }

    return commandBuffer;
}

void VoxRenderer::endFrame() {
    assert(isFrameStarted && "Frame not started! Can't call VoxRenderer::endFrame");
    auto commandBuffer = getCurrentCommandBuffer();
    if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
        throw std::runtime_error("Failed to record command buffer!");
    }
    auto result = swapChain->submitCommandBuffers(&commandBuffer, &currentImageIndex);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || window.wasResized()) {
        window.resetResizeFlag();
        recreateSwapChain();
    }
    else if (result != VK_SUCCESS) {
        throw std::runtime_error("Failed to submit command buffer!");
    }
    isFrameStarted = false;
    currentFrameIndex = (currentFrameIndex + 1) % VoxSwapChain::MAX_FRAMES_IN_FLIGHT;
}

void VoxRenderer::beginSwapChainRenderPass(VkCommandBuffer commandBuffer) {
    assert(isFrameStarted && "Frame not started! Can't call VoxRenderer::beginSwapChainRenderPass");
    assert(commandBuffer == getCurrentCommandBuffer() && "Command buffer is not the current one!");
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = swapChain->getRenderPass();
    renderPassInfo.framebuffer = swapChain->getFrameBuffer(currentImageIndex);
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = swapChain->getSwapChainExtent();

    std::array<VkClearValue, 2> clearValues{};
    clearValues[0].color = {{0.01f, 0.01f, 0.01f, 1.0f}};
    clearValues[1].depthStencil = {1.0f, 0};
    renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
    renderPassInfo.pClearValues = clearValues.data();

    vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(swapChain->getSwapChainExtent().width);
    viewport.height = static_cast<float>(swapChain->getSwapChainExtent().height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = swapChain->getSwapChainExtent();
    vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

}

void VoxRenderer::endSwapChainRenderPass(VkCommandBuffer commandBuffer) {
    assert(isFrameStarted && "Frame not started! Can't call VoxRenderer::endSwapChainRenderPass");
    assert(commandBuffer == getCurrentCommandBuffer() && "Command buffer is not the current one!");
    vkCmdEndRenderPass(commandBuffer);
}

} // namespace vox