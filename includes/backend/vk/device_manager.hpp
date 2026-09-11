#pragma once

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

struct DestroyerFromDevice {
  HandleRef<VkDevice> device;
  const VkAllocationCallbacks* palloc = nullptr;

#define ADD_MANAGE_FUNCS(Type, func_name)                                      \
  auto destroy(Type handler) -> void { func_name(device, handler, palloc); }

  ADD_MANAGE_FUNCS(VkCommandPool, vkDestroyCommandPool);
  ADD_MANAGE_FUNCS(VkDescriptorPool, vkDestroyDescriptorPool);
  ADD_MANAGE_FUNCS(VkDescriptorSetLayout, vkDestroyDescriptorSetLayout);
  ADD_MANAGE_FUNCS(VkFence, vkDestroyFence);
  ADD_MANAGE_FUNCS(VkSemaphore, vkDestroySemaphore);
  ADD_MANAGE_FUNCS(VkImageView, vkDestroyImageView);
  ADD_MANAGE_FUNCS(VkPipeline, vkDestroyPipeline);
  ADD_MANAGE_FUNCS(VkPipelineLayout, vkDestroyPipelineLayout);
  ADD_MANAGE_FUNCS(VkShaderModule, vkDestroyShaderModule);
  ADD_MANAGE_FUNCS(VkSwapchainKHR, vkDestroySwapchainKHR);
  ADD_MANAGE_FUNCS(VkSampler, vkDestroySampler);

#undef ADD_MANAGE_FUNCS
};

} // namespace mjt::vk