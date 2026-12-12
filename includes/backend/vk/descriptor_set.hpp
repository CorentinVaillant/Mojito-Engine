#pragma once

#include <deque>
#include <vector>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_utils/assert.hpp"
namespace mjt::vk {

//== DescriptorSet Helper structs ==//

struct DescriptorWriter {
  std::deque<VkDescriptorImageInfo> image_infos;
  std::deque<VkDescriptorBufferInfo> buffer_infos;
  std::vector<VkWriteDescriptorSet> writes;

  auto write_image(uint32_t binding, HandleRef<VkImageView> view,
                   ImageLayout layout, DescriptorType type,
                   std::optional<HandleRef<VkSampler>> sampler = std::nullopt,
                   uint32_t index = 0) -> auto& {
    auto& info = image_infos.emplace_back(VkDescriptorImageInfo{
        .sampler = sampler ? sampler.value().raw() : VK_NULL_HANDLE,
        .imageView = view,
        .imageLayout = static_cast<VkImageLayout>(layout),
    });

    writes.emplace_back(VkWriteDescriptorSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = VK_NULL_HANDLE, // left empty for now
        .dstBinding = binding,

        .dstArrayElement = index,
        .descriptorCount = 1,
        .descriptorType = static_cast<VkDescriptorType>(type),
        .pImageInfo = &info,
        .pBufferInfo = nullptr,
        .pTexelBufferView = nullptr,

    });
    return *this;
  }

  auto write_sampler(uint32_t binding, HandleRef<VkSampler> sampler) -> auto& {

    auto& info = image_infos.emplace_back(VkDescriptorImageInfo{
        .sampler = sampler,
        .imageView = VK_NULL_HANDLE,
        .imageLayout = {},
    });

    writes.emplace_back(VkWriteDescriptorSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = VK_NULL_HANDLE, // left empty for now
        .dstBinding = binding,

        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER,
        .pImageInfo = &info,
        .pBufferInfo = nullptr,
        .pTexelBufferView = nullptr,

    });
    return *this;
  }

  auto write_buffer(uint32_t binding, HandleRef<VkBuffer> buffer, size_t size,
                    size_t offset, DescriptorType type,
                    uint32_t inline_uniform_block_offset = 0) -> auto& {
    VkDescriptorBufferInfo& info =
        buffer_infos.emplace_back(VkDescriptorBufferInfo{
            .buffer = buffer,
            .offset = offset,
            .range = size,
        });

    writes.emplace_back(VkWriteDescriptorSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = VK_NULL_HANDLE, // left empty for now
        .dstBinding = binding,

        .dstArrayElement = inline_uniform_block_offset,
        .descriptorCount = 1,
        .descriptorType = static_cast<VkDescriptorType>(type),
        .pImageInfo = nullptr,
        .pBufferInfo = &info,
        .pTexelBufferView = nullptr,
    });
    return *this;
  }

  auto clear() -> auto& {
    image_infos.clear();
    buffer_infos.clear();
    writes.clear();

    return *this;
  }
  void update_set(HandleRef<VkDevice> device, HandleRef<VkDescriptorSet> set) {
    for (auto& w : writes) w.dstSet = set;

    vkUpdateDescriptorSets(device, static_cast<uint32_t>(writes.size()),
                           writes.data(), 0, nullptr);
  }
};

//== DescriptorSet ==//

class DescriptorSetRef : public HandleRef<VkDescriptorSet> {
public:
  DescriptorSetRef(HandleRef<VkDescriptorSet> val)
      : HandleRef<VkDescriptorSet>(val) {}

  //== Constructor ==//

  static auto create(HandleRef<VkDevice> device,
                     HandleRef<VkDescriptorPool> pool,
                     HandleRef<VkDescriptorSetLayout> layout)
      -> VulkanResult<DescriptorSetRef> {
    const VkDescriptorSetLayout raw_layout = layout.raw();

    VkDescriptorSetAllocateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &raw_layout,
    };

    VkDescriptorSet result;
    return MakeVulkanResult(vkAllocateDescriptorSets(device, &infos, &result))
        .replace_ok(
            DescriptorSetRef(assert_value(DescriptorSetRef::try_from(result))));
  }

  static auto
  create_vec(HandleRef<VkDevice> device, HandleRef<VkDescriptorPool> pool,
             std::span<const HandleRef<VkDescriptorSetLayout>> layout)
      -> VulkanResult<std::vector<DescriptorSetRef>> {

    static_assert(
        sizeof(HandleRef<VkDescriptorSetLayout>) ==
                sizeof(VkDescriptorSetLayout) &&
            alignof(HandleRef<VkDescriptorSetLayout>) ==
                alignof(VkDescriptorSetLayout),
        "The HandleRef should be the same sizes has VkDescriptorSetLayout");

    VkDescriptorSetAllocateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = pool,
        .descriptorSetCount = static_cast<uint32_t>(layout.size()),
        .pSetLayouts =
            reinterpret_cast<const VkDescriptorSetLayout*>(layout.data()),
    };

    std::vector<VkDescriptorSet> result_raw(layout.size());

    auto res = MakeVulkanResult(
        vkAllocateDescriptorSets(device, &infos, result_raw.data()));

    if (!res)
      return std::move(res.unwrap_err());

    std::vector<DescriptorSetRef> result;
    result.reserve(layout.size());

    for (auto raw : result_raw)
      result.emplace_back(assert_value(DescriptorSetRef::try_from(raw)));

    return result;
  }

  //== Methods ==//
  auto bind(HandleRef<VkCommandBuffer> cmd, PipelineBindPoint bind_point,
            HandleRef<VkPipelineLayout> layout) -> void {
    vkCmdBindDescriptorSets(cmd, static_cast<VkPipelineBindPoint>(bind_point),
                            layout, 0, 1, &_val, 0, nullptr);
  }
};

struct DescriptorSetDestroyer : public DestroyerFromDevice {
  HandleRef<VkDescriptorPool> pool;

  DescriptorSetDestroyer(DestroyerFromDevice manager,
                         HandleRef<VkDescriptorPool> pool)
      : DestroyerFromDevice(manager), pool(pool) {}

  auto destroy(VkDescriptorSet descr_set) {
    vkFreeDescriptorSets(device, pool, 1, &descr_set);
  }
};

using DescriptorSetRAII = HandlerLock<VkDescriptorSet, DescriptorSetDestroyer>;

class DescriptorSetFreeable : public DescriptorSetRAII {

  //== Constructors ==//
public:
  DescriptorSetFreeable(DescriptorSetRAII&& rval)
      : DescriptorSetRAII(std::move(rval)) {}

  static auto create(DescriptorSetDestroyer manager,
                     HandleRef<VkDescriptorSetLayout> layout)
      -> VulkanResult<DescriptorSetFreeable> {
    const VkDescriptorSetLayout raw_layout = layout.raw();

    VkDescriptorSetAllocateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = manager.pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &raw_layout,
    };

    VkDescriptorSet result;
    return MakeVulkanResult(
               vkAllocateDescriptorSets(manager.device, &infos, &result))
        .replace_ok(DescriptorSetFreeable{{result, manager}});
  }

  static auto
  create_vec(DescriptorSetDestroyer manager, HandleRef<VkDescriptorPool> pool,
             std::span<const HandleRef<VkDescriptorSetLayout>> layout)
      -> VulkanResult<std::vector<DescriptorSetFreeable>> {

    static_assert(
        sizeof(HandleRef<VkDescriptorSetLayout>) ==
                sizeof(VkDescriptorSetLayout) &&
            alignof(HandleRef<VkDescriptorSetLayout>) ==
                alignof(VkDescriptorSetLayout),
        "The HandleRef should be the same sizes has VkDescriptorSetLayout");

    VkDescriptorSetAllocateInfo infos{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = pool,
        .descriptorSetCount = static_cast<uint32_t>(layout.size()),
        .pSetLayouts =
            reinterpret_cast<const VkDescriptorSetLayout*>(layout.data()),
    };

    std::vector<VkDescriptorSet> result_raw(layout.size());

    auto res = MakeVulkanResult(
        vkAllocateDescriptorSets(manager.device, &infos, result_raw.data()));

    if (!res)
      return std::move(res.unwrap_err());

    std::vector<DescriptorSetFreeable> result;
    result.reserve(layout.size());

    for (auto raw : result_raw)
      result.emplace_back(DescriptorSetFreeable{{raw, manager}});

    return result;
  }
};

} // namespace mjt::vk
