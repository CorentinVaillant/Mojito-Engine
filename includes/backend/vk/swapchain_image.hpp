#pragma once

#include "backend/surface.hpp"
#include "backend/vk/semaphore.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/enums.hpp"
#include "backend/vk/image_view.hpp"
#include "backend/vk/vk_utils.hpp"
#include "common.hpp"

namespace mjt::vk {

struct SwapchainImageRef {
  HandleRef<VkImage> image;
  ImageViewRef view;
  ImageLayout curr_layout = ImageLayout::Undefined;
  SemaphoreRef render_semaphore;

  //== Methods ==//
  auto
  cmd_change_layout(HandleRef<VkCommandBuffer> cmd, ImageLayout new_layout,
                    ImageAspectFlags aspects_mask,
                    uint32_t src_queue_family_index = VK_QUEUE_FAMILY_IGNORED,
                    uint32_t dst_queue_family_index = VK_QUEUE_FAMILY_IGNORED)
      -> ImageLayout {
    VkImageMemoryBarrier2 img_barrier{
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .pNext = nullptr,

        .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .dstAccessMask =
            VK_ACCESS_2_MEMORY_WRITE_BIT | VK_ACCESS_2_MEMORY_READ_BIT,

        .oldLayout = static_cast<VkImageLayout>(curr_layout),
        .newLayout = static_cast<VkImageLayout>(new_layout),

        .srcQueueFamilyIndex = src_queue_family_index,
        .dstQueueFamilyIndex = dst_queue_family_index,
        .image = image,

        .subresourceRange = VkImageSubresourceRange{
            .aspectMask = aspects_mask,
            .baseMipLevel = 0,
            .levelCount = VK_REMAINING_MIP_LEVELS,
            .baseArrayLayer = 0,
            .layerCount = VK_REMAINING_ARRAY_LAYERS,
        }};

    VkDependencyInfo infos{
        .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .pNext = nullptr,
        .dependencyFlags = 0x0,
        .memoryBarrierCount = 0,
        .pMemoryBarriers = nullptr,
        .bufferMemoryBarrierCount = 0,
        .pBufferMemoryBarriers = nullptr,
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &img_barrier,
    };

    vkCmdPipelineBarrier2(cmd, &infos);

    auto old = static_cast<ImageLayout>(curr_layout);
    curr_layout = new_layout;

    return old;
  }
};

class SwapchainImageCollection {

  //== Attributs ==//
  DestroyerFromDevice manager;
  std::vector<SwapchainImageRef> collection{};

private:
  struct TempSwapchainImage {
    HandleRef<VkImage> image;
    VkImageView view = VK_NULL_HANDLE;
    VkSemaphore render_semaphore = VK_NULL_HANDLE;
  };

  //== Constructors ==//
private:
  SwapchainImageCollection(DestroyerFromDevice manager_,
                           std::vector<SwapchainImageRef>&& collection_)
      : manager(manager_), collection(std::move(collection_)) {
    mjtassert(collection.size() > 0, "The collection should have elements");
  }

public:
  NO_COPY(SwapchainImageCollection);
  SwapchainImageCollection(SwapchainImageCollection&& rval)
      : manager(rval.manager), collection(std::move(rval.collection)) {
    rval.invalidate();
  }
  auto operator=(SwapchainImageCollection&& rval) -> auto& {
    if (this != &rval) {

      if (this->is_valid())
        destroy();

      this->manager = rval.manager;
      this->collection = std::move(rval.collection);

      rval.invalidate();
    }
    return *this;
  }

  static auto create(DestroyerFromDevice manager,
                     HandleRef<VkSwapchainKHR> swapchain,
                     Format swapchain_format)
      -> VulkanResult<SwapchainImageCollection> {

    // Getting images
    uint32_t count = ~0u;
    auto res = MakeVulkanResult(
        vkGetSwapchainImagesKHR(manager.device, swapchain, &count, nullptr));
    if (!res)
      return std::move(res.unwrap_err());
    std::vector<VkImage> images_raw(count);
    res = MakeVulkanResult(vkGetSwapchainImagesKHR(manager.device, swapchain,
                                                   &count, images_raw.data()));
    if (!res)
      return std::move(res.unwrap_err());

    if (count < 1)
      Logger::log_error("(SwapchainImageCollection::create) Got swapchain a "
                        "image count of zero");

    // Building image with sync struct

    VkImageViewCreateInfo view_infos{
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .image = VK_NULL_HANDLE,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = static_cast<VkFormat>(swapchain_format),
        .components = VkComponentMapping{.r = VK_COMPONENT_SWIZZLE_IDENTITY,
                                         .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                                         .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                                         .a = VK_COMPONENT_SWIZZLE_IDENTITY},
        .subresourceRange =
            VkImageSubresourceRange{
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1,
            },
    };

    std::vector<TempSwapchainImage> images;
    images.reserve(count);
    res = VulkanResult<>::ok({});

    for (const auto img_raw : images_raw) {
      auto img = HandleRef<VkImage>::try_from(img_raw).value();

      images.push_back(TempSwapchainImage{.image = img});
      auto& last_img = images.back();

      VkImageView img_view;
      view_infos.image = img_raw;
      res = MakeVulkanResult(vkCreateImageView(manager.device, &view_infos,
                                               manager.palloc, &img_view));
      if (!res)
        break;
      last_img.view = img_view;

      auto render_semaphore = BinarySemaphore::create(manager);
      if (!render_semaphore)
        break;

      last_img.render_semaphore =
          std::move(render_semaphore.unwrap()).discard();
    }

    if (!res) {
      clean_after_create_fail(manager, images);
      return std::move(res.unwrap_err());
    }

    // All good, transfer into the proper struct

    std::vector<SwapchainImageRef> collection_vec;
    collection_vec.reserve(images.size());

    for (auto& img : images)
      collection_vec.emplace_back(SwapchainImageRef{
          .image = img.image,
          .view = {assert_value(ImageViewRef::try_from(img.view))},
          .render_semaphore = {assert_value(
              SemaphoreRef::try_from(img.render_semaphore))},
      });

    return SwapchainImageCollection{manager, std::move(collection_vec)};
  }

  ~SwapchainImageCollection() noexcept {
    if (is_valid())
      destroy();
  }

private:
  static auto clean_after_create_fail(DestroyerFromDevice manager,
                                      std::vector<TempSwapchainImage>& to_clean)
      -> void {

    for (auto& img : to_clean) {
      if (img.view != VK_NULL_HANDLE)
        manager.destroy(img.view);
      if (img.render_semaphore != VK_NULL_HANDLE)
        manager.destroy(img.render_semaphore);
    }
  }

  //== Methods ==//
public:
  auto request(HandleRef<VkSwapchainKHR> swapchain,
               std::optional<HandleRef<VkSemaphore>> semaphore = std::nullopt,
               std::optional<HandleRef<VkFence>> fence = std::nullopt,
               uint64_t timeout = UINT64_MAX) -> auto {
    uint32_t img_index;

    return MakeVulkanResult(vkAcquireNextImageKHR(
                                manager.device, swapchain, timeout,
                                semaphore ? semaphore->raw() : VK_NULL_HANDLE,
                                fence ? fence->raw() : VK_NULL_HANDLE,
                                &img_index))
        .replace_ok(
            std::tuple{SwapchainImageRef(collection[img_index]), img_index});
  }

private:
  [[nodiscard]] auto is_valid() const noexcept -> bool {
    return !this->collection.empty();
  }
  auto invalidate() noexcept -> void { this->collection.clear(); }
  auto destroy() noexcept -> void {
    for (auto ref : collection) {
      manager.destroy(ref.render_semaphore);
      manager.destroy(ref.view);
    }
  }
};

} // namespace mjt::vk