#pragma once

#include "backend/vk/command_buffer.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/asset_store.hpp"
#include "engine/draw_image.hpp"
#include "engine/engine_core.hpp"
#include "engine/frame_data.hpp"
#include "engine/scene.hpp"

namespace mjt {

struct PassCtx {
  vk::CmdRef cmd;
  FrameData& frame;
  EngineCore& core;
  DrawImage& target;
};

struct PrepareCtx {
  FrameData& frame;
  EngineCore& core;
  DrawImage& target;
  AssetStore& assets;
};

class IPass {
public:
  virtual ~IPass() = default;

  [[nodiscard]] virtual auto required_layout() const -> vk::ImageLayout = 0;
  virtual auto prepare(PrepareCtx& ctx, const Scene& scene)
      -> vk::VulkanResult<> = 0;
  virtual auto record(PassCtx& ctx) -> void = 0;

protected:
  auto get_render_info(VkExtent2D render_extent,
                       VkRenderingAttachmentInfo& color_attachment,
                       VkRenderingAttachmentInfo& depth_attachment)
      -> VkRenderingInfo {
    return VkRenderingInfo{
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .pNext = nullptr,
        .flags = {},
        .renderArea = VkRect2D{.offset = VkOffset2D{.x = 0, .y = 0},
                               .extent = render_extent},
        .layerCount = 1,
        .viewMask = 0,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_attachment,
        .pDepthAttachment = &depth_attachment,
        .pStencilAttachment = nullptr,
    };
  }

  auto get_render_info(VkExtent2D render_extent,
                       VkRenderingAttachmentInfo& color_attachment)
      -> VkRenderingInfo {
    return VkRenderingInfo{
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .pNext = nullptr,
        .flags = {},
        .renderArea = VkRect2D{.offset = VkOffset2D{.x = 0, .y = 0},
                               .extent = render_extent},
        .layerCount = 1,
        .viewMask = 0,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_attachment,
        .pDepthAttachment = nullptr,
        .pStencilAttachment = nullptr,
    };
  }

  auto get_attachement_info(
      vk::HandleRef<VkImageView> view,
      std::optional<Vec4> clear_color = std::nullopt,
      vk::ImageLayout layout = vk::ImageLayout::ColorAttachmentOptimal)
      -> VkRenderingAttachmentInfo {

    VkClearValue clear_value = {};
    if (clear_color) {
      clear_value.color.float32[0] = clear_color->x;
      clear_value.color.float32[1] = clear_color->y;
      clear_value.color.float32[2] = clear_color->z;
      clear_value.color.float32[3] = clear_color->w;
    }

    return VkRenderingAttachmentInfo{
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .pNext = nullptr,
        .imageView = view,
        .imageLayout = static_cast<VkImageLayout>(layout),
        .resolveMode = {},
        .resolveImageView = {},
        .resolveImageLayout = {},
        .loadOp = clear_color ? VK_ATTACHMENT_LOAD_OP_CLEAR
                              : VK_ATTACHMENT_LOAD_OP_LOAD,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .clearValue = clear_value,
    };
  }

  auto get_depth_attachement_info(
      vk::HandleRef<VkImageView> view,
      vk::ImageLayout layout = vk::ImageLayout::DepthAttachmentOptimal)
      -> VkRenderingAttachmentInfo {

    return VkRenderingAttachmentInfo{
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .pNext = nullptr,
        .imageView = view,
        .imageLayout = static_cast<VkImageLayout>(layout),
        .resolveMode = {},
        .resolveImageView = {},
        .resolveImageLayout = {},
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .clearValue = {.depthStencil = {.depth = 1.f}},
    };
  }

  auto get_render_viewport(Vec2 resolution) -> VkViewport {
    return VkViewport{
        .x = 0,
        .y = 0,
        .width = resolution.x,
        .height = resolution.y,
        .minDepth = 0,
        .maxDepth = 1,
    };
  }

  auto get_render_scissor(Vec2 resolution) -> VkRect2D {
    return VkRect2D{.offset = {.x = 0, .y = 0},
                    .extent = vk::to_extent2D(resolution)};
  }
};

} // namespace mjt