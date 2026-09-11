#pragma once

#include "backend/vk/device_manager.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

struct CmdManager : public DestroyerFromDevice {
  ;
  HandleRef<VkCommandPool> cmd_pool;

  CmdManager(DestroyerFromDevice device_manager,
             HandleRef<VkCommandPool> cmd_pool)
      : DestroyerFromDevice(device_manager), cmd_pool(cmd_pool) {}

  auto destroy(VkCommandBuffer handle) noexcept -> void {
    vkFreeCommandBuffers(device, cmd_pool, 1, &handle);
  }
};

///@class CmdPoolRef
///@brief A reference to a VkCommandPool
///@note See @ref HandleRef.
class CmdPoolRef : public HandleRef<VkCommandPool> {
public:
  CmdPoolRef(HandleRef<VkCommandPool> v) : HandleRef<VkCommandPool>(v) {}
  //== Methods ==//

  ///@fn reset
  ///@brief Resetting a command pool recycles all of the resources from all of
  /// the command buffers allocated from the command pool back to the command
  /// pool. All command buffers that have been allocated from the command pool
  /// are put in the initial state.
  ///@param [in] reset_release_resources : specifies that resetting a command
  /// pool recycles all of the resources from the command pool back to the
  /// system, default to false.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto reset(HandleRef<VkDevice> device, bool reset_release_resources = false)
      -> VulkanResult<> {
    return MakeVulkanResult(vkResetCommandPool(
        device, _val,
        reset_release_resources ? VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT
                                : 0x0));
  }
};

class QueueRef;

using CmdPoolRAII = HandlerLock<VkCommandPool, DestroyerFromDevice>;

///@class CmdPool
///@brief A owned command buffer pool vulkan object, use it to create command
/// buffers. Use a queue to create a command buffer pool.
class CmdPool : public CmdPoolRAII {
  //== Attributs ==//
  HandleRef<VkQueue> queue;

  //== Contstructors ==//
public:
  CmdPool(CmdPoolRAII&& inner, HandleRef<VkQueue> queue)
      : CmdPoolRAII(std::move(inner)), queue(queue) {}

  static auto create(DestroyerFromDevice manager, HandleRef<VkQueue> queue,
                     CmdPoolCreateFlags flags, uint32_t queue_family_index)
      -> VulkanResult<CmdPool> {

    VkCommandPoolCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = flags,
        .queueFamilyIndex = queue_family_index,
    };

    VkCommandPool cmd_pool;
    auto result = MakeVulkanResult(
        vkCreateCommandPool(manager.device, &info, manager.palloc, &cmd_pool));
    if (!result)
      return VulkanResult<CmdPool>::err(std::move(result.unwrap_err()));

    CmdPoolRAII inner{cmd_pool, manager};
    return VulkanResult<CmdPool>::ok(CmdPool{std::move(inner), queue});
  }

  //== Methods ==//
private:
  [[nodiscard]] auto get_device() const { return destroyer.device; }
  [[nodiscard]] auto get_alloc_calls() const { return destroyer.palloc; }

public:
  ///@fn reset
  ///@brief Resetting a command pool recycles all of the resources from all of
  /// the command buffers allocated from the command pool back to the command
  /// pool. All command buffers that have been allocated from the command pool
  /// are put in the initial state.
  ///@param [in] reset_release_resources : specifies that resetting a command
  /// pool recycles all of the resources from the command pool back to the
  /// system, default to false.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto reset(bool reset_release_resources = false) -> VulkanResult<> {
    return ref().reset(get_device(), reset_release_resources);
  }

  //== Getters ==//

  ///@fn ref
  ///@brief Use this method to get a reference to the owned handle hold by the
  /// instance.
  auto ref() -> CmdPoolRef { return CmdPoolRef::try_from(handle).value(); }

  ///@fn operator CmdPoolRef()
  ///@brief Just call this->ref();
  inline operator CmdPoolRef() { return ref(); };

  auto manager() -> CmdManager {
    return CmdManager{{.device = destroyer.device, .palloc = destroyer.palloc},
                      ref()};
  }

  inline operator CmdManager() { return manager(); }
};

} // namespace mjt::vk
