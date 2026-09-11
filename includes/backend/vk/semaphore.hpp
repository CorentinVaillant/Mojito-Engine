#pragma once

#include "backend/vk/device_manager.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

static inline auto
semaphore_submit_info(const HandleRef<VkSemaphore> semaphore, uint64_t value,
                      PipelineStages2 stage_mask, uint32_t device_index = 0) {
  return VkSemaphoreSubmitInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
      .pNext = nullptr,
      .semaphore = semaphore,
      .value = value,
      .stageMask = stage_mask,
      .deviceIndex = device_index,
  };
}
class SemaphoreRef : public HandleRef<VkSemaphore> {
public:
  SemaphoreRef(const HandleRef<VkSemaphore>& val)
      : HandleRef<VkSemaphore>(val) {}

  //== Methods ==//
  [[nodiscard]] auto inline submit_info(uint64_t value,
                                        PipelineStages2 stage_mask,
                                        uint32_t device_index = 0) const {
    return semaphore_submit_info(*this, value, stage_mask, device_index);
  }
};

using SemaphoreRAII = HandlerLock<VkSemaphore, DestroyerFromDevice>;

class BinarySemaphore : public SemaphoreRAII {

  //== Constructors ==//
public:
  BinarySemaphore(SemaphoreRAII&& rval) : SemaphoreRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager)
      -> VulkanResult<BinarySemaphore> {

    VkSemaphoreCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {}, // Reserved
    };

    VkSemaphore result;
    return MakeVulkanResult(vkCreateSemaphore(manager.device, &info,
                                              manager.palloc, &result))
        .replace_ok(BinarySemaphore{{result, manager}});
  }
};

class TimelineSemaphore : public SemaphoreRAII {

  //== Constructors ==//
public:
  TimelineSemaphore(SemaphoreRAII&& rval) : SemaphoreRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager, uint64_t init_val)
      -> VulkanResult<TimelineSemaphore> {

    VkSemaphoreTypeCreateInfo type_info{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
        .pNext = nullptr,
        .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE,
        .initialValue = init_val};

    VkSemaphoreCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = &type_info,
        .flags = {}, // Reserved
    };

    VkSemaphore result;
    return MakeVulkanResult(vkCreateSemaphore(manager.device, &info,
                                              manager.palloc, &result))
        .replace_ok(TimelineSemaphore{{result, manager}});
  }
};

} // namespace mjt::vk