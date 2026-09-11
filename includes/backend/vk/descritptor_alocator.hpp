#pragma once

#include "common.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/descriptor_set.hpp"
#include "backend/vk/enums.hpp"

#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

class IDescriptorAllocator {
  virtual auto allocate(HandleRef<VkDescriptorSetLayout> layout)
      -> VulkanResult<DescriptorSetRef> = 0;
};

struct PoolSizeRatio {
  DescriptorType type;
  float ratio;
};

class DescriptorAllocatorGrowable : public IDescriptorAllocator {

  //== Attributs ==//
  DestroyerFromDevice manager;
  std::vector<PoolSizeRatio> _ratios = {};
  std::vector<HandleRef<VkDescriptorPool>> _full_pools = {};
  std::vector<HandleRef<VkDescriptorPool>> _ready_pools = {};
  uint32_t _set_per_pool = 0;
  DescriptorPoolCreateFlags flags = {};

  static constexpr uint32_t MAX_SIZE = 2048;

  //== Constructor ==//
private:
  DescriptorAllocatorGrowable(DestroyerFromDevice manager,
                              std::span<const PoolSizeRatio> ratios,
                              HandleRef<VkDescriptorPool> first_pool,
                              uint32_t set_per_pool,
                              DescriptorPoolCreateFlags flags)
      : manager(manager), _ratios(ratios.begin(), ratios.end()),
        _ready_pools({first_pool}), _set_per_pool(set_per_pool), flags(flags) {}

public:
  NO_COPY(DescriptorAllocatorGrowable);
  EXPLICIT_MOVE(DescriptorAllocatorGrowable);

  static auto create(DestroyerFromDevice manager, uint32_t initial_sets,
                     std::span<const PoolSizeRatio> ratios,
                     DescriptorPoolCreateFlags flags = {})
      -> VulkanResult<DescriptorAllocatorGrowable> {

    auto first_pool_res = create_pool(manager, initial_sets, ratios, flags);
    if (!first_pool_res)
      return std::move(first_pool_res.unwrap_err());

    return DescriptorAllocatorGrowable{
        manager, ratios, first_pool_res.unwrap(),
        static_cast<uint32_t>(initial_sets + (initial_sets >> 1)), flags};
  }

  ~DescriptorAllocatorGrowable() {
    for (auto& pool : _full_pools)
      vkDestroyDescriptorPool(manager.device, pool, manager.palloc);
    for (auto& pool : _ready_pools)
      vkDestroyDescriptorPool(manager.device, pool, manager.palloc);

    // The rest will be default destruct (vec to empty vec, ect..)
  }

  //== Methods ==//

  auto allocate(HandleRef<VkDescriptorSetLayout> layout)
      -> VulkanResult<DescriptorSetRef> final {

    auto to_use_res = get_pool();
    if (!to_use_res)
      return std::move(to_use_res.unwrap_err());

    auto res = DescriptorSetRef::create(manager.device, to_use_res.unwrap(), layout);

    if (!res) {
      if (res.unwrap_err().get_code() == VK_ERROR_OUT_OF_POOL_MEMORY) {
        _full_pools.emplace_back(to_use_res.unwrap());
        to_use_res = get_pool();
        if (!to_use_res)
          return std::move(to_use_res.unwrap_err());

        res = DescriptorSetRef::create(manager.device, to_use_res.unwrap(), layout);

      } else {
        return std::move(res.unwrap_err());
      }
    }

    _ready_pools.emplace_back(to_use_res.unwrap());
    return res;
  }

  auto clear_pool() {
    VulkanResult<> res = Ok{};
    for (auto p : _ready_pools) {
      res = MakeVulkanResult(vkResetDescriptorPool(manager.device, p, {}));
      if (!res)
        return res;
    }
    for (auto p : _full_pools) {
      res = MakeVulkanResult(vkResetDescriptorPool(manager.device, p, {}));
      if (!res)
        return res;
      _ready_pools.push_back(p);
    }

    _full_pools.clear();
    return res;
  }

private:
  static auto create_pool(DestroyerFromDevice manager, uint32_t set_count,
                          std::span<const PoolSizeRatio> ratios,
                          DescriptorPoolCreateFlags flags)
      -> VulkanResult<HandleRef<VkDescriptorPool>> {

    std::vector<VkDescriptorPoolSize> pool_sizes;
    for (PoolSizeRatio ratio : ratios) {
      pool_sizes.push_back(VkDescriptorPoolSize{
          .type = static_cast<VkDescriptorType>(ratio.type),
          .descriptorCount = static_cast<uint32_t>(
              ratio.ratio * static_cast<float>(set_count))});
    }

    VkDescriptorPoolCreateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = flags,
        .maxSets = set_count,
        .poolSizeCount = static_cast<uint32_t>(pool_sizes.size()),
        .pPoolSizes = pool_sizes.data(),
    };

    VkDescriptorPool raw_pool;
    return MakeVulkanResult(vkCreateDescriptorPool(manager.device, &infos,
                                                   manager.palloc, &raw_pool))
        .replace_ok(HandleRef<VkDescriptorPool>::try_from(raw_pool)
                        .value()); // try_from could not return std::nullopt;
  }

  auto get_pool() -> VulkanResult<HandleRef<VkDescriptorPool>> {

    if (_ready_pools.size() != 0) {
      auto new_pool = _ready_pools.back();
      _ready_pools.pop_back();
      return new_pool;
    } else {
      auto res = create_pool(this->manager, _set_per_pool, _ratios, flags);
      if (!res)
        return res;

      _set_per_pool += _set_per_pool >> 1;
      if (_set_per_pool > MAX_SIZE)
        _set_per_pool = MAX_SIZE;

      return res;
    }
  }
};

} // namespace mjt::vk