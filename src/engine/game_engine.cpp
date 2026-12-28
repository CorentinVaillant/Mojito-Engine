
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <utility>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/command_buffer.hpp"
#include "backend/vk/descritptor_alocator.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/fence.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/image_view.hpp"
#include "backend/vk/pipeline.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/draw_image.hpp"
#include "engine/engine_core.hpp"
#include "engine/frame_data.hpp"
#include "engine/game_engine.hpp"
#include "engine/passes/compute_passes.hpp"
#include "engine/passes/graphic_pass.hpp"
#include "engine/passes/imgui_pass.hpp"
#include "image/image.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"
#include "mjt_utils/result.hpp"

#define RET_IF_ERR(x)                                                          \
  do {                                                                         \
    auto err = x;                                                              \
    if (!err)                                                                  \
      return std::move(err.unwrap_err());                                      \
  } while (0)

namespace mjt {

auto GameEngine::create(const EngineParams& params, vk::Backend& vk_backend,
                        SdlSurface& surface)
    -> Result<GameEngine, EngineCreationError> {

  auto core_ret = EngineCore::create(vk_backend, surface);
  if (!core_ret)
    return {std::move(core_ret.unwrap_err())};
  auto& core = core_ret.unwrap();
  auto cmd_flow_ret = init_cmd_flow(vk_backend);
  if (!cmd_flow_ret)
    return {std::move(cmd_flow_ret.unwrap_err())};
  auto draw_image_ret = init_draw_image(params, vk_backend, core);
  if (!draw_image_ret)
    return {std::move(draw_image_ret.unwrap_err())};
  auto passes_ret = init_passes(vk_backend, surface, core,
                                cmd_flow_ret.unwrap(), draw_image_ret.unwrap());
  if (!passes_ret)
    return {std::move(passes_ret.unwrap_err())};

  auto frames_ret = init_frame_data(params, vk_backend, cmd_flow_ret.unwrap());
  if (!frames_ret)
    return {std::move(frames_ret.unwrap_err())};
  return GameEngine{
      params,
      std::move(core),
      std::move(cmd_flow_ret.unwrap()),
      std::move(passes_ret.unwrap()),
      std::move(draw_image_ret.unwrap()),
      std::move(frames_ret.unwrap()),
  };
}

GameEngine::~GameEngine() noexcept {
  if (frames.empty())
    return;
  assert_ok(MakeVulkanResult(vkQueueWaitIdle(this->cmd_flow.queue.get())),
            "Could not wait for the queue to idle.");
  clean_imgui();
}

auto GameEngine::init_cmd_flow(vk::Backend& backend)
    -> Result<CmdFlow, CmdFlowCreateError> {

  static constexpr vk::QueueFlags REQUIRED_QUEUE_POOL_FLAGS = {
      vk::QueueFlag::Graphics, vk::QueueFlag::Transfer};
  static constexpr vk::CmdPoolCreateFlags CMD_CREATE_FLAGS = {
      vk::CmdPoolCreateFlag::ResetCommandBuffer};

  auto& queue_pool = backend.get_queue_pool();
  auto queue_handle = queue_pool.acquire(REQUIRED_QUEUE_POOL_FLAGS, true);
  mjtassert(queue_handle.has_value(),
            "I should handle this better !"); //! fixme

  auto cmd_pool =
      vk::CmdPool::create(backend.get_device_manager(), queue_handle->get(),
                          CMD_CREATE_FLAGS, queue_handle->get().family_index());
  if (!cmd_pool)
    return CmdFlowCreateError{std::move(cmd_pool.unwrap_err())};

  auto imediate = vk::ImediateCmd::create(
      {backend.get_device_manager(), cmd_pool.unwrap().ref()},
      queue_handle->get());
  if (!imediate)
    return CmdFlowCreateError{std::move(imediate.unwrap_err())};

  return CmdFlow{.queue = std::move(queue_handle.value()),
                 .cmd_pool = std::move(cmd_pool.unwrap()),
                 .im_cmd = std::move(imediate.unwrap())};
}

auto GameEngine::init_passes(vk::Backend& backend, SdlSurface& surface,
                             EngineCore& core, CmdFlow& cmd_flow,
                             DrawImage& draw_img)
    -> Result<PassesQueue, PassesInitError> {

  const auto shader_src_path = std::filesystem::path(SHADER_DIR_PATH_CSTR);

  auto background_shader_path = shader_src_path;
  background_shader_path.append(BACKGROUND_SHADER_NAME);

  auto background_res = SimpleComputePass<ComputePushCst>::create(
      background_shader_path, core.manager, {32u, 32u}, "noiseCompute");
  if (!background_res)
    return PassesInitError{std::move(background_res.unwrap_err())};

  auto graphic_shader_path = shader_src_path;
  graphic_shader_path.append(GRAPHIC_SHADER_NAME);

  auto graphic_res = SimpleGraphicPass::create(
      graphic_shader_path, "vertex_shader", graphic_shader_path,
      "fragment_shader", core.manager);
  if (!graphic_res)
    return PassesInitError{std::move(graphic_res.unwrap_err())};

  auto sprite_shader_path = shader_src_path;
  sprite_shader_path.append(SPRITE_SHADER_NAME);

  auto sprite_res =
      Simple2DSpritePass::create(core, sprite_shader_path, "vertex_shader",
                                 sprite_shader_path, "fragment_shader");
  if (!sprite_res) {
    auto& var = sprite_res.unwrap_err().get_variant();
    switch (var.index()) {
    case 0:
      return PassesInitError{std::move(std::get<0>(var))};
    case 1:
      return PassesInitError{std::move(std::get<1>(var))};
    }
  }

  auto imgui_res =
      ImGuiPass::create(backend, cmd_flow.queue.get(), surface, draw_img);
  if (!imgui_res)
    return {imgui_res.unwrap_err()};

  PassesQueue res;
  res.emplace_back(std::make_unique<SimpleComputePass<ComputePushCst>>(
      std::move(background_res.unwrap())));
  res.emplace_back(
      std::make_unique<SimpleGraphicPass>(std::move(graphic_res.unwrap())));
  res.emplace_back(
      std::make_unique<Simple2DSpritePass>(std::move(sprite_res.unwrap())));
  res.emplace_back(std::make_unique<ImGuiPass>(std::move(imgui_res.unwrap())));

  return res;
}

auto GameEngine::init_draw_image(const EngineParams& params,
                                 [[maybe_unused]] vk::Backend& backend,
                                 EngineCore& core)
    -> Result<DrawImage, DrawImageCreateError> {
  auto res = create_draw_image(core, params.init_resolution);
  if (!res)
    return {std::move(res.unwrap_err())};
  else
    return std::move(res.unwrap());
}

auto GameEngine::init_frame_data(const EngineParams& params,
                                 vk::Backend& backend, CmdFlow& cmd_flow)
    -> Result<Frames, FrameDataInitError> {

  Logger::log_debug("Making frames");

  // Creation
  std::vector<FrameData> result;
  result.reserve(params.frame_overlap);

  static constexpr std::array<vk::PoolSizeRatio, 6> ratios{{
      {.type = vk::DescriptorType::Sampler, .ratio = 2.f},
      {.type = vk::DescriptorType::StorageImage, .ratio = 3.f},
      {.type = vk::DescriptorType::StorageBuffer, .ratio = 3.f},
      {.type = vk::DescriptorType::UniformBuffer, .ratio = 3.f},
      {.type = vk::DescriptorType::CombinedImageSampler, .ratio = 4.f},
      {.type = vk::DescriptorType::SampledImage, .ratio = 4.f},
  }};

  for (size_t i = 0; i < params.frame_overlap; i++) {
    auto res =
        FrameData::create(backend.get_device_manager(), cmd_flow.queue.get(),
                          cmd_flow.queue->family_index(), 100, ratios);
    if (!res)
      return {std::move(res.unwrap_err())};
    result.emplace_back(std::move(res.unwrap()));
  }

  Logger::log_debug("Frames done");

  return result;
}

auto GameEngine::clean_imgui() -> void {
  ImGui_ImplVulkan_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();
}

//== Methods ==//
// publics:

auto GameEngine::resize_swapchain(SVec2 new_size) -> vk::VulkanResult<> {

  if (U32Vec2{new_size} == draw_image.extent)
    return vk::Ok{};

  Logger::log_debug("Resizing the swpachain and all from {} to {}",
                    draw_image.extent, new_size);

  // resize frames images
  for (auto& frame : frames) RET_IF_ERR(frame.wait_render_fence());
  RET_IF_ERR(cmd_flow.queue->wait_idle());

  RET_IF_ERR(core.resize_swapchain(new_size));

  auto new_draw_img_res = create_draw_image(core, new_size);
  if (!new_draw_img_res)
    return std::move(new_draw_img_res.unwrap_err());
  draw_image = std::move(new_draw_img_res.unwrap());

  return vk::Ok{};
}

auto GameEngine::create_gpu_image(const CPUImage& image,
                                  vk::ImageAspectFlags aspects,
                                  vk::ImageCreateFlags flags,
                                  vk::ImageUsageFlags usages)
    -> Result<vk::Image, vk::Error> {

  using Ok = vk::Image;
  using Err = vk::Error;

  std::span<const uint8_t> data = image.get_data();
  ImageFormat format = image.get_format();
  auto extent = static_cast<U32Vec3>(image.get_size());

  // Finding a proper vk format

  vk::Format gpu_format{};

  switch (format) {

  case ImageFormat::R:
    gpu_format = vk::Format::R8Unorm;
    break;
  case ImageFormat::RA:
    gpu_format = vk::Format::R8G8Unorm;
    break;
  case ImageFormat::RGB:
    gpu_format = vk::Format::R8G8B8Unorm;
    break;
  case ImageFormat::RGBA:
    gpu_format = vk::Format::R8G8B8A8Unorm;
    break;
  }

  // Allocating memory

  static constexpr vk::BufferUsageFlags BUFFER_USAGES = {
      vk::BufferUsageFlag::StorageBuffer,
      vk::BufferUsageFlag::TransferSrc,
      vk::BufferUsageFlag::TransferDst,
  };

  auto staged_buffer_res = vk::Buffer<>::create_staging(
      core.allocator, {}, {},
      static_cast<uint32_t>(extent.x * extent.y * extent.z *
                            CPUImage::img_format_size(format)),
      BUFFER_USAGES);
  if (!staged_buffer_res)
    return std::move(staged_buffer_res.unwrap_err());

  static constexpr vk::ImageUsageFlags MINIMUM_IMAGE_USAGES = {
      vk::ImageUsageFlag::TransferDst};

  vk::ImageUsageFlags image_usages = MINIMUM_IMAGE_USAGES | usages;

  auto gpu_image_res = vk::Image::create(
      core.allocator, {.img_flags = flags,
                       .type = vk::ImageType::Type2d,
                       .format = gpu_format,
                       .extent = extent,
                       .mip_level = 1,
                       .array_layers = 1,
                       .sample_count = vk::SampleCount::Count1,
                       .tilling = vk::ImageTiling::Optimal,
                       .image_usage = image_usages,
                       .init_layout = vk::ImageLayout::Undefined,
                       .allocation_flags = {}});

  if (!gpu_image_res)
    return std::move(gpu_image_res.unwrap_err());

  auto fence_res = vk::Fence::create(core.manager);
  if (!fence_res)
    return std::move(fence_res.unwrap_err());

  auto& staged_buffer = staged_buffer_res.unwrap();
  auto& gpu_image = gpu_image_res.unwrap();

  // Copy cpu data
  staged_buffer.write(data)
      .unwrap(); // The buffer is created with the propper flags

  // Register the cmd
  auto res = cmd_flow.im_cmd.submit([&](auto cmd) -> auto {
    gpu_image.cmd_copy_from_buffer(cmd, staged_buffer.ref().buffer_ref(),
                                   aspects, extent);
  });
  // Imediate put the sync

  if (!res)
    return Err(res.unwrap_err());

  return Ok{std::move(gpu_image)};
}

auto GameEngine::draw(const Scene& scene) -> vk::VulkanResult<> {

  FrameData& frame = get_curr_frame();

  RET_IF_ERR(frame.wait_render_fence());
  frame.flush_delete_queue();
  RET_IF_ERR(frame.clear_descriptor_pool());
  RET_IF_ERR(frame.reset_render_fence());

  auto swapchain_image_ret = frame.request_swapchain_image(core);
  if (!swapchain_image_ret) {
    if (swapchain_image_ret.unwrap_err().get_code() ==
        VK_ERROR_OUT_OF_DATE_KHR) {
      mjtassert(false, "Not implemented yet !");
    } else {
      return std::move(swapchain_image_ret.unwrap_err());
    }
  }
  auto& [swapchain_image, swapchain_img_idx] = swapchain_image_ret.unwrap();

  U32Vec2 extent = min(draw_image.extent, core.swapchain_infos.extent);

  // -- Passes

  // Prepares

  PrepareCtx prep_ctx{.frame = frame,
                      .core = core,
                      .target = draw_image,
                      .assets = assets_store};
  for (auto& passe : passes) RET_IF_ERR(passe->prepare(prep_ctx, scene));

  // Records
  RET_IF_ERR(frame.record_cmd([&](vk::CommandBuffer& cmd) -> void {
    // Record drawings
    draw_image.draw_image.cmd_change_layout(cmd, vk::ImageLayout::General,
                                            vk::ImageAspectFlag::Color);
    draw_image.depth_image.cmd_change_layout(
        cmd, vk::ImageLayout::DepthAttachmentOptimal,
        vk::ImageAspectFlag::Depth);

    PassCtx ctx{cmd, frame, core, draw_image};

    for (auto& pass : passes) {
      draw_image.draw_image.cmd_change_layout(cmd, pass->required_layout(),
                                              vk::ImageAspectFlag::Color);
      pass->record(ctx);
    }

    //-- Record copy
    draw_image.draw_image.cmd_change_layout(
        cmd, vk::ImageLayout::TransferSrcOptimal, vk::ImageAspectFlag::Color);
    swapchain_image.cmd_change_layout(cmd, vk::ImageLayout::TransferDstOptimal,
                                      vk::ImageAspectFlag::Color);
    draw_image.draw_image.cmd_blit_to_image(
        cmd, swapchain_image.image, vk::ImageLayout::TransferDstOptimal,
        vk::ImageAspectFlag::Color, U32Vec3{extent.x, extent.y, 1u},
        U32Vec3{core.swapchain_infos.extent.x, core.swapchain_infos.extent.y,
                1u});

    swapchain_image.cmd_change_layout(cmd, vk::ImageLayout::PresentSrcKhr,
                                      vk::ImageAspectFlag::Color);
  }));

  frame.submit_cmd(cmd_flow.queue.get(), swapchain_image.render_semaphore);

  auto present_res = present(swapchain_image, swapchain_img_idx);
  if (!present_res) {
    if (present_res.unwrap_err().get_code() == VK_ERROR_OUT_OF_DATE_KHR) {
      mjtassert(false, "Not implemented yet !");
    } else {
      return std::move(present_res.unwrap_err());
    }
  }

  conclude_frame();
  return vk::Ok{};
}

// privates:

auto GameEngine::present(vk::SwapchainImageRef swapchain_img,
                         uint32_t swapchain_img_idx) -> vk::VulkanResult<> {
  auto swapchain_raw = core.swapchain.raw();
  auto render_semaphore_raw = swapchain_img.render_semaphore.raw();
  VkPresentInfoKHR infos{
      .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
      .pNext = nullptr,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = &render_semaphore_raw,
      .swapchainCount = 1,
      .pSwapchains = &swapchain_raw,
      .pImageIndices = &swapchain_img_idx,
      .pResults = nullptr,
  };

  return MakeVulkanResult(vkQueuePresentKHR(cmd_flow.queue.get(), &infos));
}

auto GameEngine::create_draw_image(EngineCore& core, U32Vec2 resolution)
    -> vk::VulkanResult<DrawImage> {

  constexpr vk::Format DRAW_FORMAT = vk::Format::R16G16B16A16Sfloat;
  constexpr vk::ImageUsageFlags DRAW_IMAGE_USAGES = {
      vk::ImageUsageFlag::TransferSrc, vk::ImageUsageFlag::TransferDst,
      vk::ImageUsageFlag::Storage, vk::ImageUsageFlag::ColorAttachment};
  constexpr vk::Format DEPTH_FORMAT = vk::Format::D32Sfloat;

  // Draw image
  auto draw_image_ret = vk::Image::create(
      core.allocator, {.img_flags = {},
                       .type = vk::ImageType::Type2d,
                       .format = DRAW_FORMAT,
                       .extent = U32Vec3(resolution.x, resolution.y, 1u),
                       .mip_level = 1,
                       .array_layers = 1,
                       .sample_count = vk::SampleCount::Count1,
                       .tilling = vk::ImageTiling::Optimal,
                       .image_usage = DRAW_IMAGE_USAGES,
                       .init_layout = vk::ImageLayout::Undefined,
                       .allocation_flags = {},
                       .mem_usages = vk::MemoryUsage::AutoPreferDevice,
                       .required_mem_props = vk::MemoryProperty::DeviceLocal});
  if (!draw_image_ret)
    return {std::move(draw_image_ret.unwrap_err())};

  // Draw image view
  auto draw_image_view_ret = vk::ImageView::create(
      core.manager, draw_image_ret.unwrap().ref().image_ref(),
      {.view_type = vk::ImageViewType::Type2D,
       .format = DRAW_FORMAT,
       .aspects = vk::ImageAspectFlag::Color,
       .base_mip_level = 0,
       .level_count = 1});
  if (!draw_image_view_ret)
    return {std::move(draw_image_view_ret.unwrap_err())};

  // Depth image
  auto depth_image_ret = vk::Image::create(
      core.allocator,
      {.img_flags = {},
       .type = vk::ImageType::Type2d,
       .format = DEPTH_FORMAT,
       .extent = U32Vec3(resolution.x, resolution.y, 1u),
       .mip_level = 1,
       .array_layers = 1,
       .sample_count = vk::SampleCount::Count1,
       .tilling = vk::ImageTiling::Optimal,
       .image_usage = {vk::ImageUsageFlag::TransferSrc,
                       vk::ImageUsageFlag::TransferDst,
                       vk::ImageUsageFlag::Storage,
                       vk::ImageUsageFlag::DepthStencilAttachment},
       .init_layout = vk::ImageLayout::Undefined,
       .allocation_flags = {},
       .mem_usages = vk::MemoryUsage::AutoPreferDevice,
       .required_mem_props = vk::MemoryProperty::DeviceLocal});
  if (!depth_image_ret)
    return {std::move(depth_image_ret.unwrap_err())};

  // Depth image view
  auto depth_image_view_ret = vk::ImageView::create(
      core.manager, depth_image_ret.unwrap().ref().image_ref(),
      {.view_type = vk::ImageViewType::Type2D,
       .format = DEPTH_FORMAT,
       .aspects = vk::ImageAspectFlag::Depth,
       .base_mip_level = 0,
       .level_count = 1});
  if (!depth_image_view_ret)
    return {std::move(depth_image_view_ret.unwrap_err())};

  return DrawImage{
      .draw_image = std::move(draw_image_ret.unwrap()),
      .draw_image_view = std::move(draw_image_view_ret.unwrap()),
      .depth_image = std::move(depth_image_ret.unwrap()),
      .depth_image_view = std::move(depth_image_view_ret.unwrap()),
      .extent = resolution,
      .draw_format = DRAW_FORMAT,
      .depth_format = DEPTH_FORMAT,
  };
}

} // namespace mjt
