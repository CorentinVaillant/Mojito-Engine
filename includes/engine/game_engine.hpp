#pragma once

#include <filesystem>
#include <memory>
#include <utility>
#include <vector>

#include "backend/surface.hpp"
#include "backend/vk/cmd_pool.hpp"
#include "backend/vk/command_buffer.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/pipeline.hpp"
#include "backend/vk/queue_pool.hpp"
#include "backend/vk/swapchain_image.hpp"
#include "backend/vk/vk_utils.hpp"
#include "backend/vulkan_backend.hpp"
#include "engine/asset_store.hpp"
#include "engine/draw_image.hpp"
#include "engine/engine_core.hpp"
#include "engine/engine_params.hpp"
#include "engine/frame_data.hpp"
#include "engine/passes/graphic_pass.hpp"
#include "engine/passes/pass.hpp"
#include "engine/scene.hpp"
#include "engine/sprite.hpp"
#include "engine/texture.hpp"
#include "image/image.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_utils/result.hpp"

namespace mjt {

struct ComputePushCst {
  float time;
  float fov;
  float pitch;
  float height;
  float scale;
  float beach_width;

  static auto get_from_scene(const Scene& scene) -> ComputePushCst {
    return ComputePushCst{
        .time = scene.time,
        .fov = scene.camera.fov,
        .pitch = scene.pitch,
        .height = scene.height,
        .scale = scene.scale,
        .beach_width = scene.beach_width,
    };
  }
};

class GameEngine {

  //== Struct def ==//
  struct CmdFlow {
    vk::QueuePool::Handle queue;
    vk::CmdPool cmd_pool;

    vk::ImediateCmd im_cmd;
  };

  using Frames = std::vector<FrameData>;
  using PassesQueue = std::vector<std::unique_ptr<IPass>>;

  //== Attributs ==//
  EngineCore core;
  CmdFlow cmd_flow;
  PassesQueue passes;
  DrawImage draw_image;
  Frames frames;

  AssetStore assets_store = {};

  size_t curr_frame = 0;

  U32Vec2 resolution;

public:
#ifndef SHADER_DIR
#pragma message "No SHADER_DIR define found, defaulted to \"./shaders\""
#define SHADER_DIR "./shaders"
#endif
  static constexpr const char* SHADER_DIR_PATH_CSTR = SHADER_DIR;

  static constexpr const char* BACKGROUND_SHADER_NAME = "test_compute.spv";
  static constexpr const char* GRAPHIC_SHADER_NAME = "mesh.spv";
  static constexpr const char* SPRITE_SHADER_NAME = "2d_pipeline.spv";

  //== Constructors ==//
private:
  GameEngine(const EngineParams& params, EngineCore&& core_, CmdFlow&& flow_,
             std::vector<std::unique_ptr<IPass>>&& passes_,
             DrawImage&& draw_image_, Frames&& frames_)
      : core(std::move(core_)), cmd_flow(std::move(flow_)),
        passes(std::move(passes_)), draw_image(std::move(draw_image_)),
        frames(std::move(frames_)), resolution(params.init_resolution) {}

public:
  GameEngine(const GameEngine&) = delete;
  auto operator=(const GameEngine&) -> GameEngine& = delete;

  GameEngine(GameEngine&&) = default;
  auto operator=(GameEngine&&) -> GameEngine& = default;

  using CmdFlowCreateError =
      vk::MessageError<"Could not init the command flow">;
  using ImguiInitError = vk::MessageError<"Could not init im gui">;
  using DrawImageCreateError = vk::MessageError<"Could not init draw images">;
  using FrameDataInitError = vk::MessageError<"Could not init the frame data">;
  using PassesInitError = SimpleGraphicPass::CreationError;

  using EngineCreationError =
      VariantError<EngineCore::CreationError, CmdFlowCreateError,
                   PassesInitError, DrawImageCreateError, ImguiInitError,
                   FrameDataInitError>;

  static auto create(const EngineParams& params, vk::Backend& backend,
                     SdlSurface& surface)
      -> Result<GameEngine, EngineCreationError>;

  ~GameEngine() noexcept;

private:
  static auto init_cmd_flow(vk::Backend& backend)
      -> Result<CmdFlow, CmdFlowCreateError>;

  static auto init_passes(vk::Backend& backend, SdlSurface& surface,
                          EngineCore& core, CmdFlow& cmd_flow,
                          DrawImage& draw_img)
      -> Result<PassesQueue, PassesInitError>;

  static auto init_draw_image(const EngineParams& params, vk::Backend& backend,
                              EngineCore& core)
      -> Result<DrawImage, DrawImageCreateError>;

  static auto init_frame_data(const EngineParams& params, vk::Backend& backend,
                              CmdFlow& cmd_flow)
      -> Result<Frames, FrameDataInitError>;

  auto clean_imgui() -> void;

  //== Methods ==//

public:
  auto wait_idle() -> vk::VulkanResult<> {
    return cmd_flow.queue.get().wait_idle();
  }

  auto create_gpu_image(const CPUImage& image, vk::ImageAspectFlags aspects,
                        vk::ImageCreateFlags flags = {},
                        vk::ImageUsageFlags usages = {})
      -> Result<vk::Image, vk::Error>;

  auto load_image(vk::Image&& image) -> std::shared_ptr<vk::Image> {
    return assets_store.add_image(std::move(image));
  }

  auto load_texture(vk::Image&& image, vk::Format format) -> Texture {
    auto shared_ptr = assets_store.add_image(std::move(image));

    auto extent = (shared_ptr->get_extent());

    return Texture{
        .image = shared_ptr,
        .extent = {extent.x, extent.y},
        .format = format,
    };
  }

  auto load_texture_from_disk(std::filesystem::path path,
                              ImageAspectFlags aspects = ImageAspectFlag::Color)
      -> Result<
          Texture,
          VariantError<VariantError<CPUImage::CreationError, CouldNotOpenFile>,
                       vk::Error>> {

    auto img_res = CPUImage::create(path);
    if (!img_res)
      return {std::move(img_res.unwrap_err())};

    auto gpu_img_res = create_gpu_image(img_res.unwrap(), aspects, {},
                                        vk::ImageUsageFlag::Sampled);
    if (!gpu_img_res)
      return {std::move(gpu_img_res.unwrap_err())};

    auto format = img_res.unwrap().get_format();
    vk::Format vk_format{};
    switch (format) {

    case ImageFormat::R:
      vk_format = vk::Format::R8Unorm;
      break;
    case ImageFormat::RA:
      vk_format = vk::Format::R8G8Unorm;
      break;
    case ImageFormat::RGB:
      vk_format = vk::Format::R8G8B8Unorm;
      break;
    case ImageFormat::RGBA:
      vk_format = vk::Format::R8G8B8A8Unorm;
      break;
    }

    return load_texture(std::move(gpu_img_res.unwrap()), vk_format);
  }

  auto create_sprite(const SpriteCreateInfo& infos, Texture texture) -> auto {
    return Sprite::create(core.manager, texture, infos, infos.sprite_name);
  }

  auto resize_swapchain(SVec2 new_size) -> vk::VulkanResult<>;

  auto draw(const Scene& scene) -> vk::VulkanResult<>;

  [[nodiscard]] auto get_window_res() const -> U32Vec2 {
    return core.swapchain_infos.extent;
  }

private:
  static auto create_draw_image(EngineCore& core, U32Vec2 resolution)
      -> vk::VulkanResult<DrawImage>;

  auto present(vk::SwapchainImageRef swapchain_img, uint32_t swapchain_img_idx)
      -> vk::VulkanResult<>;

  auto get_curr_frame() -> FrameData& { return this->frames[curr_frame]; }
  auto conclude_frame() -> void {

    //...
    curr_frame++;
    curr_frame %= frames.size();

    return;
  }
};

} // namespace mjt