#pragma once

#include "block_ids.hpp"
#include "../../engine/vox_buffer.hpp"
#include "../../engine/vox_texture.hpp"
#include "../vox_game_object.hpp"

#include <glm/ext/vector_float3.hpp>

#include <memory>

namespace vox {

const int CHUNK_SIZE = 32;

struct ChunkVertex {
    glm::vec3 localPos;   // 12 bytes (local chunk position, e.g., 0..16)
    glm::vec3 normal;     // 12 bytes (local normal vector)
    glm::vec2 texCoord;   // 8 bytes (texture coordinates)

    // Optimization opportunity: store normal and texture coordinates as compact IDs instead of full vectors
    // Then calculate the actual normal vector and texture coordinates in the shader using these IDs
    // uint32_t  normalId;   // 4 bytes  (0..5 for +X, -X, +Y, -Y, +Z, -Z)
    // uint32_t  textureId;  // 4 bytes  (index into Texture Atlas)
    // float     light;      // 4 bytes  (combined sky/block light + AO factor)

    static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
    static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
}; // Total: 32 bytes per vertex

class Chunk {
public:
    Chunk(VoxDevice& device);
    ~Chunk();

    void initializeBlockIds();
    void generateMesh();

    void bind(VkCommandBuffer commandBuffer);
    void draw(VkCommandBuffer commandBuffer);

    void setBlockId(int localX, int localY, int localZ, BlockId blockId);
    BlockId getBlockId(int localX, int localY, int localZ);
    uint32_t getVertexCount() const { return vertexCount; }
    uint32_t getIndexCount() const { return indexCount; }

    TransformComponent transform{};
    // The texture atlas
    VoxTexture* texture = nullptr;
private:
    void createVertexBuffer(const std::vector<ChunkVertex>& vertices);
    void createIndexBuffer(const std::vector<uint32_t>& indices);

    VoxDevice& device;
    int x, y, z;
    std::unique_ptr<BlockId[]> blockIds;

    // Mesh-related resources
    bool needsMeshGeneration = true;
    std::unique_ptr<VoxBuffer> vertexBuffer;
    uint32_t vertexCount;
    bool hasIndexBuffer{false};
    std::unique_ptr<VoxBuffer> indexBuffer;
    uint32_t indexCount;
};

} // namespace vox