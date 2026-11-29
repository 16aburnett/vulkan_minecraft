#pragma once

#include "vox_device.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <vector>

namespace vox {
class VoxModel {
public:

    struct Vertex {
        glm::vec3 position;
        glm::vec3 color;
        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
    };

    VoxModel(VoxDevice& device, const std::vector<Vertex>& vertices);
    ~VoxModel();

    VoxModel(const VoxModel&) = delete;
    VoxModel& operator=(const VoxModel&) = delete;

    void bind(VkCommandBuffer commandBuffer);
    void draw(VkCommandBuffer commandBuffer);
private:
    void createVertexBuffer(const std::vector<Vertex>& vertices);
    VoxDevice& device;
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    uint32_t vertexCount;
};
}