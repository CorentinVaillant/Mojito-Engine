#pragma once

#include <utility>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/surface.hpp"
#include "backend/vk/buffer.hpp"
#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/command_buffer.hpp"
#include "backend/vk/descritptor_alocator.hpp"
#include "backend/vk/device_manager.hpp"
#include "backend/vk/fence.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/semaphore.hpp"
#include "engine/engine_core.hpp"
#include "mjt_utils/assert.hpp"
#include <backend/vk/vk_utils.hpp>

namespace mjt {

class FrameData {
  //== Attributs ==//
  vk::HandleDestructionQueue<vk::CmdManager> destruction_queue;
  VkSemaphore swapchain_semaphore;
  vk::FenceRef render_fence;
  vk::HandleRef<VkCommandBuffer> cmd;

  vk::DescriptorAllocatorGrowable descriptor_allocator;

  //== Constructors ==//
private:
  FrameData(vk::HandleDestructionQueue<vk::CmdManager>&& destruction_queue_,
            vk::HandleRef<VkSemaphore> swapchain_semaphore_,
            vk::FenceRef fence_, vk::HandleRef<VkCommandBuffer> cmd_,
            vk::DescriptorAllocatorGrowable&& descriptor_allocator_)
      : destruction_queue(std::move(destruction_queue_)),
        swapchain_semaphore(swapchain_semaphore_), render_fence(fence_),
        cmd(cmd_), descriptor_allocator(std::move(descriptor_allocator_)) {}

public:
  FrameData(FrameData&& rval)
      : destruction_queue(std::move(rval.destruction_queue)),
        swapchain_semaphore(std::move(rval.swapchain_semaphore)),
        render_fence(std::move(rval.render_fence)), cmd(std::move(rval.cmd)),
        descriptor_allocator(std::move(rval.descriptor_allocator)) {
    rval.invalidate();
  }

  auto operator=(FrameData&& rval) -> FrameData& {
    if (this != &rval) {
      if (this->is_valid())
        this->destroy();

      this->destruction_queue = std::move(rval.destruction_queue);
      this->swapchain_semaphore = std::move(rval.swapchain_semaphore);
      this->render_fence = std::move(rval.render_fence);
      this->cmd = std::move(rval.cmd);

      rval.invalidate();
    }
    return *this;
  }

  static auto create(vk::DestroyerFromDevice manager,
                     vk::HandleRef<VkQueue> queue, uint32_t queue_familly_idx,
                     uint32_t initial_sets,
                     std::span<const vk::PoolSizeRatio> ratios)
      -> vk::VulkanResult<FrameData> {
    auto swapchain_semaphore_ret = vk::BinarySemaphore::create(manager);
    if (!swapchain_semaphore_ret)
      return {std::move(swapchain_semaphore_ret.unwrap_err())};

    auto render_semaphore_ret = vk::BinarySemaphore::create(manager);
    if (!render_semaphore_ret)
      return {std::move(render_semaphore_ret.unwrap_err())};

    auto fence_ret = vk::Fence::create(manager, true);
    if (!fence_ret)
      return {std::move(fence_ret.unwrap_err())};

    auto cmd_pool_ret = vk::CmdPool::create(
        manager, queue, {vk::CmdPoolCreateFlag::ResetCommandBuffer},
        queue_familly_idx);
    if (!cmd_pool_ret)
      return {std::move(cmd_pool_ret.unwrap_err())};

    auto cmd_pool_ref = std::move(cmd_pool_ret.unwrap()).discard();

    vk::CmdManager cmd_manager = vk::CmdManager{manager, cmd_pool_ref};

    auto cmd_ret = vk::CommandBuffer::create(cmd_manager);
    if (!cmd_ret)
      return {std::move(cmd_ret.unwrap_err())};

    auto descr_allocator_ret = vk::DescriptorAllocatorGrowable::create(
        cmd_manager, initial_sets, ratios);
    if (!descr_allocator_ret)
      return {std::move(descr_allocator_ret.unwrap_err())};

    return FrameData{{std::forward<vk::CmdManager>(cmd_manager)},
                     std::move(swapchain_semaphore_ret.unwrap()).discard(),
                     std::move(fence_ret.unwrap()).discard(),
                     std::move(cmd_ret.unwrap()).discard(),
                     std::move(descr_allocator_ret.unwrap())};
  }

  ~FrameData() {
    if (is_valid()) {
      destroy();
      invalidate();
    }
  }

  //== Getters ==//
public:
  auto get_swapchain_semaphore() -> vk::SemaphoreRef {
    return assert_value(vk::SemaphoreRef::try_from(swapchain_semaphore));
  }
  auto get_render_fence() { return render_fence; }
  auto get_descriptor_allocator() -> auto& {
    return this->descriptor_allocator;
  }

  auto get_destroyer() & -> vk::CmdManager {
    return destruction_queue.get_destroyer();
  }

  auto get_delete_queue() -> auto& { return this->destruction_queue; }

  //== Methods ==//
private:
  auto invalidate() noexcept -> void { swapchain_semaphore = VK_NULL_HANDLE; }
  [[nodiscard]] auto is_valid() const noexcept -> bool {
    return swapchain_semaphore != VK_NULL_HANDLE;
  }
  auto destroy() noexcept -> void {
    assert_ok(render_fence.wait(get_destroyer().device),
              "Render fence failed to wait");

    vkDestroySemaphore(get_destroyer().device, swapchain_semaphore,
                       get_destroyer().palloc);
    vkDestroyFence(get_destroyer().device, render_fence,
                   get_destroyer().palloc);

    VkCommandPool cmd_pool = destruction_queue.get_destroyer().cmd_pool.raw();
    vk::DestroyerFromDevice destr = get_destroyer();
    destr.destroy(cmd_pool);
    destruction_queue.clear();
  }

public:
  auto wait_render_fence() -> vk::VulkanResult<> {
    return this->render_fence.wait(get_destroyer().device);
  }
  auto reset_render_fence() -> vk::VulkanResult<> {
    return this->render_fence.reset(get_destroyer().device);
  }

  auto add_buffer_to_delete_queue(vk::BufferRAII&& buffer) -> auto {
    auto destroyer = buffer.get_destroyer();
    auto ref = std::move(buffer).discard();
    destruction_queue.add_functor(
        [destroyer, ref]([[maybe_unused]] auto _) -> void {
          destroyer.destroy(ref);
        });

    return ref;
  }

  auto add_image_to_delete_queue(vk::ImageRAII&& image) -> auto {
    auto destroyer = image.get_destroyer();
    auto ref = std::move(image).discard();
    destruction_queue.add_functor(
        [destroyer, ref]([[maybe_unused]] auto _) -> void {
          destroyer.destroy(ref);
        });

    return ref;
  }

  auto flush_delete_queue() -> void { return this->destruction_queue.clear(); }
  auto clear_descriptor_pool() -> auto {
    return this->descriptor_allocator.clear_pool();
  }

  auto request_swapchain_image(EngineCore& core)
      -> vk::VulkanResult<std::tuple<vk::SwapchainImageRef, uint32_t>> {
    return core.swapchain_images.request(core.swapchain,
                                         get_swapchain_semaphore());
  }

  auto record_cmd(std::function<void(vk::CommandBuffer&)>&& record_func)
      -> vk::VulkanResult<> {
    auto cmd_raii = vk::CommandBuffer(vk::CmdRaii{this->cmd, get_destroyer()});

    vk::VulkanResult<> res = vk::Ok{};

    res = cmd_raii.reset();
    if (!res)
      return res;
    res = cmd_raii.begin(vk::BeginCmdUsage::OneTimeSubmit);
    if (!res)
      return res;

    record_func(cmd_raii);

    res = cmd_raii.end();

    std::move(cmd_raii).discard();

    return res;
  }

  auto submit_cmd(vk::HandleRef<VkQueue> queue,
                  vk::HandleRef<VkSemaphore> render_semaphore)
      -> vk::VulkanResult<> {

    vk::VulkanResult<> res = vk::Ok{};

    VkCommandBufferSubmitInfo cmd_infos{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
        .pNext = nullptr,
        .commandBuffer = cmd,
        .deviceMask = 0,
    };

    VkSemaphoreSubmitInfo wait_info{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
        .pNext = nullptr,
        .semaphore = swapchain_semaphore,
        .value = 1,
        .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR,
        .deviceIndex = 0,
    };

    VkSemaphoreSubmitInfo signal_info{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
        .pNext = nullptr,
        .semaphore = render_semaphore,
        .value = 1,
        .stageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT,
        .deviceIndex = 0,
    };

    VkSubmitInfo2 info{.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
                       .pNext = nullptr,
                       .flags = {},
                       .waitSemaphoreInfoCount = 1,
                       .pWaitSemaphoreInfos = &wait_info,
                       .commandBufferInfoCount = 1,
                       .pCommandBufferInfos = &cmd_infos,
                       .signalSemaphoreInfoCount = 1,
                       .pSignalSemaphoreInfos = &signal_info};

    vkQueueSubmit2(queue, 1, &info, render_fence);

    return res;
  }
};

} // namespace mjt