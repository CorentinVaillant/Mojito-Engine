#pragma once

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include <vma/vk_mem_alloc.h>

#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

struct AllocationCreationAdditionals {
  uint32_t memory_type_bits = 0;
  std::optional<HandleRef<VmaPool>> pool = std::nullopt;
  void* p_user_data = nullptr;
  float priority = 0.f;
  VkDeviceSize min_alignment = 0;
};
} // namespace mjt::vk