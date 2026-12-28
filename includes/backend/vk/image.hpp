#pragma once

#include <cstdint>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include <vma/vk_mem_alloc.h>

#include "backend/surface.hpp"
#include "backend/vk/allocation.hpp"
#include "backend/vk/allocation_creation_additionals.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_math/vec3.hpp"

namespace mjt::vk {

class ImageAllocationRef : public HandleRef<ImageAllocationHandles> {
public:
  // Only work if created with VK_IMAGE_USAGE_HOST_TRANSFER_BIT
  auto host_transition_layout(HandleRef<VkDevice> device,
                              ImageLayout old_layout, ImageLayout new_layout,
                              ImageAspectFlags aspects, uint32_t base_mip_level,
                              uint32_t level_count, uint32_t base_array_layer,
                              uint32_t layer_count) -> VulkanResult<> {
    VkHostImageLayoutTransitionInfo info{
        .sType = VK_STRUCTURE_TYPE_HOST_IMAGE_LAYOUT_TRANSITION_INFO,
        .pNext = nullptr,
        .image = _val.image,
        .oldLayout = static_cast<VkImageLayout>(old_layout),
        .newLayout = static_cast<VkImageLayout>(new_layout),
        .subresourceRange =
            {
                .aspectMask = aspects,
                .baseMipLevel = base_mip_level,
                .levelCount = level_count,
                .baseArrayLayer = base_array_layer,
                .layerCount = layer_count,
            },
    };

    return MakeVulkanResult(vkTransitionImageLayoutEXT(device, 1, &info));
  }

  auto image_ref() -> HandleRef<VkImage> {
    return HandleRef<VkImage>::try_from(_val.image).value();
  }
  auto alloc_ref() -> HandleRef<VmaAllocation> {
    return HandleRef<VmaAllocation>::try_from(_val.alloc).value();
  }
};

using ImageRAII = HandlerLock<ImageAllocationHandles, AllocationDestroyer>;

class Image : public ImageRAII, public IAllocation<> {

  //== Attributs ==//
  VmaAllocationInfo alloc_infos;

  ImageLayout curr_layout;
  U32Vec3 extent;
  uint32_t mip_level_count, array_layer_count;

  //== Constructors ==//
public:
  Image(ImageRAII&& image, VmaAllocationInfo alloc_infos_, ImageLayout layout_,
        U32Vec3 extent_, uint32_t mip_level_count_, uint32_t array_layer_count_)
      : ImageRAII(std::move(image)), alloc_infos(alloc_infos_),
        curr_layout(layout_), extent(extent_),
        mip_level_count(mip_level_count_),
        array_layer_count(array_layer_count_) {}

  Image(Image&& rval) = default;
  auto operator=(Image&& rval) -> Image& = default;

  struct CreateInfos {
    ImageCreateFlags img_flags;
    ImageType type;
    Format format;
    U32Vec3 extent;
    uint32_t mip_level;
    uint32_t array_layers;
    SampleCount sample_count;
    ImageTiling tilling;
    ImageUsageFlags image_usage;
    ImageLayout init_layout;
    AllocationCreateFlags allocation_flags;
    MemoryUsage mem_usages = MemoryUsage::Auto;
    MemoryProperties required_mem_props = {};
    MemoryProperties prefered_mem_props = {};
    std::span<const uint32_t> concurent_queue_indices = {};
    AllocationCreationAdditionals additionals = {};
  };

  static auto create(HandleRef<VmaAllocator> allocator, CreateInfos infos)
      -> VulkanResult<Image> {

    VkImageCreateInfo image_info{
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .pNext = nullptr,
        .flags = infos.img_flags,
        .imageType = static_cast<VkImageType>(
            infos.type), // TODO > Gess type from extent overload
        .format = static_cast<VkFormat>(infos.format),
        .extent = to_extent3D(infos.extent),
        .mipLevels = infos.mip_level,
        .arrayLayers = infos.array_layers,
        .samples = static_cast<VkSampleCountFlagBits>(infos.sample_count),
        .tiling = static_cast<VkImageTiling>(infos.tilling),
        .usage = infos.image_usage,
        .sharingMode = infos.concurent_queue_indices.empty()
                           ? VK_SHARING_MODE_EXCLUSIVE
                           : VK_SHARING_MODE_CONCURRENT,
        .queueFamilyIndexCount =
            static_cast<uint32_t>(infos.concurent_queue_indices.size()),
        .pQueueFamilyIndices = infos.concurent_queue_indices.data(),
        .initialLayout = static_cast<VkImageLayout>(infos.init_layout),
    };
    VmaAllocationCreateInfo alloc_info{

        .flags = infos.allocation_flags,
        .usage = static_cast<VmaMemoryUsage>(infos.mem_usages),
        .requiredFlags = infos.required_mem_props,

        .preferredFlags = infos.prefered_mem_props,
        .memoryTypeBits = infos.additionals.memory_type_bits,
        .pool = infos.additionals.pool.has_value()
                    ? infos.additionals.pool->raw()
                    : VK_NULL_HANDLE,
        .pUserData = infos.additionals.p_user_data,
        .priority = infos.additionals.priority,
        .minAlignment = infos.additionals.min_alignment,

    };

    VkImage result;
    VmaAllocation allocation;
    VmaAllocationInfo res_info;

    return MakeVulkanResult(vmaCreateImage(allocator, &image_info, &alloc_info,
                                           &result, &allocation, &res_info))
        .replace_ok(Image{{{.image = result, .alloc = allocation}, {allocator}},
                          res_info,
                          infos.init_layout,
                          infos.extent,
                          infos.mip_level,
                          infos.array_layers});
  }

  //== Getters ==//
  [[nodiscard]] auto get_current_layout() const -> ImageLayout {
    return curr_layout;
  }

  [[nodiscard]] auto get_extent() const -> U32Vec3 { return extent; }
  [[nodiscard]] auto get_mip_level_count() const -> uint32_t {
    return mip_level_count;
  }
  [[nodiscard]] auto get_array_layer_count() const -> uint32_t {
    return array_layer_count;
  }

  //== Methods ==//

  auto inline ref() -> ImageAllocationRef {
    return ImageAllocationRef(ImageRAII::ref());
  }
  inline operator ImageAllocationRef() {
    return ImageAllocationRef(this->ref());
  }

  [[nodiscard]] auto inline get_alloc_infos() const
      -> VmaAllocationInfo override {
    return alloc_infos;
  }
  [[nodiscard]] auto inline get_allocation() const -> VmaAllocation override {
    return handle.alloc;
  }
  [[nodiscard]] auto inline get_allocator() const
      -> HandleRef<VmaAllocator> override {
    return destroyer.allocator;
  }

  auto host_transition_layout(HandleRef<VkDevice> device,
                              ImageLayout new_layout, ImageAspectFlags aspects)
      -> auto {
    auto res = ImageAllocationRef(ref()).host_transition_layout(
        device, this->curr_layout, new_layout, aspects, 0, mip_level_count, 0,
        array_layer_count);

    if (res)
      this->curr_layout = new_layout;
    return res;
  }

  ///@brief copy the data from src to the image
  ///@note requires the `VK_EXT_host_image_copy` and
  ///`vkTransitionImageLayoutEXT`
  auto write(HandleRef<VkDevice> device, const std::span<const uint8_t> src,
             VkImageSubresourceLayers subresource_layers =
                 {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                  .mipLevel = 0,
                  .baseArrayLayer = 0,
                  .layerCount = 1},
             I32Vec3 image_offset = U32Vec3{0u}, uint32_t memory_row_length = 0,
             uint32_t memory_image_height = 0, bool only_memcpy = false)
      -> VulkanResult<> {

    // Change layout
    auto layout_res = host_transition_layout(
        device, ImageLayout::TransferDstOptimal, subresource_layers.aspectMask);
    if (layout_res)
      return layout_res;

    // Copy

    VkMemoryToImageCopyEXT memory_to_image_copy{
        .sType = VK_STRUCTURE_TYPE_MEMORY_TO_IMAGE_COPY_EXT,
        .pNext = nullptr,
        .pHostPointer = src.data(),
        .memoryRowLength = memory_row_length,
        .memoryImageHeight = memory_image_height,
        .imageSubresource = subresource_layers,
        .imageOffset = {.x = image_offset.x,
                        .y = image_offset.y,
                        .z = image_offset.z},
        .imageExtent = {.width = extent.x,
                        .height = extent.y,
                        .depth = extent.z},
    };

    // Issue the copy
    VkCopyMemoryToImageInfoEXT copy_memory_info{
        .sType = VK_STRUCTURE_TYPE_COPY_MEMORY_TO_IMAGE_INFO_EXT,
        .pNext = nullptr,
        .flags = only_memcpy ? VK_HOST_IMAGE_COPY_MEMCPY_BIT_EXT
                             : static_cast<VkHostImageCopyFlagBits>(0x0),
        .dstImage = ref().image_ref(),
        .dstImageLayout = static_cast<VkImageLayout>(curr_layout),
        .regionCount = 1,
        .pRegions = &memory_to_image_copy,
    };
    return MakeVulkanResult(vkCopyMemoryToImageEXT(device, &copy_memory_info));
  }

  auto
  cmd_change_layout(HandleRef<VkCommandBuffer> cmd, ImageLayout new_layout,
                    ImageAspectFlags aspects,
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
        .image = handle.image,

        .subresourceRange = image_subresource_range(aspects)};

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

  auto cmd_copy_from_buffer(
      HandleRef<VkCommandBuffer> cmd, HandleRef<VkBuffer> src_buffer,
      ImageAspectFlags aspects, U32Vec3 extent, I32Vec3 offsets = I32Vec3(0),
      uint32_t mip_level = 0, uint32_t base_array_layer = 0,
      uint32_t layer_count = VK_REMAINING_ARRAY_LAYERS,
      uint32_t buffer_offset = 0, uint32_t buffer_row_length = 0,
      uint32_t buffer_image_height = 0) -> void {

    VkBufferImageCopy2 copy_region{
        .sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
        .pNext = nullptr,
        .bufferOffset = buffer_offset,
        .bufferRowLength = buffer_row_length,
        .bufferImageHeight = buffer_image_height,
        .imageSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = mip_level,
                .baseArrayLayer = base_array_layer,
                .layerCount = layer_count,
            },
        .imageOffset = {.x = offsets.x, .y = offsets.y, .z = offsets.z},
        .imageExtent = to_extent3D(extent),
    };

    cmd_change_layout(cmd, ImageLayout::TransferDstOptimal, aspects);

    VkCopyBufferToImageInfo2 infos{
        .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2,
        .pNext = nullptr,
        .srcBuffer = src_buffer,
        .dstImage = handle.image,
        .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .regionCount = 1,
        .pRegions = &copy_region,
    };

    vkCmdCopyBufferToImage2(cmd, &infos);
  }

  auto cmd_copy_from_image(HandleRef<VkCommandBuffer> cmd,
                           HandleRef<VkImage> src, ImageLayout src_layout,
                           ImageAspectFlags aspects, U32Vec3 extent,
                           I32Vec3 dst_offsets = I32Vec3(0),
                           uint32_t dst_mip_level = 0,
                           uint32_t dst_base_array_layer = 0,
                           uint32_t dst_layer_count = VK_REMAINING_ARRAY_LAYERS,
                           I32Vec3 src_offsets = I32Vec3(0),
                           uint32_t src_mip_level = 0,
                           uint32_t src_base_array_layer = 0,
                           uint32_t src_layer_count = VK_REMAINING_ARRAY_LAYERS

                           ) -> void {

    VkImageCopy region{
        .srcSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = src_mip_level,
                .baseArrayLayer = src_base_array_layer,
                .layerCount = src_layer_count,
            },
        .srcOffset = {.x = src_offsets.x,
                      .y = src_offsets.y,
                      .z = src_offsets.z},
        .dstSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = dst_mip_level,
                .baseArrayLayer = dst_base_array_layer,
                .layerCount = dst_layer_count,
            },
        .dstOffset = {.x = dst_offsets.x,
                      .y = dst_offsets.y,
                      .z = dst_offsets.z},
        .extent = to_extent3D(extent),
    };

    vkCmdCopyImage(cmd, src, static_cast<VkImageLayout>(src_layout),
                   raw().image, static_cast<VkImageLayout>(curr_layout), 1,
                   &region);
  }

  auto cmd_copy_to_image(HandleRef<VkCommandBuffer> cmd, HandleRef<VkImage> dst,
                         ImageLayout dst_layout, ImageAspectFlags aspects,
                         U32Vec3 extent, I32Vec3 dst_offsets = I32Vec3(0),
                         uint32_t dst_mip_level = 0,
                         uint32_t dst_base_array_layer = 0,
                         uint32_t dst_layer_count = VK_REMAINING_ARRAY_LAYERS,
                         I32Vec3 src_offsets = I32Vec3(0),
                         uint32_t src_mip_level = 0,
                         uint32_t src_base_array_layer = 0,
                         uint32_t src_layer_count = VK_REMAINING_ARRAY_LAYERS

                         ) -> void {

    VkImageCopy region{
        .srcSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = src_mip_level,
                .baseArrayLayer = src_base_array_layer,
                .layerCount = src_layer_count,
            },
        .srcOffset = {.x = src_offsets.x,
                      .y = src_offsets.y,
                      .z = src_offsets.z},
        .dstSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = dst_mip_level,
                .baseArrayLayer = dst_base_array_layer,
                .layerCount = dst_layer_count,
            },
        .dstOffset = {.x = dst_offsets.x,
                      .y = dst_offsets.y,
                      .z = dst_offsets.z},
        .extent = to_extent3D(extent),
    };

    vkCmdCopyImage(cmd, ref().image_ref(),
                   static_cast<VkImageLayout>(curr_layout), dst,
                   static_cast<VkImageLayout>(dst_layout), 1, &region);
  }

  auto cmd_blit_to_image(
      HandleRef<VkCommandBuffer> cmd, HandleRef<VkImage> dst,
      ImageLayout dst_layout, ImageAspectFlags aspects, U32Vec3 src_extent,
      U32Vec3 dst_extent, Filter filter = Filter::Linear,
      I32Vec3 src_offsets = I32Vec3(0), uint32_t src_mip_level = 0,
      uint32_t src_base_array_layer = 0, I32Vec3 dst_offsets = I32Vec3(0),
      uint32_t dst_mip_level = 0, uint32_t dst_base_array_layer = 0,
      uint32_t layer_count = 1) -> void {

#define END(off, ext)                                                          \
  VkOffset3D{.x = off.x + static_cast<int32_t>(ext.x),                         \
             .y = off.y + static_cast<int32_t>(ext.y),                         \
             .z = off.z + static_cast<int32_t>(ext.z)}

    VkImageBlit2 region{
        .sType = VK_STRUCTURE_TYPE_IMAGE_BLIT_2,
        .pNext = nullptr,
        .srcSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = src_mip_level,
                .baseArrayLayer = src_base_array_layer,
                .layerCount = layer_count,
            },
        .srcOffsets = {{.x = src_offsets.x,
                        .y = src_offsets.y,
                        .z = src_offsets.z},
                       END(src_offsets, src_extent)},
        .dstSubresource =
            VkImageSubresourceLayers{
                .aspectMask = aspects,
                .mipLevel = dst_mip_level,
                .baseArrayLayer = dst_base_array_layer,
                .layerCount = layer_count,
            },
        .dstOffsets = {{.x = dst_offsets.x,
                        .y = dst_offsets.y,
                        .z = dst_offsets.z},
                       END(dst_offsets, dst_extent)},
    };
#undef END
    VkBlitImageInfo2 info{
        .sType = VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2,
        .pNext = nullptr,
        .srcImage = ref().image_ref(),
        .srcImageLayout = static_cast<VkImageLayout>(curr_layout),
        .dstImage = dst,
        .dstImageLayout = static_cast<VkImageLayout>(dst_layout),
        .regionCount = 1,
        .pRegions = &region,
        .filter = static_cast<VkFilter>(filter),
    };

    vkCmdBlitImage2(cmd, &info);
  }

private:
  static inline auto image_subresource_range(VkImageAspectFlags aspect_mask)
      -> VkImageSubresourceRange {

    return VkImageSubresourceRange{
        .aspectMask = aspect_mask,
        .baseMipLevel = 0,
        .levelCount = VK_REMAINING_MIP_LEVELS,
        .baseArrayLayer = 0,
        .layerCount = VK_REMAINING_ARRAY_LAYERS,
    };
  }
};

} // namespace mjt::vk