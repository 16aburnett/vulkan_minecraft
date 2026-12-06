#pragma once

#include "vox_device.hpp"

#include <memory>
#include <string>

namespace vox {

class VoxTexture {
public:
    VoxTexture(VoxDevice& device, const unsigned char* pixels, int width, int height, int channels);
    ~VoxTexture();
    VoxTexture(const VoxTexture&) = delete;
    VoxTexture& operator=(const VoxTexture&) = delete;
    static std::unique_ptr<VoxTexture> loadFromFile(VoxDevice& device, const std::string& filename);
    VkDescriptorImageInfo descriptorInfo();
private:
    VoxDevice& device;
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory imageMemory = VK_NULL_HANDLE;
    VkImageView imageView = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
};

} // namespace vox