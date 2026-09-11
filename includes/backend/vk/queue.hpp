#pragma once

#include <optional>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

class QueuePool;
class Backend;

class QueueRef : public HandleRef<VkQueue> {
  //== Atributs ==//
private:
  uint32_t family_idx = ~0u;
  QueueCapabilities caps = {};

  //== Constructors ==//
public:
  QueueRef(HandleRef<VkQueue> handle, uint32_t family_idx,
           QueueCapabilities caps)
      : HandleRef<VkQueue>(handle), family_idx(family_idx), caps(caps) {}

  ///@fn present(SwapchainRef swapchain, uint32_t image_index, SemaphoreRef
  ///*semaphore = nullptr) -> VulkanResult<>
  ///@anchor complete_present
  ///@brief Use this method to queue an image for presentation.
  ///@param [in] swapchain : The swapchain to presente the image.
  ///@param [in] image_index : The swapchain's image index.
  ///@param [in] semaphore : An optional binary semaphore to wait before making
  /// the operation, defaulted to nullptr.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto present(HandleRef<VkSwapchainKHR> swapchain, uint32_t image_index,
               std::optional<HandleRef<VkSemaphore>> semaphore = std::nullopt)
      -> VulkanResult<>;

  ///@fn wait_idle() -> VulkanResult<>
  ///@brief Use this method to wait for the queue to idle.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto wait_idle() -> VulkanResult<>;

  ///@fn create_cmd_pool(CmdPoolCreateFlags create_flags) ->
  /// VulkanResult<CmdPool>
  ///@anchor queue__create_cmd_pool
  ///@brief Use this function to create a command pool buffer.
  ///@return Result::err(VulkanError) if an error occured
  /// else Result::ok(CmdPool).
  auto create_cmd_pool(HandleRef<VkDevice> device,
                       CmdPoolCreateFlags create_flags,
                       const VkAllocationCallbacks* alloc_callbacks = nullptr)
      -> VulkanResult<CmdPool>;

  //== Getters ==//

  ///@fn family_index() const ->uint32_t
  ///@brief Use this method to get the family index of the queue.
  ///@return The family index of the queue.
  [[nodiscard]] inline auto family_index() const -> uint32_t { return family_idx; }
  ///@fn capabilities() const -> QueueCapabilities
  ///@brief Use this function to get the capabilities of the queue.
  ///@return  The capabilities of the queue.
  [[nodiscard]] inline auto capabilities() const -> QueueCapabilities { return caps; }
};

} // namespace mjt::vk
