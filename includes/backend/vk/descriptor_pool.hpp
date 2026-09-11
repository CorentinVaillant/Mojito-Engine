#pragma once

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/descriptor_set.hpp"
#include "backend/vk/descritptor_alocator.hpp"
#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

class DescriptorPoolRef : public HandleRef<VkDescriptorPool> {};

using DescriptorPoolRAII = HandlerLock<VkDescriptorPool, DestroyerFromDevice>;

class DescriptorPool : public DescriptorPoolRAII, public IDescriptorAllocator {

  //== Constructors ==//
public:
  DescriptorPool(DescriptorPoolRAII&& rval)
      : DescriptorPoolRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager, uint32_t max_set,
                     std::span<const VkDescriptorPoolSize> pool_sizes,
                     DescriptorPoolCreateFlags flags = {})
      -> VulkanResult<DescriptorPool> {

    VkDescriptorPoolCreateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = flags,
        .maxSets = max_set,
        .poolSizeCount = static_cast<uint32_t>(pool_sizes.size()),
        .pPoolSizes = pool_sizes.data(),
    };

    VkDescriptorPool result;
    return MakeVulkanResult(vkCreateDescriptorPool(manager.device, &infos,
                                                   manager.palloc, &result))
        .replace_ok(DescriptorPool{{result, manager}});
  }

  static auto create(DestroyerFromDevice manager, uint32_t max_set,
                     std::span<const PoolSizeRatio> pool_sizes,
                     DescriptorPoolCreateFlags flags = {}) -> auto {

    std::vector<VkDescriptorPoolSize> descriptor_pool_size(pool_sizes.size());
    for (size_t i = 0; i < pool_sizes.size(); i++) {
      descriptor_pool_size[i].type =
          static_cast<VkDescriptorType>(pool_sizes[i].type);
      descriptor_pool_size[i].descriptorCount = static_cast<uint32_t>(
          pool_sizes[i].ratio * static_cast<float>(max_set));
    }

    return create(manager, max_set, descriptor_pool_size, flags);
  }

  auto allocate(HandleRef<VkDescriptorSetLayout> layout)
      -> VulkanResult<DescriptorSetRef> final {
    return DescriptorSetRef::create(this->destroyer.device,*this, layout);
  }
};
} // namespace mjt::vk