#include "textured_render_system.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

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
    glm::mat4 modelMatrix{1.0f};
    // Note: normalMatrix is mat3 but using mat4 for alignment purposes in push constants.
    glm::mat4 normalMatrix{1.0f};
};

TexturedRenderSystem::TexturedRenderSystem(VoxDevice& dev, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) : device{dev} {
    createPipelineLayout(globalSetLayout, textureSetLayout);
    createPipeline(renderPass);
}

TexturedRenderSystem::~TexturedRenderSystem() {
    vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
}

void TexturedRenderSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout, VkDescriptorSetLayout textureSetLayout) {

    VkPushConstantRange pushConstantRange{};
    // Signifies that we want the constants available for both vertex and fragment shaders.
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(SimplePushConstantData);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout, textureSetLayout};

    // Pipeline set layout is used to pass data to shaders, such as uniform buffers and textures.
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create pipeline layout!");
    }
}

void TexturedRenderSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != VK_NULL_HANDLE && "Pipeline layout must be created before creating pipeline.");

    PipelineConfigInfo pipelineConfig{};
    VoxPipeline::defaultPipelineConfigInfo(pipelineConfig);
    // Render pass describes the attachments, subpasses, and dependencies used during rendering.
    // Example: buffer 0 is the color, and buffer 1 is the depth buffer.
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipeline = std::make_unique<VoxPipeline>(
        device,
        "shaders/textured_shader.vert.spv",
        "shaders/textured_shader.frag.spv",
        pipelineConfig);
}

void TexturedRenderSystem::renderGameObjects(FrameInfo &frameInfo) {
    pipeline->bind(frameInfo.commandBuffer);

    // Only need to bind this once, not per object
    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0,
        1,
        &frameInfo.globalDescriptorSet,
        0,
        nullptr
    );
    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        1,
        1,
        &frameInfo.textureDescriptorSet,
        0,
        nullptr
    );

    for (auto &[id, gameObject] : frameInfo.gameObjects) {
        // Ignore game objects that do not have a model (e.g., point lights)
        if (gameObject.model == nullptr) continue;
        // Ignore game objects that do not have a texture
        if (gameObject.texture == nullptr) continue;

        SimplePushConstantData push{};
        push.modelMatrix = gameObject.transform.mat4();
        // Note: glm is automatically converting normalMatrix from mat3 to mat4 for push constant here.
        push.normalMatrix = gameObject.transform.normalMatrix();

        vkCmdPushConstants(
            frameInfo.commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(SimplePushConstantData),
            &push
        );
        gameObject.model->bind(frameInfo.commandBuffer);
        gameObject.model->draw(frameInfo.commandBuffer);
    }
}

} // namespace vox