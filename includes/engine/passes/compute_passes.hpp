#pragma once

#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <utility>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/descriptor_set.hpp"
#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/pipeline.hpp"
#include "backend/vk/shader.hpp"
#include "backend/vk/vk_utils.hpp"
#include "common.hpp"
#include "engine/draw_image.hpp"
#include "engine/engine_core.hpp"
#include "engine/frame_data.hpp"
#include "engine/passes/pass.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_utils/log.hpp"
#include "mjt_utils/result.hpp"

namespace mjt {

#define RET_IF_ERR(x)                                                          \
  do {                                                                         \
    if (!x)                                                                    \
      return {std::move(x.unwrap_err())};                                      \
  } while (0)

template <vk::GpuUploadable PushConstant>
  requires requires(const Scene& s) {
    { PushConstant::get_from_scene(s) } -> std::convertible_to<PushConstant>;
  }
class SimpleComputePass : public IPass {

  struct Cache {
    vk::DescriptorSetRef descr_set_ref;
  };

  //== Attributs ==//
  vk::ComputePipeline pipeline;
  vk::PipelineLayoutRAII layout;
  vk::DescriptorSetLayout descr_layout;
  U32Vec2 local_size;

  PushConstant push_cst;

  std::optional<Cache> cache = std::nullopt;

  //== Constructor ==//
public:
  NO_COPY(SimpleComputePass);
  EXPLICIT_MOVE(SimpleComputePass);
  SimpleComputePass(vk::ComputePipeline&& pipeline_,
                    vk::PipelineLayoutRAII&& layout_,
                    vk::DescriptorSetLayout&& descr_layout_,
                    U32Vec2 local_size_, PushConstant push_cst_)
      : pipeline(std::move(pipeline_)), layout(std::move(layout_)),
        descr_layout(std::move(descr_layout_)), local_size(local_size_),
        push_cst(push_cst_) {
    Logger::log_debug("SimpleComputePass instanciate at {:x}",
                      reinterpret_cast<size_t>(this));
  }

  using CreationError =
      VariantError<CouldNotOpenFile,
                   vk::MessageError<"Failed to init the graphic pipeline">>;

  static auto create(vk::DestroyerFromDevice manager,
                     vk::HandleRef<VkShaderModule> shader, U32Vec2 local_size_,
                     const char* name = "main")
      -> vk::VulkanResult<SimpleComputePass> {

    //-- Layout
    vk::PipelineLayoutDescriptor layout_descr{};
    layout_descr
        .add_push_constant_range(vk::ShaderStage::Compute, 0,
                                 sizeof(PushConstant))
        .add_set_layout()
        .add_binding(0, vk::DescriptorType::StorageImage,
                     vk::ShaderStage::Compute);

    auto layout_res = layout_descr.create(manager);
    RET_IF_ERR(layout_res);
    auto& [layout, descr_layout] = layout_res.unwrap();
    //-- Pipeline
    vk::ComputePipelineCreationParameter pipeline_params{};
    pipeline_params.add_shader_stage({}, vk::ShaderStage::Compute, shader,
                                     name);

    auto pipeline_res =
        vk::ComputePipeline::create(manager, pipeline_params, layout);
    RET_IF_ERR(pipeline_res);

    return SimpleComputePass(std::move(pipeline_res.unwrap()),
                             std::move(layout), std::move(descr_layout[0]),
                             local_size_, {});
  }

  static auto create(std::filesystem::path spv_src_path,
                     vk::DestroyerFromDevice manager, U32Vec2 local_size_,
                     const char* name = "main")
      -> Result<SimpleComputePass, CreationError> {

    //-- Opening spv file
    std::ifstream file(spv_src_path, std::ios::binary);
    if (!file.is_open()) {
      return CreationError{
          CouldNotOpenFile(std::forward<std::filesystem::path>(spv_src_path))};
    }

    file.seekg(0, std::ios::end);
    size_t byte_size = static_cast<size_t>(file.tellg());
    file.seekg(0, std::ios::beg);

    std::vector<uint32_t> spv_data(byte_size / sizeof(uint32_t));

    file.read(reinterpret_cast<char*>(spv_data.data()),
              static_cast<std::streamsize>(byte_size));
    file.close();

    //-- Loading shader module
    auto module_res = vk::ShaderModule::load_shader(manager, spv_data);
    RET_IF_ERR(module_res);
    auto module = std::move(module_res.unwrap());

    //-- Making the rest
    auto res = SimpleComputePass::create(manager, module, local_size_, name);
    RET_IF_ERR(res);
    return std::move(res.unwrap());
  }

  //== Methods ==//
public:
  auto set_push_cst(PushConstant cst) -> void { this->push_cst = cst; }

  auto prepare(PrepareCtx& ctx, const Scene& scene)
      -> vk::VulkanResult<> final {

    if (scene.selected_scene != Scene::COMPUTE_TEST_ID) {
      this->cache = std::nullopt;
      return vk::Ok{};
    }
    set_push_cst(PushConstant::get_from_scene(scene));

    auto set_res = ctx.frame.get_descriptor_allocator().allocate(descr_layout);
    RET_IF_ERR(set_res);
    vk::DescriptorSetRef set = set_res.unwrap();

    vk::DescriptorWriter w;
    w.write_image(0, ctx.target.draw_image_view, vk::ImageLayout::General,
                  vk::DescriptorType::StorageImage);
    w.update_set(ctx.core.manager.device, set);

    this->cache = Cache{set};

    return vk::Ok{};
  }

  [[nodiscard]] auto required_layout() const -> vk::ImageLayout final {
    return vk::ImageLayout::General;
  }
  auto record([[maybe_unused]] PassCtx& ctx) -> void final {

    static bool warn_draw = false;
    if (!cache.has_value()) {
      if (!warn_draw) {
        Logger::log_info(
            "Simple compute pass 0x{:x} have nothing to draw drawing.",
            reinterpret_cast<size_t>(this));
        warn_draw = true;
      }
      return;
    }
    warn_draw = false;

    pipeline.bind(ctx.cmd);
    // VkPushConstantsInfo push_infos{
    //     .sType = VK_STRUCTURE_TYPE_PUSH_CONSTANTS_INFO,
    //     .pNext = nullptr,
    //     .layout = this->layout.raw(),
    //     .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
    //     .offset = 0,
    //     .size = sizeof(PushConstant),
    //     .pValues = &this->push_cst,
    // };

    vkCmdPushConstants(ctx.cmd, layout.raw(), VK_SHADER_STAGE_COMPUTE_BIT, 0,
                       sizeof(PushConstant), &this->push_cst);

    cache->descr_set_ref.bind(ctx.cmd, vk::PipelineBindPoint::Compute, layout);

    vkCmdDispatch(ctx.cmd,
                  (ctx.target.extent.x + local_size.x - 1) / local_size.x,
                  (ctx.target.extent.y + local_size.y - 1) / local_size.y, 1);

    return;
  }
};

#undef RET_IF_ERR
} // namespace mjt
