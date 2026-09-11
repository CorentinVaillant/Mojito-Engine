#pragma once

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/device.hpp"
#include "backend/vk/device_manager.hpp"
#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

class FenceRef : public HandleRef<VkFence> {

public:
  HANDLE_REF_USING(VkFence);
  FenceRef(const HandleRef<VkFence>& ref) : HandleRef<VkFence>(ref) {}

  ///@brief Use this method to see if the fence is signaled, by using
  /// vkGetFenceStatus
  ///@return
  /// - Ok(true) signaled
  /// - Ok(false) if not
  /// - Err(...) if an other error than `VK_NOT_READY` is returned
  [[nodiscard]] auto signaled(DeviceRef device) const -> VulkanResult<bool> {
    auto ret = vkGetFenceStatus(device, _val);
    switch (ret) {
    case VK_SUCCESS:
      return VulkanResult<bool>::ok(true);
    case VK_NOT_READY:
      return VulkanResult<bool>::ok(false);
    default:
      return vulkan_result(ret, "vkGetFenceStatus(device, val)").replace_ok(false /*Dummy value, to pass from VulkanResult<> to VulkanResult<bool>*/);
    }
  }

  [[nodiscard]] auto wait(HandleRef<VkDevice> device,
                          uint64_t timeout = UINT64_MAX) const
      -> VulkanResult<> {
    return MakeVulkanResult(
        vkWaitForFences(device, 1, &_val, VK_TRUE, timeout));
  }

  [[nodiscard]] auto reset(HandleRef<VkDevice> device) const -> VulkanResult<> {
    return MakeVulkanResult(vkResetFences(device, 1, &_val));
  }
};
using FenceRAII = HandlerLock<VkFence, DestroyerFromDevice>;
class Fence : public FenceRAII {

  //== Constructors ==//
public:
  using FenceRAII::FenceRAII;
  Fence(FenceRAII&& rval) noexcept : FenceRAII(std::move(rval)) {}
  auto operator=(FenceRAII&& rval) -> Fence& {
    FenceRAII::operator=(std::move(rval));
    return *this;
  }
  Fence(Fence&& rval) noexcept : FenceRAII(std::move(rval)) {}
  auto operator=(Fence&& rval) noexcept -> Fence& {
    if (this != &rval) {
      FenceRAII::operator=(std::move(rval));
    }
    return *this;
  }

  static auto create(DestroyerFromDevice manager, bool signaled = false)
      -> VulkanResult<Fence> {
    VkFenceCreateInfo infos{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .pNext = nullptr,
        .flags =
            signaled ? VK_FENCE_CREATE_SIGNALED_BIT : VkFenceCreateFlagBits{},
    };

    VkFence result{};
    return MakeVulkanResult(
               vkCreateFence(manager.device, &infos, manager.palloc, &result))
        .replace_ok(Fence{FenceRAII{result, manager}});
  }
  //== Methods ==//
private:
  [[nodiscard]] auto get_device() const { return destroyer.device; }

public:
  [[nodiscard]] auto ref() const -> FenceRef { return {FenceRAII::ref()}; }
  operator FenceRef() const { return ref(); }

  ///@brief Use this method to see if the fence is signaled, by using
  /// vkGetFenceStatus
  ///@return
  /// - Ok(true) signaled
  /// - Ok(false) if not
  /// - Err(...) if an other error than `VK_NOT_READY` is returned
  [[nodiscard]] auto signaled() const -> VulkanResult<bool> {
    return ref().signaled(get_device());
  }

  [[nodiscard]] auto wait(uint64_t timeout = UINT64_MAX) const
      -> VulkanResult<> {
    return ref().wait(get_device(), timeout);
  }

  [[nodiscard]] auto reset() const -> VulkanResult<> {
    return ref().reset(get_device());
  }
};

} // namespace mjt::vk