#include "point_light_system.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <stdexcept>
#include <map>

namespace vox {

PointLightSystem::PointLightSystem(VoxDevice& dev, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout) : device{dev} {
    createPipelineLayout(globalSetLayout);
    createPipeline(renderPass);
}

PointLightSystem::~PointLightSystem() {
    vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
}

void PointLightSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout) {

    // VkPushConstantRange pushConstantRange{};
    // // Signifies that we want the constants available for both vertex and fragment shaders.
    // pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    // pushConstantRange.offset = 0;
    // pushConstantRange.size = sizeof(SimplePushConstantData);

    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

    // Pipeline set layout is used to pass data to shaders, such as uniform buffers and textures.
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 0;
    pipelineLayoutInfo.pPushConstantRanges = nullptr;

    if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create pipeline layout!");
    }
}

void PointLightSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != VK_NULL_HANDLE && "Pipeline layout must be created before creating pipeline.");

    PipelineConfigInfo pipelineConfig{};
    VoxPipeline::defaultPipelineConfigInfo(pipelineConfig);
    VoxPipeline::enableAlphaBlending(pipelineConfig);
    // Clear the binding and attribute descriptions as the point light system does not use vertex input.
    pipelineConfig.bindingDescriptions.clear();
    pipelineConfig.attributeDescriptions.clear();
    // Render pass describes the attachments, subpasses, and dependencies used during rendering.
    // Example: buffer 0 is the color, and buffer 1 is the depth buffer.
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipeline = std::make_unique<VoxPipeline>(
        device,
        "shaders/point_light_shader.vert.spv",
        "shaders/point_light_shader.frag.spv",
        pipelineConfig);
}

void PointLightSystem::update(FrameInfo &frameInfo, GlobalUBO &ubo) {
    // Animate point lights based on frame time
    auto rotateLight = glm::rotate(
        glm::mat4(1.0f),
        frameInfo.frameTime,
        {0.0f, -1.0f, 0.0f}
    );

    // Sort lights by distance to the camera for proper alpha blending
    // WARNING: If there are a lot of lights / game objects, this will be very inefficient
    std::map<float, VoxGameObject::id_t> sortedLights;
    for (auto &[id, gameObject] : frameInfo.gameObjects) {
        if (gameObject.pointLightComponent == nullptr) continue;
        // Note: It is fine to use distance squared here since we only care about the relative ordering of the lights
        // Calculating distance squared like this would be faster than taking the square root for the actual distance
        glm::vec3 lightToCamera = gameObject.transform.translation - frameInfo.camera.getPosition();
        float distanceSquared = glm::dot(lightToCamera, lightToCamera);
        sortedLights[distanceSquared] = id;
    }

    // Update the point lights in the global UBO
    // Iterate in the reverse sorted order so that further away lights are drawn first for proper alpha blending
    int i = 0;
    for (auto it = sortedLights.rbegin(); it != sortedLights.rend(); ++it) {
        auto &gameObject = frameInfo.gameObjects.at(static_cast<VoxGameObject::id_t>(it->second));
        // Ignore game objects that are not point lights
        if (gameObject.pointLightComponent == nullptr) continue;

        // update point light position
        gameObject.transform.translation = glm::vec3(rotateLight * glm::vec4(gameObject.transform.translation, 1.0f));

        // copy light to ubo
        ubo.pointLights[i].position = glm::vec4(gameObject.transform.translation, 1.f);
        ubo.pointLights[i].color = glm::vec4(gameObject.color, gameObject.pointLightComponent->intensity);
        ++i;
    }
    ubo.numPointLights = i;
}

void PointLightSystem::render(FrameInfo &frameInfo) {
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

    // Count the number of point lights
    // This is very inefficient, especially considering that this pass over game objects just happened in the update function
    int numPointLights = 0;
    for (auto &[id, gameObject] : frameInfo.gameObjects) {
        if (gameObject.pointLightComponent != nullptr) {
            ++numPointLights;
        }
    }

    // Draw the billboard
    vkCmdDraw(frameInfo.commandBuffer, 6 * numPointLights, 1, 0, 0); // Draw a quad for the point light billboard
}

} // namespace vox