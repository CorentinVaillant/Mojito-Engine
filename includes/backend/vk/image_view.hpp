#pragma once

#include "backend/vk/enums.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/device_manager.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_utils/result.hpp"
namespace mjt::vk {

class ImageViewRef : public HandleRef<VkImageView> {};

using ImageViewRAII = HandlerLock<VkImageView, DestroyerFromDevice>;

class ImageView : public ImageViewRAII {

  //== Constructors ==//
public:
  ImageView(ImageViewRAII&& rval) : ImageViewRAII(std::move(rval)) {}
  static auto
  create(DestroyerFromDevice manager, HandleRef<VkImage> image,
         ImageViewType view_type, Format format, ImageAspectFlags aspects,
         uint32_t base_mip_level, uint32_t level_count,
         uint32_t base_array_layer = 0, uint32_t layer_count = 1,
         ImageViewCreateFlags flags = {},
         std::array<ComponentSwizzle, 4> component_mapping = {
             ComponentSwizzle::Identity, ComponentSwizzle::Identity,
             ComponentSwizzle::Identity,
             ComponentSwizzle::Identity}) -> Result<ImageView, Error> {

    const VkImageViewCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .pNext = nullptr,
        .flags = flags,
        .image = image,
        .viewType = static_cast<VkImageViewType>(view_type),
        .format = static_cast<VkFormat>(format),
        .components =
            VkComponentMapping{
                .r = static_cast<VkComponentSwizzle>(component_mapping[0]),
                .g = static_cast<VkComponentSwizzle>(component_mapping[1]),
                .b = static_cast<VkComponentSwizzle>(component_mapping[2]),
                .a = static_cast<VkComponentSwizzle>(component_mapping[3]),
            },
        .subresourceRange =
            VkImageSubresourceRange{
                .aspectMask = aspects,
                .baseMipLevel = base_mip_level,
                .levelCount = level_count,
                .baseArrayLayer = base_array_layer,
                .layerCount = layer_count,
            },
    };

    VkImageView result;
    return MakeVulkanResult(vkCreateImageView(manager.device, &info,
                                              manager.palloc, &result))
        .replace_ok(ImageView{ImageViewRAII{result, manager}});
  }
};

} // namespace mjt::vk