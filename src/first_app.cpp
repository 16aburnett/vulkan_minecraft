#include "first_app.hpp"

#include "systems/point_light_system.hpp"
#include "systems/simple_render_system.hpp"
#include "keyboard_movement_controller.hpp"
#include "vox_buffer.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <iostream>
#include <chrono>

// Maximum allowed frame time to prevent large jumps in movement due to low frame rates
#define MAX_FRAME_TIME 0.1f

namespace vox {

FirstApp::FirstApp() {
    globalPool = VoxDescriptorPool::Builder{device}
                     .setMaxSets(VoxSwapChain::MAX_FRAMES_IN_FLIGHT)
                     .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VoxSwapChain::MAX_FRAMES_IN_FLIGHT)
                     .build();
    loadGameObjects();
}

FirstApp::~FirstApp() {}

void FirstApp::run() {

    // MAX_FRAMES_IN_FLIGHT dictates how many frames can be processed simultaneously by the swap chain.
    // We're using multiple uniform buffers, one for each frame in flight, to avoid synchronization issues.
    std::vector<std::unique_ptr<VoxBuffer>> uboBuffers(VoxSwapChain::MAX_FRAMES_IN_FLIGHT);
    for (size_t i = 0; i < uboBuffers.size(); i++) {
        uboBuffers[i] = std::make_unique<VoxBuffer>(
            device,
            sizeof(GlobalUBO),
            1,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
            device.properties.limits.minUniformBufferOffsetAlignment
        );
        uboBuffers[i]->map();
    }

    // We should probably have a Master Render System that manages all the render systems
    auto globalSetLayout = VoxDescriptorSetLayout::Builder{device}
        .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
        .build();

    std::vector<VkDescriptorSet> globalDescriptorSets(VoxSwapChain::MAX_FRAMES_IN_FLIGHT);
    for (int i = 0; i < globalDescriptorSets.size(); ++i) {
        auto bufferInfo = uboBuffers[i]->descriptorInfo();
        VoxDescriptorWriter(*globalSetLayout, *globalPool)
            .writeBuffer(0, &bufferInfo)
            .build(globalDescriptorSets[i]);
    }

    SimpleRenderSystem simpleRenderSystem{device, renderer.getSwapChainRenderPass(), globalSetLayout->getDescriptorSetLayout()};
    PointLightSystem pointLightSystem{device, renderer.getSwapChainRenderPass(), globalSetLayout->getDescriptorSetLayout()};
    VoxCamera camera{};
    camera.setViewTarget(glm::vec3(-1.f, -2.f, 2.f), glm::vec3(0.0f, 0.0f, 2.5f));

    auto viewerObject = VoxGameObject::createGameObject();
    // Start camera a couple steps back from the origin
    viewerObject.transform.translation.z = -2.5f;
    KeyboardMovementController cameraController{};

    auto currentTime = std::chrono::high_resolution_clock::now();

    while (!window.shouldClose()) {
        glfwPollEvents();

        auto newTime = std::chrono::high_resolution_clock::now();
        float frameTime = std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
        currentTime = newTime;
        frameTime = glm::min(frameTime, MAX_FRAME_TIME); // Cap frame time to avoid large jumps

        cameraController.moveInPlaneXZ(window.getGLFWwindow(), frameTime, viewerObject);
        camera.setViewYXZ(viewerObject.transform.translation, viewerObject.transform.rotation);

        // Update the camera's projection based on the current aspect ratio.
        // This prevents distortion of the scene when the window's aspect ratio changes (e.g., when resizing the window)
        float aspectRatio = renderer.getAspectRatio();
        camera.setPerspectiveProjection(glm::radians(50.f), aspectRatio, 0.1f, 1000.f);

        if (auto commandBuffer = renderer.beginFrame()) {
            int frameIndex = renderer.getFrameIndex();
            FrameInfo frameInfo{
                frameIndex,
                frameTime,
                commandBuffer,
                camera,
                globalDescriptorSets[frameIndex],
                gameObjects,
            };

            // update
            GlobalUBO ubo{};
            ubo.projection = camera.getProjection();
            ubo.view = camera.getView();
            ubo.inverseView = camera.getInverseView();
            pointLightSystem.update(frameInfo, ubo);
            uboBuffers[frameIndex]->writeToIndex(&ubo, 0);
            uboBuffers[frameIndex]->flushIndex(0);

            // render
            renderer.beginSwapChainRenderPass(commandBuffer);
            simpleRenderSystem.renderGameObjects(frameInfo);
            // point light is transparent so render it after the opaque objects
            pointLightSystem.render(frameInfo);
            renderer.endSwapChainRenderPass(commandBuffer);
            renderer.endFrame();
        }
    }

    // Wait for the device to finish all operations before exiting to ensure proper cleanup.
    vkDeviceWaitIdle(device.device());
}

void FirstApp::loadGameObjects() {
    // Smooth vase model
    std::shared_ptr<VoxModel> smoothVaseModel = VoxModel::createModelFromFile(device, "models/smooth_vase.obj");
    std::cout << "Model created: smooth_vase.obj" << std::endl;
    std::cout << "  Vertex count: " << smoothVaseModel->getVertexCount() << std::endl;
    std::cout << "  Index count: " << smoothVaseModel->getIndexCount() << std::endl;
    VoxGameObject gameObject = VoxGameObject::createGameObject();
    gameObject.model = smoothVaseModel;
    gameObject.color = {1.0f, 1.0f, 1.0f};
    gameObject.transform.translation = {-0.5f, 0.5f, 0.0f};
    gameObject.transform.scale = glm::vec3{3.f, 2.f, 3.f};
    gameObjects.emplace(gameObject.getId(), std::move(gameObject));

    // Flat vase model
    std::shared_ptr<VoxModel> flatVaseModel = VoxModel::createModelFromFile(device, "models/flat_vase.obj");
    std::cout << "Model created: flat_vase.obj" << std::endl;
    std::cout << "  Vertex count: " << flatVaseModel->getVertexCount() << std::endl;
    std::cout << "  Index count: " << flatVaseModel->getIndexCount() << std::endl;
    VoxGameObject gameObject2 = VoxGameObject::createGameObject();
    gameObject2.model = flatVaseModel;
    gameObject2.color = {1.0f, 1.0f, 1.0f};
    gameObject2.transform.translation = {0.5f, 0.5f, 0.0f};
    gameObject2.transform.scale = glm::vec3{3.f, 2.f, 3.f};
    gameObjects.emplace(gameObject2.getId(), std::move(gameObject2));

    // Floor
    std::shared_ptr<VoxModel> quadModel = VoxModel::createModelFromFile(device, "models/quad.obj");
    std::cout << "Model created: quad.obj" << std::endl;
    std::cout << "  Vertex count: " << quadModel->getVertexCount() << std::endl;
    std::cout << "  Index count: " << quadModel->getIndexCount() << std::endl;
    VoxGameObject gameObject3 = VoxGameObject::createGameObject();
    gameObject3.model = quadModel;
    gameObject3.color = {1.0f, 1.0f, 1.0f};
    gameObject3.transform.translation = {0.0f, 0.75f, 0.0f};
    gameObject3.transform.scale = glm::vec3{3.f};
    gameObjects.emplace(gameObject3.getId(), std::move(gameObject3));

    // Point lights
    std::vector<glm::vec4> pointLightColors = {
        {1.0f, 1.0f, 1.0f, 1.f},
        {1.0f, 0.0f, 0.0f, 1.f},
        {0.0f, 1.0f, 0.0f, 1.f},
        {0.0f, 0.0f, 1.0f, 1.f},
        {1.0f, 1.0f, 0.0f, 1.f},
        {0.0f, 1.0f, 1.0f, 1.f}
    };

    for (int i = 0; i < pointLightColors.size(); ++i) {
        VoxGameObject pointLight = VoxGameObject::createPointLight(1.0f);
        pointLight.color = pointLightColors[i];
        auto rotateLight = glm::rotate(
            glm::mat4(1.0f),
            (i * glm::two_pi<float>()) / pointLightColors.size(),
            {0.0f, -1.0f, 0.0f}
        );
        pointLight.transform.translation = glm::vec3(rotateLight * glm::vec4(-1.0f, -1.0f, -1.0f, 1.0f));
        gameObjects.emplace(pointLight.getId(), std::move(pointLight));
    }
}

} // namespace vox