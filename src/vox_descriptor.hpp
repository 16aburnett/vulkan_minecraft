#pragma once
 
#include "vox_device.hpp"
 
// std
#include <memory>
#include <unordered_map>
#include <vector>
 
namespace vox {
 
class VoxDescriptorSetLayout {
 public:
  class Builder {
   public:
    Builder(VoxDevice &device) : device{device} {}
 
    // Returns reference to itself for method chaining
    Builder &addBinding(
        uint32_t binding,
        VkDescriptorType descriptorType,
        VkShaderStageFlags stageFlags,
        uint32_t count = 1);
    std::unique_ptr<VoxDescriptorSetLayout> build() const;
 
   private:
    VoxDevice &device;
    std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings{};
  };
 
  VoxDescriptorSetLayout(
      VoxDevice &device, std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings);
  ~VoxDescriptorSetLayout();
  VoxDescriptorSetLayout(const VoxDescriptorSetLayout &) = delete;
  VoxDescriptorSetLayout &operator=(const VoxDescriptorSetLayout &) = delete;
 
  VkDescriptorSetLayout getDescriptorSetLayout() const { return descriptorSetLayout; }
 
 private:
  VoxDevice &device;
  VkDescriptorSetLayout descriptorSetLayout;
  std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> bindings;
 
  friend class VoxDescriptorWriter;
};
 
class VoxDescriptorPool {
 public:
  class Builder {
   public:
    Builder(VoxDevice &device) : device{device} {}
 
    Builder &addPoolSize(VkDescriptorType descriptorType, uint32_t count);
    Builder &setPoolFlags(VkDescriptorPoolCreateFlags flags);
    Builder &setMaxSets(uint32_t count);
    std::unique_ptr<VoxDescriptorPool> build() const;
 
   private:
    VoxDevice &device;
    std::vector<VkDescriptorPoolSize> poolSizes{};
    uint32_t maxSets = 1000;
    VkDescriptorPoolCreateFlags poolFlags = 0;
  };
 
  VoxDescriptorPool(
      VoxDevice &device,
      uint32_t maxSets,
      VkDescriptorPoolCreateFlags poolFlags,
      const std::vector<VkDescriptorPoolSize> &poolSizes);
  ~VoxDescriptorPool();
  VoxDescriptorPool(const VoxDescriptorPool &) = delete;
  VoxDescriptorPool &operator=(const VoxDescriptorPool &) = delete;
 
  bool allocateDescriptorSet(
      const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet &descriptor) const;
 
  void freeDescriptors(std::vector<VkDescriptorSet> &descriptors) const;
 
  void resetPool();
 
 private:
  VoxDevice &device;
  VkDescriptorPool descriptorPool;
 
  friend class VoxDescriptorWriter;
};
 
class VoxDescriptorWriter {
 public:
  VoxDescriptorWriter(VoxDescriptorSetLayout &setLayout, VoxDescriptorPool &pool);
 
  VoxDescriptorWriter &writeBuffer(uint32_t binding, VkDescriptorBufferInfo *bufferInfo);
  VoxDescriptorWriter &writeImage(uint32_t binding, VkDescriptorImageInfo *imageInfo);
 
  bool build(VkDescriptorSet &set);
  void overwrite(VkDescriptorSet &set);
 
 private:
  VoxDescriptorSetLayout &setLayout;
  VoxDescriptorPool &pool;
  std::vector<VkWriteDescriptorSet> writes;
};
 
}  // namespace vox
