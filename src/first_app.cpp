#include "first_app.hpp"

#include "simple_render_system.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>


namespace vox {

FirstApp::FirstApp() {
    loadGameObjects();
}

FirstApp::~FirstApp() {}

void FirstApp::run() {
    SimpleRenderSystem simpleRenderSystem{device, renderer.getSwapChainRenderPass()};
    while (!window.shouldClose()) {
        glfwPollEvents();
        if (auto commandBuffer = renderer.beginFrame()) {
            renderer.beginSwapChainRenderPass(commandBuffer);
            simpleRenderSystem.renderGameObjects(commandBuffer, gameObjects);
            renderer.endSwapChainRenderPass(commandBuffer);
            renderer.endFrame();
        }
    }

    // Wait for the device to finish all operations before exiting to ensure proper cleanup.
    vkDeviceWaitIdle(device.device());
}

// VoxModel::Vertex midpoint(const VoxModel::Vertex& a, const VoxModel::Vertex& b) {
//     return {{(a.position[0] + b.position[0]) / 2.0f, (a.position[1] + b.position[1]) / 2.0f}, {(a.color[0] + b.color[0]) / 2.0f, (a.color[1] + b.color[1]) / 2.0f, (a.color[2] + b.color[2]) / 2.0f}};
// }

// void generateSierpinskiTriangleVertices(int depth, std::vector<VoxModel::Vertex>& vertices) {
//     if (depth == 0) {
//         return;
//     }

//     std::vector<VoxModel::Vertex> newVertices;
//     for (int i = static_cast<int>(vertices.size()) - 3; i >= 0; i -= 3) {
//         const auto& a = vertices[i];
//         const auto& b = vertices[i + 1];
//         const auto& c = vertices[i + 2];

//         auto ab = midpoint(a, b);
//         auto bc = midpoint(b, c);
//         auto ca = midpoint(c, a);

//         newVertices.push_back(a);
//         newVertices.push_back(ab);
//         newVertices.push_back(ca);

//         newVertices.push_back(b);
//         newVertices.push_back(bc);
//         newVertices.push_back(ab);

//         newVertices.push_back(c);
//         newVertices.push_back(ca);
//         newVertices.push_back(bc);
//     }

//     vertices = std::move(newVertices);
//     generateSierpinskiTriangleVertices(depth - 1, vertices);
// }

// temporary helper function, creates a 1x1x1 cube centered at offset
std::unique_ptr<VoxModel> createCubeModel(VoxDevice& device, glm::vec3 offset) {
  std::vector<VoxModel::Vertex> vertices{
 
      // left face (white)
      {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
      {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},
      {{-.5f, -.5f, .5f}, {.9f, .9f, .9f}},
      {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
      {{-.5f, .5f, -.5f}, {.9f, .9f, .9f}},
      {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},
 
      // right face (yellow)
      {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .8f, .1f}},
      {{.5f, -.5f, .5f}, {.8f, .8f, .1f}},
      {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
      {{.5f, .5f, -.5f}, {.8f, .8f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .8f, .1f}},
 
      // top face (orange, remember y axis points down)
      {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
      {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},
      {{-.5f, -.5f, .5f}, {.9f, .6f, .1f}},
      {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
      {{.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
      {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},
 
      // bottom face (red)
      {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .1f, .1f}},
      {{-.5f, .5f, .5f}, {.8f, .1f, .1f}},
      {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
      {{.5f, .5f, -.5f}, {.8f, .1f, .1f}},
      {{.5f, .5f, .5f}, {.8f, .1f, .1f}},
 
      // nose face (blue)
      {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
      {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
      {{-.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
      {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
      {{.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
      {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
 
      // tail face (green)
      {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
      {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
      {{-.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
      {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
      {{.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
      {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
 
  };
  for (auto& v : vertices) {
    v.position += offset;
  }
  return std::make_unique<VoxModel>(device, vertices);
}

void FirstApp::loadGameObjects() {
    std::shared_ptr<VoxModel> cube = createCubeModel(device, {0.0f, 0.0f, 0.0f});

    VoxGameObject cubeObject = VoxGameObject::createGameObject();
    cubeObject.model = cube;
    cubeObject.color = {1.0f, 1.0f, 1.0f};
    cubeObject.transform.translation = {0.0f, 0.0f, 0.5f};
    cubeObject.transform.scale = {0.5f, 0.5f, 0.5f};
    gameObjects.push_back(std::move(cubeObject));
}

} // namespace vox