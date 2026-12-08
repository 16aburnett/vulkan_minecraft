#include "chunk.hpp"

#include "block_ids.hpp"

namespace vox {

std::vector<VkVertexInputBindingDescription> ChunkVertex::getBindingDescriptions() {
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(ChunkVertex);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> ChunkVertex::getAttributeDescriptions() {
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions{};
    attributeDescriptions.push_back({0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(ChunkVertex, localPos)});
    attributeDescriptions.push_back({1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(ChunkVertex, normal)});
    attributeDescriptions.push_back({2, 0, VK_FORMAT_R32G32_SFLOAT   , offsetof(ChunkVertex, texCoord)});
    return attributeDescriptions;
}

Chunk::Chunk(VoxDevice& device) : device(device), x(0), y(0), z(0), blockIds(std::make_unique<BlockId[]>(CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE)) {
    initializeBlockIds();
}

Chunk::~Chunk() = default;

void Chunk::initializeBlockIds() {
    for (int i = 0; i < CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE; ++i) {
        blockIds[i] = BlockId::Air; // Initialize all blocks to Air
    }
}

void Chunk::generateMesh() {
    if (!needsMeshGeneration) return;

    std::vector<ChunkVertex> vertices;
    std::vector<uint32_t> indices;
    
    // Temp: just generate a single block for now
    // Front face
    {
    const int textureId = 3; // Grass side texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the front face
    indices.push_back(0);
    indices.push_back(1);
    indices.push_back(2);
    indices.push_back(2);
    indices.push_back(3);
    indices.push_back(0);
    }

    // Right face
    {
    const int textureId = 3; // Grass side texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the front face
    indices.push_back(4);
    indices.push_back(5);
    indices.push_back(6);
    indices.push_back(6);
    indices.push_back(7);
    indices.push_back(4);
    }

    // Back face
    {
    const int textureId = 3; // Grass side texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the back face
    indices.push_back(8);
    indices.push_back(9);
    indices.push_back(10);
    indices.push_back(10);
    indices.push_back(11);
    indices.push_back(8);
    }

    // Left face
    {
    const int textureId = 3; // Grass block side texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the left face
    indices.push_back(12);
    indices.push_back(13);
    indices.push_back(14);
    indices.push_back(14);
    indices.push_back(15);
    indices.push_back(12);
    }

    // Top face
    {
    const int textureId = 4; // Grass block top texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 0.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{0.0f, 0.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the top face
    indices.push_back(16);
    indices.push_back(17);
    indices.push_back(18);
    indices.push_back(18);
    indices.push_back(19);
    indices.push_back(16);
    }

    // Bottom face
    {
    const int textureId = 2; // Dirt texture
    const int tileSizePixels = 16;
    const int atlasWidthPixels = 160;
    const int atlasHeightPixels = 320;
    const int atlasWidthIndices = atlasWidthPixels / tileSizePixels;
    const int atlasHeightIndices = atlasHeightPixels / tileSizePixels;
    const int texCoordIndexU = textureId % atlasWidthIndices;
    const int texCoordIndexV = textureId / atlasWidthIndices;
    const float texCoordBaseX = float(texCoordIndexU * tileSizePixels) / float(atlasWidthPixels);
    const float texCoordBaseY = float(texCoordIndexV * tileSizePixels) / float(atlasHeightPixels);
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {texCoordBaseX, texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY}});
    vertices.push_back(ChunkVertex{{1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {texCoordBaseX + float(tileSizePixels) / float(atlasWidthPixels), texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    vertices.push_back(ChunkVertex{{0.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {texCoordBaseX, texCoordBaseY + float(tileSizePixels) / float(atlasHeightPixels)}});
    // Add indices for the bottom face
    indices.push_back(20);
    indices.push_back(21);
    indices.push_back(22);
    indices.push_back(22);
    indices.push_back(23);
    indices.push_back(20);
    }

    // Migrate the generated vertices and indices to GPU buffers
    createVertexBuffer(vertices);
    if (!indices.empty()) {
        createIndexBuffer(indices);
    }

    needsMeshGeneration = false;
}

void Chunk::bind(VkCommandBuffer commandBuffer) {
    // Ensure there is a vertex buffer to bind
    if (!vertexBuffer) {
        return;
    }
    VkBuffer buffers[] = {vertexBuffer->getBuffer()};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);
    if (hasIndexBuffer) {
        vkCmdBindIndexBuffer(commandBuffer, indexBuffer->getBuffer(), 0, VK_INDEX_TYPE_UINT32);
    }
}

void Chunk::draw(VkCommandBuffer commandBuffer) {
    if (hasIndexBuffer) {
        vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0, 0, 0);
    } else {
        vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
    }
}

void Chunk::setBlockId(int localX, int localY, int localZ, BlockId blockId) {
    int index = localX + CHUNK_SIZE * (localY + CHUNK_SIZE * localZ);
    blockIds[index] = blockId;
}

BlockId Chunk::getBlockId(int localX, int localY, int localZ) {
    int index = localX + CHUNK_SIZE * (localY + CHUNK_SIZE * localZ);
    return blockIds[index];
}

void Chunk::createVertexBuffer(const std::vector<ChunkVertex>& vertices) {
    // Ensure there are vertices to create a buffer for
    if (vertices.empty()) {
        vertexCount = 0;
        return;
    }
    vertexCount = static_cast<uint32_t>(vertices.size());
    assert(vertexCount >= 3 && "Vertex count must be at least 3");
    VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;
    uint32_t vertexSize = sizeof(vertices[0]);

    // GPU cannot read from host heap memory directly (not driver-allocated), so we first
    // copy into a staging buffer: memory the Vulkan driver allocated as HOST_VISIBLE,
    // meaning both the CPU (via map/write) and GPU (via DMA) can access it.
    VoxBuffer stagingBuffer{
        device,
        vertexSize,
        vertexCount,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    };
    stagingBuffer.map();
    stagingBuffer.writeToBuffer((void*)vertices.data());

    // Create the GPU-only index buffer
    vertexBuffer = std::make_unique<VoxBuffer>(
        device,
        vertexSize,
        vertexCount,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
    );
    // copy the data from the staging buffer (host) to the GPU buffer (device) across PCIe.
    device.copyBuffer(stagingBuffer.getBuffer(), vertexBuffer->getBuffer(), bufferSize);
}

void Chunk::createIndexBuffer(const std::vector<uint32_t>& indices) {
    indexCount = static_cast<uint32_t>(indices.size());
    hasIndexBuffer = indexCount > 0;

    // Ensure there is an index buffer to create
    if (!hasIndexBuffer) {
        return;
    }

    // Create index buffer on device
    VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;
    uint32_t indexSize = sizeof(indices[0]);

    // GPU cannot read from host heap memory directly (not driver-allocated), so we first
    // copy into a staging buffer: memory the Vulkan driver allocated as HOST_VISIBLE,
    // meaning both the CPU (via map/write) and GPU (via DMA) can access it.
    VoxBuffer stagingBuffer{
        device,
        indexSize,
        indexCount,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    };
    stagingBuffer.map();
    stagingBuffer.writeToBuffer((void*)indices.data());

    // Create the GPU-only index buffer
    indexBuffer = std::make_unique<VoxBuffer>(
        device,
        indexSize,
        indexCount,
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        // Using DEVICE-ONLY memory
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
    );
    // copy the data from the staging buffer (host) to the GPU buffer (device) across PCIe.
    device.copyBuffer(stagingBuffer.getBuffer(), indexBuffer->getBuffer(), bufferSize);
}

} // namespace vox