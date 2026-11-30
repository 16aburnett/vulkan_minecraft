#include "first_app.hpp"

#include "simple_render_system.hpp"
#include "keyboard_movement_controller.hpp"
#include <iostream>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <chrono>

// Maximum allowed frame time to prevent large jumps in movement due to low frame rates
#define MAX_FRAME_TIME 0.1f

namespace vox {

FirstApp::FirstApp() {
    loadGameObjects();
}

FirstApp::~FirstApp() {}

void FirstApp::run() {
    SimpleRenderSystem simpleRenderSystem{device, renderer.getSwapChainRenderPass()};
    VoxCamera camera{};
    camera.setViewTarget(glm::vec3(-1.f, -2.f, 2.f), glm::vec3(0.0f, 0.0f, 2.5f));

    auto viewerObject = VoxGameObject::createGameObject();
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
        camera.setPerspectiveProjection(glm::radians(50.f), aspectRatio, 0.1f, 10.f);

        if (auto commandBuffer = renderer.beginFrame()) {
            renderer.beginSwapChainRenderPass(commandBuffer);
            simpleRenderSystem.renderGameObjects(commandBuffer, gameObjects, camera);
            renderer.endSwapChainRenderPass(commandBuffer);
            renderer.endFrame();
        }
    }

    // Wait for the device to finish all operations before exiting to ensure proper cleanup.
    vkDeviceWaitIdle(device.device());
}

// temporary helper function, creates a 1x1x1 cube centered at offset with an index buffer
std::unique_ptr<VoxModel> createCubeModel(VoxDevice& device, glm::vec3 offset) {
  VoxModel::Builder modelBuilder{};
  modelBuilder.vertices = {
      // left face (white)
      {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
      {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},
      {{-.5f, -.5f, .5f}, {.9f, .9f, .9f}},
      {{-.5f, .5f, -.5f}, {.9f, .9f, .9f}},
 
      // right face (yellow)
      {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .8f, .1f}},
      {{.5f, -.5f, .5f}, {.8f, .8f, .1f}},
      {{.5f, .5f, -.5f}, {.8f, .8f, .1f}},
 
      // top face (orange, remember y axis points down)
      {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
      {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},
      {{-.5f, -.5f, .5f}, {.9f, .6f, .1f}},
      {{.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
 
      // bottom face (red)
      {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .1f, .1f}},
      {{-.5f, .5f, .5f}, {.8f, .1f, .1f}},
      {{.5f, .5f, -.5f}, {.8f, .1f, .1f}},
 
      // nose face (blue)
      {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
      {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
      {{-.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
      {{.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
 
      // tail face (green)
      {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
      {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
      {{-.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
      {{.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
  };
  for (auto& v : modelBuilder.vertices) {
    v.position += offset;
  }
 
  modelBuilder.indices = {0,  1,  2,  0,  3,  1,  4,  5,  6,  4,  7,  5,  8,  9,  10, 8,  11, 9,
                          12, 13, 14, 12, 15, 13, 16, 17, 18, 16, 19, 17, 20, 21, 22, 20, 23, 21};
 
  return std::make_unique<VoxModel>(device, modelBuilder);
}

void FirstApp::loadGameObjects() {
    // std::shared_ptr<VoxModel> cube = createCubeModel(device, {0.0f, 0.0f, 0.0f});

    std::shared_ptr<VoxModel> smoothVaseModel = VoxModel::createModelFromFile(device, "models/smooth_vase.obj");

    std::cout << "Model created: smooth_vase.obj" << std::endl;
    std::cout << "  Vertex count: " << smoothVaseModel->getVertexCount() << std::endl;
    std::cout << "  Index count: " << smoothVaseModel->getIndexCount() << std::endl;

    VoxGameObject gameObject = VoxGameObject::createGameObject();
    gameObject.model = smoothVaseModel;
    gameObject.color = {1.0f, 1.0f, 1.0f};
    gameObject.transform.translation = {-0.5f, 0.5f, 2.5f};
    gameObject.transform.scale = glm::vec3{3.f, 2.f, 3.f};
    gameObjects.push_back(std::move(gameObject));

    
    std::shared_ptr<VoxModel> flatVaseModel = VoxModel::createModelFromFile(device, "models/flat_vase.obj");

    std::cout << "Model created: flat_vase.obj" << std::endl;
    std::cout << "  Vertex count: " << flatVaseModel->getVertexCount() << std::endl;
    std::cout << "  Index count: " << flatVaseModel->getIndexCount() << std::endl;

    VoxGameObject gameObject2 = VoxGameObject::createGameObject();
    gameObject2.model = flatVaseModel;
    gameObject2.color = {1.0f, 1.0f, 1.0f};
    gameObject2.transform.translation = {0.5f, 0.5f, 2.5f};
    gameObject2.transform.scale = glm::vec3{3.f, 2.f, 3.f};
    gameObjects.push_back(std::move(gameObject2));
}

} // namespace vox