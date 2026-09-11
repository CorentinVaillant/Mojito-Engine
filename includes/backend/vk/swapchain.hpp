#pragma once

#include "backend/surface.hpp"
#include "backend/vk/device_manager.hpp"
#include "mjt_utils/result.hpp"
#include <cstdint>
#include <vector>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_math/vec2.hpp"
namespace mjt::vk {

class SwapchainRef : public HandleRef<VkSwapchainKHR> {
public:
  auto get_image(HandleRef<VkDevice> device)
      -> Result<std::vector<HandleRef<VkImage>>, Error> {
    uint32_t count = ~0u;
    auto res = MakeVulkanResult(
        vkGetSwapchainImagesKHR(device, _val, &count, nullptr));
    if (!res)
      return std::move(res.unwrap_err());
    std::vector<VkImage> images(count);
    res = MakeVulkanResult(
        vkGetSwapchainImagesKHR(device, _val, &count, images.data()));
    if (!res)
      return std::move(res.unwrap_err());

    std::vector<HandleRef<VkImage>> result;
    result.reserve(count);
    for (const auto img : images)
      result.push_back(HandleRef<VkImage>::try_from(img).value());
    return result;
  }
};

using SwapchainRAII = HandlerLock<VkSwapchainKHR, DestroyerFromDevice>;

struct SwapchainCreateInfo {
  SwapchainCreateFlags flags = {};
  uint32_t min_img_count;
  Format img_format;
  ColorSpace color_space;
  U32Vec2 extent;
  PresentMode present_mode;

  ImageUsageFlags image_usages = ImageUsageFlag::ColorAttachment;
  uint32_t image_array_layers = 1u;
  bool sharing_image_concurent;
  std::span<const uint32_t> queue_family_index = {};
  SurfaceTransformFlag pre_transform = SurfaceTransformFlag::Identity;
  CompositeAlphaFlag composite_alpha = CompositeAlphaFlag::Opaque;
  bool clipped = false;
  std::optional<HandleRef<VkSwapchainKHR>> old_swapchain = std::nullopt;
};

class Swapchain : public SwapchainRAII {
  //== Constructors==//
public:
  Swapchain(SwapchainRAII&& rval) : SwapchainRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager, HandleRef<VkSurfaceKHR> surface,
                     SwapchainCreateInfo params) -> VulkanResult<Swapchain> {
    VkSwapchainCreateInfoKHR infos{
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .pNext = nullptr,
        .flags = params.flags,
        .surface = surface.raw(),
        .minImageCount = params.min_img_count,
        .imageFormat = static_cast<VkFormat>(params.img_format),
        .imageColorSpace = static_cast<VkColorSpaceKHR>(params.color_space),
        .imageExtent = to_extent2D(params.extent),
        .imageArrayLayers = params.image_array_layers,
        .imageUsage = params.image_usages,
        .imageSharingMode = params.sharing_image_concurent
                                ? VK_SHARING_MODE_CONCURRENT
                                : VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount =
            static_cast<uint32_t>(params.queue_family_index.size()),
        .pQueueFamilyIndices = params.queue_family_index.data(),
        .preTransform =
            static_cast<VkSurfaceTransformFlagBitsKHR>(params.pre_transform),
        .compositeAlpha =
            static_cast<VkCompositeAlphaFlagBitsKHR>(params.composite_alpha),
        .presentMode = static_cast<VkPresentModeKHR>(params.present_mode),
        .clipped = params.clipped,
        .oldSwapchain = params.old_swapchain.has_value()
                            ? params.old_swapchain->raw()
                            : VK_NULL_HANDLE,
    };

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    return MakeVulkanResult(vkCreateSwapchainKHR(manager.device, &infos,
                                                 manager.palloc, &swapchain))
        .replace_ok(Swapchain{{swapchain, manager}});
  }

  auto get_image() -> Result<std::vector<HandleRef<VkImage>>, Error> {
    return SwapchainRef(this->ref()).get_image(this->destroyer.device);
  }
};

} // namespace mjt::vk