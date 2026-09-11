#include "backend/vk/queue.hpp"
#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/vk_utils.hpp"


namespace mjt::vk {

//===== VulkanQueue =====//

//== Methods ==//

auto QueueRef::present(
  HandleRef<VkSwapchainKHR> swapchain,
    uint32_t image_index,
    std::optional<HandleRef<VkSemaphore>> semaphore) -> VulkanResult<> {

  VkSemaphore wait_semaphore = semaphore ? semaphore->raw() : VK_NULL_HANDLE;
  VkPresentInfoKHR info{
    .sType              = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .pNext              = nullptr,
    .waitSemaphoreCount = semaphore ? 1u : 0u,
    .pWaitSemaphores    = semaphore ? &wait_semaphore : nullptr,
    .swapchainCount     = 1,
    .pSwapchains        = swapchain.ptr(),
    .pImageIndices      = &image_index,
    .pResults           = nullptr,
  };

  return MakeVulkanResult(vkQueuePresentKHR(_val, &info));
}

auto QueueRef::wait_idle() -> VulkanResult<> {
  return MakeVulkanResult(vkQueueWaitIdle(_val));
}

auto QueueRef::create_cmd_pool(
  HandleRef<VkDevice> device,
  CmdPoolCreateFlags create_flags,
  const VkAllocationCallbacks *alloc_callbacks) -> VulkanResult<CmdPool> {



  return CmdPool::create({.device=device, .palloc=alloc_callbacks}, *this, create_flags.flags,family_idx);
}
}