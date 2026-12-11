#pragma once

#define VK_NO_PROTOTYPES
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_vulkan.h>

#include "backend/surface.hpp"
#include "backend/vk/descriptor_pool.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/queue.hpp"
#include "backend/vk/vk_utils.hpp"
#include "backend/vulkan_backend.hpp"
#include "engine/draw_image.hpp"
#include "engine/passes/pass.hpp"
#include "mjt_utils/log.hpp"

namespace mjt {

class ImGuiPass : public IPass {
  //== Attributs ==//
private:
  vk::DescriptorPool descr_pool;

  //== Constructors ==//
private:
  ImGuiPass(vk::DescriptorPool&& rval) : descr_pool(std::move(rval)) {}

public:
  static auto create(vk::Backend& backend, vk::QueueRef queue,
                     SdlSurface& surface, DrawImage& draw_img)
      -> vk::VulkanResult<ImGuiPass> {

    static constexpr std::array<vk::PoolSizeRatio, 11> IM_GUI_POOL_SIZES{
        {{.type = vk::DescriptorType::Sampler, .ratio = 1.f},
         {.type = vk::DescriptorType::CombinedImageSampler, .ratio = 1.f},
         {.type = vk::DescriptorType::SampledImage, .ratio = 1.f},
         {.type = vk::DescriptorType::StorageImage, .ratio = 1.f},
         {.type = vk::DescriptorType::UniformTexelBuffer, .ratio = 1.f},
         {.type = vk::DescriptorType::StorageTexelBuffer, .ratio = 1.f},
         {.type = vk::DescriptorType::UniformBuffer, .ratio = 1.f},
         {.type = vk::DescriptorType::StorageBuffer, .ratio = 1.f},
         {.type = vk::DescriptorType::UniformBufferDynamic, .ratio = 1.f},
         {.type = vk::DescriptorType::StorageBufferDynamic, .ratio = 1.f},
         {.type = vk::DescriptorType::InputAttachment, .ratio = 1.f}},
    };

    auto descr_pool_res = vk::DescriptorPool::create(
        backend.get_device_manager(), 1000, IM_GUI_POOL_SIZES,
        vk::DescriptorPoolCreateFlag::FreeDescriptorSet);
    if (!descr_pool_res)
      return {std::move(descr_pool_res.unwrap_err())};
    auto descr_pool = std::move(descr_pool_res.unwrap());

    constexpr static auto imgui_check = [](VkResult result) {
      if (result == 0)
        return;
      Logger::log_error(
          "[ImGuiError] Im gui just check a vulkan error ({:x}) : {} ",
          static_cast<uint32_t>(result), string_VkResult(result));
    };

    // Inspired from
    // https://github.com/ocornut/imgui/wiki/Getting-Started#example-if-you-are-using-sdl2sdl3--vulkan
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO io = ImGui::GetIO();
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

    ImGui_ImplSDL3_InitForVulkan(surface.get_window());
    ImGui_ImplVulkan_InitInfo init_info{};
    init_info.Instance = backend.get_instant();
    init_info.PhysicalDevice = backend.get_physical_device();
    init_info.Device = backend.get_device();
    init_info.QueueFamily = queue.family_index();
    init_info.Queue = queue;
    init_info.PipelineCache = {};
    init_info.DescriptorPool = descr_pool.ref();
    init_info.MinImageCount = 2;
    init_info.ImageCount = 2;
    init_info.Allocator = backend.get_palloc();
    init_info.UseDynamicRendering = true;

    init_info.PipelineInfoMain.RenderPass = VK_NULL_HANDLE;
    init_info.PipelineInfoMain.Subpass = 0;
    init_info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;

    auto format = static_cast<VkFormat>(draw_img.draw_format);
    init_info.PipelineInfoMain.PipelineRenderingCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .pNext = nullptr,
        .viewMask = {},
        .colorAttachmentCount = 1,
        .pColorAttachmentFormats = &format,
        .depthAttachmentFormat = {},
    };

    init_info.CheckVkResultFn = imgui_check;
    ImGui_ImplVulkan_Init(&init_info);

    return {ImGuiPass{std::move(descr_pool)}};
  }

  [[nodiscard]]
  auto required_layout() const -> vk::ImageLayout final {
    return vk::ImageLayout::ColorAttachmentOptimal;
  }
  auto prepare([[maybe_unused]] PrepareCtx& ctx,
               [[maybe_unused]] const Scene& scene)
      -> vk::VulkanResult<> final {
    return vk::Ok{};
  }
  auto record(PassCtx& ctx) -> void final {
    auto color_attachemnt = get_attachement_info(ctx.target.draw_image_view);

    auto rendering_info =
        get_render_info(vk::to_extent2D(ctx.target.extent), color_attachemnt);
    vkCmdBeginRendering(ctx.cmd, &rendering_info);
    ImGui::Render();
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), ctx.cmd.raw());
    vkCmdEndRendering(ctx.cmd);
  }
};

} // namespace mjt
