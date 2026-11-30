#pragma once

#include "vox_device.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <memory>
#include <vector>

namespace vox {
class VoxModel {
public:

    struct Vertex {
        glm::vec3 position{};
        glm::vec3 color{};
        glm::vec3 normal{};
        glm::vec2 uv{};

        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
        bool operator==(const Vertex& other) const {
            return position == other.position &&
                   color == other.color &&
                   normal == other.normal &&
                   uv == other.uv;
        }
    };

    struct Builder {
        std::vector<Vertex> vertices{};
        // Using uint32 which gives 4 billion possible indices
        // Decrease this if you don't need that many indices to save memory
        std::vector<uint32_t> indices{};

        void loadModel(const std::string& filepath);
    };

    VoxModel(VoxDevice& device, const VoxModel::Builder& builder);
    ~VoxModel();

    VoxModel(const VoxModel&) = delete;
    VoxModel& operator=(const VoxModel&) = delete;

    static std::unique_ptr<VoxModel> createModelFromFile(VoxDevice& device, const std::string& filepath);

    void bind(VkCommandBuffer commandBuffer);
    void draw(VkCommandBuffer commandBuffer);

    uint32_t getVertexCount() const { return vertexCount; }
    uint32_t getIndexCount() const { return indexCount; }

private:
    void createVertexBuffer(const std::vector<Vertex>& vertices);
    void createIndexBuffer(const std::vector<uint32_t>& indices);

    VoxDevice& device;
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    uint32_t vertexCount;

    bool hasIndexBuffer{false};
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    uint32_t indexCount;
};
}