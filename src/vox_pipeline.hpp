#pragma once

#include "vox_device.hpp"

#include <string>
#include <vector>

namespace vox {

struct PipelineConfigInfo {
    VkViewport viewport;
    VkRect2D scissor;
    VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;
    VkPipelineRasterizationStateCreateInfo rasterizationInfo;
    VkPipelineMultisampleStateCreateInfo multisampleInfo;
    VkPipelineColorBlendAttachmentState colorBlendAttachment;
    VkPipelineColorBlendStateCreateInfo colorBlendInfo;
    VkPipelineDepthStencilStateCreateInfo depthStencilInfo;
    VkPipelineLayout pipelineLayout = nullptr;
    VkRenderPass renderPass = nullptr;
    uint32_t subpass = 0;
};

class VoxPipeline {
public:
    VoxPipeline(VoxDevice& device, const std::string& vertShaderFilePath, const std::string& fragShaderFilePath, const PipelineConfigInfo& configInfo);
    ~VoxPipeline();

    // Delete copy constructor and copy assignment operator to prevent copying
    VoxPipeline(const VoxPipeline&) = delete;
    VoxPipeline& operator=(const VoxPipeline&) = delete;

    void bind(VkCommandBuffer commandBuffer);

    static PipelineConfigInfo defaultPipelineConfigInfo(uint32_t width, uint32_t height);

private:
    static std::vector<char> readFile(const std::string& filePath);

    void createGraphicsPipeline(
        const std::string& vertShaderFilePath,
        const std::string& fragShaderFilePath,
        const PipelineConfigInfo& configInfo);
    
    void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule);
    
    VoxDevice& device;
    VkPipeline graphicsPipeline;
    VkShaderModule vertShaderModule;
    VkShaderModule fragShaderModule;
};

}