#pragma once

#include <vector>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

class DescriptorSetLayoutRef : public HandleRef<VkDescriptorSetLayout> {};

using DescriptorSetLayoutRAII =
    HandlerLock<VkDescriptorSetLayout, DestroyerFromDevice>;

class DescriptorSetLayout : public DescriptorSetLayoutRAII {

  //== Constructor ==//
public:
  DescriptorSetLayout(DescriptorSetLayoutRAII&& rval)
      : DescriptorSetLayoutRAII(std::move(rval)) {};

  static auto create(DestroyerFromDevice manager,
                     std::span<const VkDescriptorSetLayoutBinding> bindings,
                     DescriptorSetLayoutCreateFlags flags = {})
      -> VulkanResult<DescriptorSetLayout> {

    VkDescriptorSetLayoutCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .pNext = nullptr,
        .flags = flags,
        .bindingCount = static_cast<uint32_t>(bindings.size()),
        .pBindings = bindings.data(),
    };

    VkDescriptorSetLayout result;
    return MakeVulkanResult(vkCreateDescriptorSetLayout(
                                manager.device, &info, manager.palloc, &result))
        .replace_ok(DescriptorSetLayout{{result, manager}});
  }
};

class DescriptorSetLayoutBuilder {

  //== Attributs ==//
private:
  std::vector<VkDescriptorSetLayoutBinding> bindings = {};

  //== Methods ==//
public:
  auto clear() -> DescriptorSetLayoutBuilder& {
    bindings.clear();
    return *this;
  }

  auto add_binding(uint32_t bind, DescriptorType type, ShaderStages stages = {},
                   uint32_t count = 1, const VkSampler* sampler = nullptr)
      -> DescriptorSetLayoutBuilder& {

    bindings.emplace_back(VkDescriptorSetLayoutBinding{
        .binding = bind,
        .descriptorType = static_cast<VkDescriptorType>(type),
        .descriptorCount = count,
        .stageFlags = stages,
        .pImmutableSamplers = sampler,
    });

    return *this;
  }

  auto build(DestroyerFromDevice manager, ShaderStages stages,
             DescriptorSetLayoutCreateFlags flags =
                 {}) && -> VulkanResult<DescriptorSetLayout> {
    for (auto& b : bindings) b.stageFlags |= stages;

    return DescriptorSetLayout::create(manager, bindings, flags);
  }
};

} // namespace mjt::vk