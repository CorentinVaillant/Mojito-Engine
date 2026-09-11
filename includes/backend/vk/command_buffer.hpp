/*!
 * @file command_buffer.hpp
 *
 * @brief This file contains the definition and implementations of the
 * CommandBuffer class and the ImediateCmd class
 *
 * @date Last update : 10 September 2026
 * @author Corentin Vaillant
 */

#pragma once

#include <cstdint>
#include <functional>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "mjt_utils/assert.hpp"
#include "mjt_utils/result.hpp"

#include "backend/surface.hpp"
#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/fence.hpp"
#include "backend/vk/semaphore.hpp"
#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

// -- Forward declarations

class CmdPool;
class CmdPoolRef;
class Backend;

///@class CmdRef.
///@brief A reference to a Command Buffer.
///@note See @ref HandleRef.
class CmdRef : public HandleRef<VkCommandBuffer> {
public:
  CmdRef(HandleRef<VkCommandBuffer> v) : HandleRef<VkCommandBuffer>(v) {}

  //== Methods ==//
};

using CmdRaii = HandlerLock<VkCommandBuffer, CmdManager>;

///@class CommandBuffer
///@brief A owned Command Buffer vulkan object, use it to dispatch command onto
/// the GPU
class CommandBuffer : public CmdRaii {

  //== Constructors ==//
public:
  CommandBuffer(CmdRaii&& rval) : CmdRaii(std::move(rval)) {}

  static auto create(CmdManager manager, bool secondary = false)
      -> VulkanResult<CommandBuffer> {

    VkCommandBufferAllocateInfo cmd_buff_alloc_info{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext = nullptr,
        .commandPool = manager.cmd_pool,
        .level = secondary ? VK_COMMAND_BUFFER_LEVEL_SECONDARY
                           : VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,

    };

    VkCommandBuffer cmd;
    return MakeVulkanResult(
               vkAllocateCommandBuffers(manager.device,
                                        &cmd_buff_alloc_info, &cmd))
        .replace_ok(CommandBuffer{CmdRaii{cmd, manager}});
  }

  //== Methods ==//
public:
  ///@fn reset
  ///@brief Use this method to reset the command buffer (i.e move the command
  /// buffer to the initial state).
  ///@note You have to be in either recording, executable or invalid state to
  /// reset the command buffer. In the Initial state, you can only move to the
  /// recording state
  ///@param [in] reset_release_ressource : If set to true, the resource owned by
  /// the command buffer will be returned to the parent command pool, else the
  /// command buffer may hold onto memory resources and reuse them when
  /// recording commands.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto reset(bool reset_release_ressource = false) {
    return MakeVulkanResult(vkResetCommandBuffer(
        handle, reset_release_ressource
                    ? VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT
                    : 0x0));
  }

  ///@fn begin
  ///@brief Use this method to move the command buffer to the begin state (i.e
  /// make it hable to record commnands).
  ///@note The command buffe have to be in the initial state.
  ///@param [in] usages : Usages after the begin command.
  ///@param [in] ptr_inheritance_info : optional inheritance info provied by
  /// vulkan, default to nullptr.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto
  begin(BeginCmdUsages usages,
        const VkCommandBufferInheritanceInfo* ptr_inheritance_info = nullptr) {
    VkCommandBufferBeginInfo cmd_begin_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .pNext = nullptr,
        .flags = usages,
        .pInheritanceInfo = ptr_inheritance_info,
    };

    return MakeVulkanResult(vkBeginCommandBuffer(handle, &cmd_begin_info));
  }

  ///@fn end
  ///@brief Use this method to move the command buffer to the executable
  /// state.
  ///@note The command buffer have to be in the recording state.
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto end() { return MakeVulkanResult(vkEndCommandBuffer(handle)); }

  ///@fn submit
  ///@anchor complete_submit
  ///@brief Use this method to move the command buffer from the executable state
  /// to the pending state.
  ///@note If the pending state you have to wait for the command buffer to
  /// execute, if the BeginCmdUsageBit::OneTimeSubmitBit has been passed at the
  /// begin method, the command buffer will be in the invalid state after
  /// execution, else it will be in the executable state again.
  ///
  ///@param [in] signal_fence : An optional fence that will be signaled after
  /// execution, default to nullptr.
  ///@param [in] wait_semaphore : An optional semaphore, that will be waited
  /// before execution, default to nullptr.
  ///@param [in] signal_semaphore : An optional semaphore, that will be signaled
  /// after execution, default to nullptr.
  ///@param [in] wait_stages : Pipeline stage to be waited for.
  ///@param [in] protected_submit : If set to true, the VK_SUBMIT_PROTECTED_BIT
  /// will be set.
  ///
  ///@return a @ref VulkanError if an error occured, else VulkanOk{}.
  auto submit(
      HandleRef<VkQueue> queue,
      std::optional<HandleRef<VkFence>> signal_fence_opt = std::nullopt,
      std::optional<HandleRef<VkSemaphore>> wait_semaphore_opt = std::nullopt,
      std::optional<HandleRef<VkSemaphore>> signal_semaphore_opt = std::nullopt,
      PipelineStages wait_stages = PipelineStage::TopOfPipe,
      bool protected_submit = false) -> VulkanResult<> {

    VkSemaphoreSubmitInfo wait_submit_info;
    if (wait_semaphore_opt)
      wait_submit_info = semaphore_submit_info(wait_semaphore_opt.value(), 0,
                                               wait_stages.flags);

    VkCommandBufferSubmitInfo cmd_submit_info{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
        .pNext = nullptr,
        .commandBuffer = handle,
        .deviceMask = 0,
    };

    VkSemaphoreSubmitInfo signal_submit_info;
    if (signal_semaphore_opt)
      signal_submit_info = semaphore_submit_info(signal_semaphore_opt.value(),
                                                 0, wait_stages.flags);

    VkSubmitInfo2 info{
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
        .pNext = nullptr,
        .flags = protected_submit ? VK_SUBMIT_PROTECTED_BIT
                                  : static_cast<VkSubmitFlagBits>(0x0u),
        .waitSemaphoreInfoCount = wait_semaphore_opt ? 1u : 0u,
        .pWaitSemaphoreInfos = wait_semaphore_opt ? &wait_submit_info : nullptr,
        .commandBufferInfoCount = 1,
        .pCommandBufferInfos = &cmd_submit_info,
        .signalSemaphoreInfoCount = signal_semaphore_opt ? 1u : 0u,
        .pSignalSemaphoreInfos =
            signal_semaphore_opt ? &signal_submit_info : nullptr,
    };

    return MakeVulkanResult(vkQueueSubmit2(
        queue, 1, &info,
        signal_fence_opt ? signal_fence_opt->raw() : VK_NULL_HANDLE));
  }
  //== Getters ==//

  ///@fn ref
  ///@brief Use this function to get a reference to the owned handle hold by the
  /// instance.
  inline auto ref() {
    mjtassert(handle != VK_NULL_HANDLE, "Cmd is null.");
    return CmdRef::try_from(handle).value();
  }

  ///@fn ref
  ///@brief Use this function to get a const reference to the owned handle hold
  /// by the
  /// instance.
  [[nodiscard]] inline auto ref() const -> const CmdRef {
    mjtassert(handle != VK_NULL_HANDLE, "Cmd is null.");
    return static_cast<const CmdRef>((CmdRef::try_from(handle).value()));
  }

  ///@fn operator CmdRef()
  ///@brief Just call this->ref();
  inline operator CmdRef() { return ref(); }

  ///@fn operator const CmdRef()
  ///@brief Just call this->ref();
  inline operator const CmdRef() const { return ref(); }
};

///@class ImediateCmd
///@anchor ImediateCmd
///@brief This is a command buffer, coupled with synchronization structure, use
/// it to execute command that will be not be execute often.
class ImediateCmd {
  friend Backend;
  //== Attributs ==//
  CommandBuffer cmd;
  Fence fence;
  HandleRef<VkQueue> queue;

  //== Constants ==//
public:
  ///@brief 1 minute in nanoseconds
  static constexpr uint64_t ONE_MINUTE = 60'000'000'000;

  //== Constructors ==//
private:
  ImediateCmd(CommandBuffer&& cmd_, Fence&& fence_, HandleRef<VkQueue> queue_)
      : cmd(std::move(cmd_)), fence(std::move(fence_)), queue(queue_) {

    mjtassert(fence.signaled().unwrap() == false,
              "The fence should be valid and unsignal !");
  }

public:
  static auto create(CmdManager manager, HandleRef<VkQueue> queue,
                     bool primary = false) -> VulkanResult<ImediateCmd> {

    auto cmd = CommandBuffer::create(manager, primary);
    if (!cmd)
      return std::move(cmd.unwrap_err());
    auto fence = Fence::create(manager);
    if (!fence)
      return std::move(fence.unwrap_err());

    return ImediateCmd(std::move(cmd.unwrap()), std::move(fence.unwrap()),
                       queue);
  }
  //== Methods ==//
public:
  ///@fn auto submit(std::function<U(CmdRef cmd)> &&functor,uint64_t
  /// fence_timeout)
  ///@anchor U_templated_submit
  ///@brief Abstract all the submit process of the command buffer, use it to
  /// execute a user define function, using a command buffer.
  ///@tparam U : The return type of the users define function.
  ///@param functor : The user define function.
  ///@param fence_timeout : the fence timeout in nanoseconds, defaulted to 1
  /// minute (i.e 60'000'000'000)
  ///@return the result of the function if everything goes well, VulkanErr if an
  /// error occured.
  template <typename U>
  auto submit(std::function<U(CmdRef cmd)>&& functor,
              uint64_t fence_timeout = ONE_MINUTE) -> VulkanResult<U> {
    using Ret = VulkanResult<U>;

///@def RET_IF_ERR(x)
///@internal
///@brief internal macro
#define RET_IF_ERR(x)                                                          \
  do {                                                                         \
    auto res = x;                                                              \
    if (res.is_err())                                                          \
      return Ret::err(std::move(res.unwrap_err()));                            \
  } while (0)

    RET_IF_ERR(fence.reset());
    RET_IF_ERR(cmd.reset());

    RET_IF_ERR(cmd.begin(BeginCmdUsage::OneTimeSubmit));
    auto res = functor(cmd.ref());
    RET_IF_ERR(cmd.end());

    RET_IF_ERR(cmd.submit(queue, fence));
    RET_IF_ERR(fence.wait(fence_timeout));

#undef RET_IF_ERR
    return Ret::ok(std::move(res));
  }

  ///@fn auto submit(std::function<void(CmdRef cmd)> &&functor, uint64_t
  /// fence_timeout)
  ///@brief an overload to suport void returned function for @ref
  /// U_templated_submit "submit".
  ///@return VulkanOk{} if everything goes well, VulkanErr if an
  /// error occured.
  auto submit(std::function<void(CmdRef cmd)>&& functor,
              uint64_t fence_timeout = ONE_MINUTE) -> VulkanResult<> {
    auto ret_func = [&functor](CmdRef cmd) {
      functor(cmd);
      return Ok{};
    };

    return submit<Ok>(ret_func, fence_timeout);
  }
};

} // namespace mjt::vk
