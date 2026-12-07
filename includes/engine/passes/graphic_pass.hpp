#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <utility>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/buffer.hpp"
#include "backend/vk/descriptor_set.hpp"
#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/pipeline.hpp"
#include "backend/vk/sampler.hpp"
#include "backend/vk/shader.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/asset_store.hpp"
#include "engine/engine_core.hpp"
#include "engine/passes/pass.hpp"
#include "engine/vertex.hpp"
#include "mjt_math/matrix.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/result.hpp"

namespace mjt {

#define RET_IF_ERR(x)                                                          \
  do {                                                                         \
    if (!x)                                                                    \
      return {std::move(x.unwrap_err())};                                      \
  } while (0)

class IGraphicPass : public IPass {
protected:
  struct Base {
    vk::GraphicPipeline pipeline;
    vk::PipelineLayoutRAII layout;
    vk::DescriptorSetLayout descr_layout;
  };

  struct ShaderModuleFileInfos {
    std::filesystem::path src_path;
  };

  struct Modules {
    vk::ShaderModule vtx_shader_module;
    vk::HandleRef<VkShaderModule> frag_mod_ref;

    std::optional<vk::ShaderModule> opt_frag_module;
  };

  struct DrawCmdInfos {
    uint32_t index_count, instance_count, first_index;
    int32_t vertex_offset;
    uint32_t first_instance;
  };

  //== Constructors helpers ==//

  static auto load_shader_modules(vk::DestroyerFromDevice manager,
                                  ShaderModuleFileInfos vtx_shader,
                                  ShaderModuleFileInfos frag_shader)
      -> Result<Modules, VariantError<CouldNotOpenFile, vk::Error>> {

    using Err = VariantError<CouldNotOpenFile, vk::Error>;

    //-- Opening spv files
    // Vertex
    std::ifstream file(vtx_shader.src_path, std::ios::binary);
    if (!file.is_open()) {
      return Err{CouldNotOpenFile(
          std::forward<std::filesystem::path>(vtx_shader.src_path))};
    }

    file.seekg(0, std::ios::end);
    size_t byte_size = static_cast<size_t>(file.tellg());
    file.seekg(0, std::ios::beg);

    std::vector<uint32_t> vtx_data(byte_size / sizeof(uint32_t));

    file.read(reinterpret_cast<char*>(vtx_data.data()),
              static_cast<std::streamsize>(byte_size));
    file.close();

    // Fragment
    std::vector<uint32_t> frag_data;
    // Only load the file once
    bool same_file = vtx_shader.src_path == frag_shader.src_path;
    if (!same_file) {

      file.open(frag_shader.src_path, std::ios::binary);

      if (!file.is_open()) {
        return Err{CouldNotOpenFile(
            std::forward<std::filesystem::path>(frag_shader.src_path))};
      }

      file.seekg(0, std::ios::end);
      byte_size = static_cast<size_t>(file.tellg());
      file.seekg(0, std::ios::beg);

      frag_data.resize(byte_size / sizeof(uint32_t));

      file.read(reinterpret_cast<char*>(frag_data.data()),
                static_cast<std::streamsize>(byte_size));
      file.close();
    }

    //-- Loading shader module
    auto vtx_module_res = vk::ShaderModule::load_shader(manager, vtx_data);
    RET_IF_ERR(vtx_module_res);
    auto vtx_module = std::move(vtx_module_res.unwrap());

    vk::ShaderModuleRef frag_module_ref = vtx_module.ref();
    std::optional<vk::ShaderModule> frag_mod_opt = std::nullopt;

    if (!same_file) {
      auto frag_module_res = vk::ShaderModule::load_shader(manager, frag_data);
      RET_IF_ERR(frag_module_res);
      frag_mod_opt = std::move(vtx_module_res.unwrap());
      frag_module_ref = frag_mod_opt->ref();
    }

    return Modules{
        .vtx_shader_module{std::move(vtx_module)},
        .frag_mod_ref{frag_module_ref},
        .opt_frag_module{std::move(frag_mod_opt)},
    };
  }

  static auto create_pipeline_base(
      vk::DestroyerFromDevice manager,
      const vk::PipelineLayoutDescriptor& descriptor,
      const vk::GraphicPipelineCreationParameters& pipeline_params)
      -> vk::VulkanResult<Base> {

    auto layout_res = descriptor.create(manager);
    RET_IF_ERR(layout_res);
    auto& [layout, descr_layout] = layout_res.unwrap();

    auto pipeline_res =
        vk::GraphicPipeline::create(manager, pipeline_params, layout);
    RET_IF_ERR(pipeline_res);

    return Base{
        .pipeline = std::move(pipeline_res.unwrap()),
        .layout = std::move(layout),
        .descr_layout = std::move(descr_layout[0]),
    };
  }

  //== To impl methods ==//
protected:
  virtual auto get_pipeline() -> vk::GraphicPipeline& = 0;
  virtual auto get_descr_set() -> vk::DescriptorSetRef = 0;
  virtual auto get_pipeline_layout() -> vk::PipelineLayoutRAII& = 0;

  virtual auto record_cmd_before_begin_rendering(PassCtx&)
      -> void { /*Do nothing by default*/ };
  virtual auto bind_push_cst(PassCtx&) -> void = 0;
  virtual auto additional_before_draw_cmd(PassCtx&)
      -> void { /*Do nothing by default*/ };

  virtual auto is_record_necessary() -> bool { return true; }
  virtual auto record_draw(PassCtx& ctx) -> void = 0;

  //== IPass impl ==//
public:
  [[nodiscard]] auto required_layout() const -> vk::ImageLayout override {
    return vk::ImageLayout::ColorAttachmentOptimal;
  };

  auto record(PassCtx& ctx) -> void override {
    if (!is_record_necessary()) {
      return;
    }

    record_cmd_before_begin_rendering(ctx);

    static constexpr Vec4 CLEAR_COLOR{0.f, 0.f, 0.f, 1.f};
    auto color_attachemnt =
        get_attachement_info(ctx.target.draw_image_view, CLEAR_COLOR);
    auto depth_attachemnt =
        get_depth_attachement_info(ctx.target.depth_image_view);
    auto rendering_info = get_render_info(vk::to_extent2D(ctx.target.extent),
                                          color_attachemnt, depth_attachemnt);
    vkCmdBeginRendering(ctx.cmd, &rendering_info);

    //-- Bind pipeline
    get_pipeline().bind(ctx.cmd);

    //-- Set views
    auto viewport = get_render_viewport(ctx.target.extent);
    // vkCmdSetViewport(ctx.cmd, 0, 1, &viewport);
    vkCmdSetViewportWithCount(ctx.cmd, 1, &viewport);
    auto scissor = get_render_scissor(ctx.target.extent);
    // vkCmdSetScissor(ctx.cmd, 0, 1, &scissor);
    vkCmdSetScissorWithCount(ctx.cmd, 1, &scissor);

    //-- bind descr set

    get_descr_set().bind(ctx.cmd, vk::PipelineBindPoint::Graphics,
                         get_pipeline_layout());

    // -- Push cst

    bind_push_cst(ctx);

    //-- Additionals
    additional_before_draw_cmd(ctx);

    // -- Drawing

    record_draw(ctx);

    // -- Ending
    vkCmdEndRendering(ctx.cmd);
  }
};

struct SimpleGraphicPushCst {
  Mat4 transform;
};

class SimpleGraphicPass : public IGraphicPass {

  struct Instance {
    Mat4 tranforms;
  };

  struct Cache {
    Mat4 transforms;
    vk::HandleRef<VkBuffer> idx_buff;
    vk::HandleRef<VkBuffer> indirect_buff;
    uint32_t draw_count;
    vk::DescriptorSetRef descr_set;
  };

  //== Attributs ==//
  vk::GraphicPipeline pipeline;
  vk::PipelineLayoutRAII layout;
  vk::DescriptorSetLayout descr_layout;

  std::optional<Cache> cache = std::nullopt;

  //== Constructors ==//
public:
  SimpleGraphicPass(vk::GraphicPipeline&& pipeline_,
                    vk::PipelineLayoutRAII&& layout_,
                    vk::DescriptorSetLayout&& descr_layout_)
      : pipeline(std::move(pipeline_)), layout(std::move(layout_)),
        descr_layout(std::move(descr_layout_)) {
    Logger::log_debug("SimpleGraphicPass instanciate at {:x}",
                      reinterpret_cast<size_t>(this));
  }

  using FailedPipelineError =
      vk::MessageError<"Failed to init the graphic pipeline">;
  using CreationError = VariantError<CouldNotOpenFile, FailedPipelineError>;

  static auto create(vk::DestroyerFromDevice manager,
                     vk::HandleRef<VkShaderModule> vtx_shader,
                     const char* vtx_shader_name,
                     vk::HandleRef<VkShaderModule> frag_shader,
                     const char* frag_shader_name)
      -> Result<SimpleGraphicPass, CreationError> {
    //-- Layout
    vk::PipelineLayoutDescriptor layout_descr{};
    layout_descr //|
        .add_set_layout()
        .add_binding(0, vk::DescriptorType::StorageBuffer,
                     vk::ShaderStage::Vertex)
        .add_binding(1, vk::DescriptorType::StorageBuffer,
                     vk::ShaderStage::AllGraphics)
        .add_push_constant_range(vk::ShaderStage::AllGraphics, 0,
                                 sizeof(SimpleGraphicPushCst));
    //-- Pipeline
    vk::GraphicPipelineCreationParameters params{};
    params //|
        .add_vtx_input_binding_desc(0, sizeof(Vec4))
        .add_vtx_input_binding_desc(1, sizeof(Vec3))
        // .add_dynamic_state(vk::DynamicState::Viewport)
        .add_dynamic_state(vk::DynamicState::ViewportWithCount)
        // .add_dynamic_state(vk::DynamicState::Scissor)
        .add_dynamic_state(vk::DynamicState::ScissorWithCount)
        .add_color_attachment_format(vk::Format::R16G16B16A16Sfloat)
        .set_depth_attachment_format(vk::Format::D32Sfloat)
        .set_depth_test_enable(true)
        .set_depth_compare_op(VK_COMPARE_OP_LESS_OR_EQUAL)
        .set_cullmode(vk::CullMode::Front)
        .set_front_face(true)
        .add_default_color_blend_attachment()
        .add_shader_stage({}, vk::ShaderStage::Vertex, vtx_shader,
                          vtx_shader_name)
        .add_shader_stage({}, vk::ShaderStage::Fragment, frag_shader,
                          frag_shader_name);

    auto base_res =
        IGraphicPass::create_pipeline_base(manager, layout_descr, params);
    RET_IF_ERR(base_res);
    auto& base = base_res.unwrap();

    return SimpleGraphicPass(std::move(base.pipeline), std::move(base.layout),
                             std::move(base.descr_layout));
  }

  static auto create(std::filesystem::path spv_vertex_src_path,
                     const char* vertex_main_name,
                     std::filesystem::path spv_fragment_src_path,
                     const char* fragment_main_name,
                     vk::DestroyerFromDevice manager)
      -> Result<SimpleGraphicPass, CreationError> {

    auto modules_res = IGraphicPass::load_shader_modules(
        manager, {spv_vertex_src_path}, {spv_fragment_src_path});
    if (!modules_res) {
      auto var = modules_res.unwrap_err().get_variant();
      switch (var.index()) {
      case 0:
        return {std::move(std::get<0>(var))};
      case 1:
        return {std::move(std::get<1>(var))};
      }
    }
    auto& modules = modules_res.unwrap();

    return create(manager, modules.vtx_shader_module, vertex_main_name,
                  modules.frag_mod_ref, fragment_main_name);
  }

  //== IGraphicPass impl ==//
  auto is_record_necessary() -> bool override {
    return this->cache.has_value();
  }

  auto get_pipeline() -> vk::GraphicPipeline& override {
    return this->pipeline;
  }
  auto get_descr_set() -> vk::DescriptorSetRef override {
    return this->cache->descr_set;
  }
  auto get_pipeline_layout() -> vk::PipelineLayoutRAII& override {
    return this->layout;
  }

  auto record_draw(PassCtx& ctx) -> void override {
    vkCmdDrawIndexedIndirect(ctx.cmd, cache->indirect_buff, 0,
                             cache->draw_count,
                             sizeof(VkDrawIndexedIndirectCommand));
  }

  auto record_cmd_before_begin_rendering(PassCtx&) -> void override {
    mjtassert(
        cache.has_value(),
        "The prepare function should have been called before the record one !");
  }
  auto bind_push_cst(PassCtx& ctx) -> void override {
    SimpleGraphicPushCst push_cst{cache->transforms};

    vkCmdPushConstants(ctx.cmd, layout.ref(),
                       vk::ShaderStages{vk::ShaderStage::AllGraphics}, 0,
                       sizeof(SimpleGraphicPushCst), &push_cst);
  }
  auto additional_before_draw_cmd(PassCtx& ctx) -> void override {
    vkCmdBindIndexBuffer(ctx.cmd, this->cache->idx_buff, 0,
                         VK_INDEX_TYPE_UINT32);
  }

  //== Methods ==//
  auto prepare(PrepareCtx& ctx, const Scene& scene)
      -> vk::VulkanResult<> final {

    if (scene.meshes.empty() ||
        scene.selected_scene != Scene::GRAPHIC_TEST_ID) {
      this->cache = std::nullopt;
      return vk::Ok{};
    }

    std::vector<uint32_t> indices;
    std::vector<Vertex> vertices;
    std::vector<Instance> instances;
    instances.reserve(scene.meshes.size());
    std::vector<VkDrawIndexedIndirectCommand> cmds;

    for (uint32_t i = 0; i < scene.meshes.size(); i++) {
      const auto& mesh = scene.meshes[i];
      instances.emplace_back(mesh.transform.to_matrix());
      cmds.emplace_back(VkDrawIndexedIndirectCommand{
          .indexCount = static_cast<uint32_t>(mesh.indices.size()),
          .instanceCount = 1,
          .firstIndex = static_cast<uint32_t>(indices.size()),
          .vertexOffset = static_cast<int32_t>(vertices.size()),
          .firstInstance = i,
      });
      indices.insert(indices.end(), mesh.indices.begin(), mesh.indices.end());
      vertices.insert(vertices.end(), mesh.vertices.begin(),
                      mesh.vertices.end());
    }

    if (vertices.empty() || indices.empty() || instances.empty()) {
      this->cache = std::nullopt;
      return vk::Ok{};
    }

    // Allocating the buffers
    auto vtx_buff_res = make_vtx_buffer(ctx, vertices);
    RET_IF_ERR(vtx_buff_res);
    auto idx_buff_res = make_idx_buffer(ctx, indices);
    RET_IF_ERR(idx_buff_res);
    auto inst_buff_res = make_inst_buffer(ctx, instances);
    RET_IF_ERR(inst_buff_res);
    auto cmds_buffer_res = make_indirect_buffer(ctx, cmds);
    RET_IF_ERR(cmds_buffer_res);

    vk::HandleRef<VkBuffer> vtx_buff = vtx_buff_res.unwrap().buffer_ref();
    vk::HandleRef<VkBuffer> idx_buff = idx_buff_res.unwrap().buffer_ref();
    vk::HandleRef<VkBuffer> inst_buff = inst_buff_res.unwrap().buffer_ref();
    vk::HandleRef<VkBuffer> cmd_buff = cmds_buffer_res.unwrap().buffer_ref();
    auto descr_set_res =
        ctx.frame.get_descriptor_allocator().allocate(descr_layout);
    if (!descr_set_res)
      return std::move(descr_set_res.unwrap_err());
    auto descr_set = descr_set_res.unwrap();

    vk::DescriptorWriter descr_writter;
    descr_writter
        .write_buffer(0, vtx_buff, vertices.size() * sizeof(Vertex), 0,
                      vk::DescriptorType::StorageBuffer)
        .write_buffer(1, inst_buff, instances.size() * sizeof(Instance), 0,
                      vk::DescriptorType::StorageBuffer);
    descr_writter.update_set(ctx.core.manager.device, descr_set);

    this->cache = Cache{
        .transforms = scene.camera.get_matrix(),
        .idx_buff = idx_buff,
        .indirect_buff = cmd_buff,
        .draw_count = static_cast<uint32_t>(cmds.size()),
        .descr_set = descr_set,
    };

    return vk::Ok{};
  }

  auto make_vtx_buffer(PrepareCtx& ctx, std::span<const Vertex> vertices)
      -> vk::VulkanResult<vk::BufferAllocationRef> {

    // Allocating the vertex buffer
    auto vtx_buffer_res = vk::Buffer<Vertex>::create(
        ctx.core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        static_cast<uint32_t>(vertices.size()),
        vk::BufferUsageFlag::StorageBuffer, vk::MemoryUsage::Auto);
    if (!vtx_buffer_res)
      return std::move(vtx_buffer_res.unwrap_err());
    vtx_buffer_res.unwrap()
        .write(vertices)
        .unwrap(); // The flags are set properly

    return vk::BufferAllocationRef{ctx.frame.add_buffer_to_delete_queue(
        std::move(vtx_buffer_res.unwrap()))};
  }

  auto make_idx_buffer(PrepareCtx& ctx, std::span<const uint32_t> indices)
      -> vk::VulkanResult<vk::BufferAllocationRef> {

    // Allocating the vertex buffer
    auto idx_buffer_res = vk::Buffer<uint32_t>::create(
        ctx.core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        static_cast<uint32_t>(indices.size()), vk::BufferUsageFlag::IndexBuffer,
        vk::MemoryUsage::Auto);
    if (!idx_buffer_res)
      return std::move(idx_buffer_res.unwrap_err());
    idx_buffer_res.unwrap()
        .write(indices)
        .unwrap(); // The flags are set properly

    return vk::BufferAllocationRef{ctx.frame.add_buffer_to_delete_queue(
        std::move(idx_buffer_res.unwrap()))};
  }

  auto make_inst_buffer(PrepareCtx& ctx, std::span<const Instance> instances)
      -> vk::VulkanResult<vk::BufferAllocationRef> {

    // Allocating the instance buffer
    auto inst_buffer_res = vk::Buffer<Instance>::create(
        ctx.core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        static_cast<uint32_t>(instances.size()),
        vk::BufferUsageFlag::StorageBuffer, vk::MemoryUsage::Auto);
    if (!inst_buffer_res)
      return std::move(inst_buffer_res.unwrap_err());
    inst_buffer_res.unwrap()
        .write(instances)
        .unwrap(); // The flags are set properly

    return vk::BufferAllocationRef{ctx.frame.add_buffer_to_delete_queue(
        std::move(inst_buffer_res.unwrap()))};
  }

  auto make_indirect_buffer(PrepareCtx& ctx,
                            std::span<const VkDrawIndexedIndirectCommand> cmds)
      -> vk::VulkanResult<vk::BufferAllocationRef> {
    auto res = vk::Buffer<VkDrawIndexedIndirectCommand>::create(
        ctx.core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        static_cast<uint32_t>(cmds.size()), vk::BufferUsageFlag::IndirectBuffer,
        vk::MemoryUsage::Auto);
    if (!res)
      return std::move(res.unwrap_err());
    res.unwrap().write(cmds).unwrap();
    return vk::BufferAllocationRef{
        ctx.frame.add_buffer_to_delete_queue(std::move(res.unwrap()))};
  }
};

class Simple2DSpritePass : public IGraphicPass {

public:
  struct Instance {
    uint32_t texture_idx;
    Mat4 transform;
  };

  using PushCst = Mat4;

private:
  struct Cache {
    Mat4 transforms;
    vk::DescriptorSetRef descr_set;
    uint32_t instance_count;
  };

  //== Attributs ==//
  vk::GraphicPipeline pipeline;
  vk::PipelineLayoutRAII layout;
  vk::DescriptorSetLayout descr_layout;
  AssetStore asset_store = {};

  vk::Buffer<Vertex> vtx_buff;
  vk::Buffer<uint32_t> idx_buff;
  vk::Sampler sampler;

  std::optional<Cache> cache = std::nullopt;

  static constexpr uint32_t VTX_COUNT = 4;
  static constexpr std::array<Vertex, VTX_COUNT> VTX_ARRAY{
      Vertex{.pos = {0.f, 0.f, 1.f}, .u = 0.f, .normal{}, .v = 0.f}, // 0
      Vertex{.pos = {1.f, 0.f, 1.f}, .u = 1.f, .normal{}, .v = 0.f}, // 1
      Vertex{.pos = {1.f, 1.f, 1.f}, .u = 1.f, .normal{}, .v = 1.f}, // 2
      Vertex{.pos = {0.f, 1.f, 1.f}, .u = 0.f, .normal{}, .v = 1.f}, // 3
  };

  static constexpr uint32_t IDX_COUNT = 6;
  static constexpr std::array<uint32_t, IDX_COUNT> IDX_ARRAY{
      0, 1, 2, // tri 0
      0, 2, 3, // tri 1
  };

  //== Constructor ==//
private:
  Simple2DSpritePass(vk::GraphicPipeline&& pipeline_,
                     vk::PipelineLayoutRAII&& layout_,
                     vk::DescriptorSetLayout&& descr_layout_,
                     vk::Buffer<Vertex>&& vtx_buff_,
                     vk::Buffer<uint32_t>&& idx_buff_, vk::Sampler&& sampler_)
      : pipeline(std::move(pipeline_)), layout(std::move(layout_)),
        descr_layout(std::move(descr_layout_)), vtx_buff(std::move(vtx_buff_)),
        idx_buff(std::move(idx_buff_)), sampler(std::move(sampler_)) {
    Logger::log_debug("Simple2DSpritePass instanciate at {:x}",
                      reinterpret_cast<size_t>(this));
  }

public:
  using CreationResult = vk::VulkanResult<Simple2DSpritePass>;
  static auto create(EngineCore& core, vk::HandleRef<VkShaderModule> vtx_shader,
                     const char* vtx_shader_name,
                     vk::HandleRef<VkShaderModule> frag_shader,
                     const char* frag_shader_name) -> CreationResult {
    // Make buffers and sampler
    auto vtx_buff_res = create_vtx_buffer(core);
    RET_IF_ERR(vtx_buff_res);
    auto& vtx_buff = vtx_buff_res.unwrap();

    auto idx_buff_res = create_idx_buffer(core);
    RET_IF_ERR(idx_buff_res);
    auto& idx_buff = idx_buff_res.unwrap();

    auto sampler_res = create_default_sampler(core);
    RET_IF_ERR(sampler_res);
    auto& sampler = sampler_res.unwrap();

    // Make the pipeline descriptor
    vk::PipelineLayoutDescriptor layout_descr{};
    layout_descr //|
        .add_set_layout()
        .add_binding(0, vk::DescriptorType::StorageBuffer,
                     vk::ShaderStage::Vertex)
        .add_binding(1, vk::DescriptorType::SampledImage,
                     vk::ShaderStage::Fragment)
        .add_binding(2, vk::DescriptorType::Sampler, vk::ShaderStage::Fragment)
        .add_binding(3, vk::DescriptorType::StorageBuffer,
                     vk::ShaderStage::AllGraphics)
        .add_push_constant_range(vk::ShaderStage::AllGraphics, 0,
                                 sizeof(PushCst));

    // Make pipeline params
    vk::GraphicPipelineCreationParameters params{};
    params.add_vtx_input_binding_desc(0, sizeof(Vec3))
        .add_vtx_input_binding_desc(1, sizeof(float))
        .add_vtx_input_binding_desc(2, sizeof(Vec3))
        .add_vtx_input_binding_desc(3, sizeof(float))
        .add_dynamic_state(vk::DynamicState::ViewportWithCount)
        .add_dynamic_state(vk::DynamicState::ScissorWithCount)
        .add_color_attachment_format(vk::Format::R16G16B16A16Sfloat)
        .set_depth_attachment_format(vk::Format::D32Sfloat)
        .set_depth_test_enable(true)
        .set_depth_compare_op(VK_COMPARE_OP_GREATER)
        .set_cullmode(vk::CullMode::None)
        .set_front_face(true)
        .add_default_color_blend_attachment()
        .add_shader_stage({}, vk::ShaderStage::Vertex, vtx_shader,
                          vtx_shader_name)
        .add_shader_stage({}, vk::ShaderStage::Fragment, frag_shader,
                          frag_shader_name);

    auto base_res =
        IGraphicPass::create_pipeline_base(core.manager, layout_descr, params);
    RET_IF_ERR(base_res);
    auto& base = base_res.unwrap();

    return CreationResult::Ok{
        Simple2DSpritePass(std::move(base.pipeline), std::move(base.layout),
                           std::move(base.descr_layout), std::move(vtx_buff),
                           std::move(idx_buff), std::move(sampler))};
  }

  static auto create(EngineCore& core, std::filesystem::path vert_shader_path,
                     const char* vert_shader_name,
                     std::filesystem::path frag_shader_path,
                     const char* frag_shader_name)
      -> Result<Simple2DSpritePass, VariantError<CouldNotOpenFile, vk::Error>> {
    auto modules_res = IGraphicPass::load_shader_modules(
        core.manager, {vert_shader_path}, {frag_shader_path});
    RET_IF_ERR(modules_res);
    auto& modules = modules_res.unwrap();

    auto res = create(core, modules.vtx_shader_module, vert_shader_name,
                      modules.frag_mod_ref, frag_shader_name);
    if (!res)
      return {std::move(res.unwrap_err())};
    else
      return std::move(res.unwrap());
  }

  //== Methods ==//
public:
  auto prepare(PrepareCtx& ctx, const Scene& scene)
      -> vk::VulkanResult<> override {

    this->cache = std::nullopt;
    if (scene.sprite_collection.empty() ||
        scene.selected_scene != Scene::SPRITE_TEST_ID)
      return vk::Ok{};

    auto instances_buff_res = make_instance_buffer(ctx, scene);
    if (!instances_buff_res)
      return std::move(instances_buff_res.unwrap_err());
    auto& instances_buff = instances_buff_res.unwrap();

    auto descr_set_res =
        ctx.frame.get_descriptor_allocator().allocate(descr_layout);
    if (!descr_set_res)
      return std::move(descr_set_res.unwrap_err());
    auto descr_set = descr_set_res.unwrap();

    write_descr_set(ctx, scene, vtx_buff, instances_buff, descr_set);

    ctx.frame.add_buffer_to_delete_queue(std::move(instances_buff));

    this->cache = Cache{
        .transforms = scene.camera.get_matrix(),
        .descr_set = descr_set,
        .instance_count = static_cast<uint32_t>(instances_buff.size()),
    };

    return vk::Ok{};
  }

protected:
  auto get_pipeline() -> vk::GraphicPipeline& override {
    return this->pipeline;
  }
  auto get_descr_set() -> vk::DescriptorSetRef override {
    return this->cache->descr_set;
  }
  auto get_pipeline_layout() -> vk::PipelineLayoutRAII& override {
    return this->layout;
  }

  auto record_draw(PassCtx& ctx) -> void override {
    vkCmdDrawIndexed(ctx.cmd, IDX_COUNT, this->cache->instance_count, 0, 0, 0);
  }

  auto is_record_necessary() -> bool override { return cache.has_value(); }

  auto record_cmd_before_begin_rendering(PassCtx&) -> void override {
    mjtassert(
        cache.has_value(),
        "The prepare function should have been called before the record one !");
  };
  auto bind_push_cst(PassCtx& ctx) -> void override {
    PushCst push_cst = cache->transforms;

    vkCmdPushConstants(ctx.cmd, layout.ref(),
                       vk::ShaderStages{vk::ShaderStage::AllGraphics}, 0,
                       sizeof(PushCst), &push_cst);
  }
  auto additional_before_draw_cmd(PassCtx& ctx) -> void override {
    vkCmdBindIndexBuffer(ctx.cmd, this->idx_buff.buffer_ref(), 0,
                         VK_INDEX_TYPE_UINT32);
  };

private:
  static auto create_vtx_buffer(EngineCore& core)
      -> vk::VulkanResult<vk::Buffer<Vertex>> {
    auto vtx_buffer_res = vk::Buffer<Vertex>::create(
        core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        VTX_COUNT, vk::BufferUsageFlag::StorageBuffer, vk::MemoryUsage::Auto);
    if (!vtx_buffer_res)
      return vtx_buffer_res;
    assert_ok(
        vtx_buffer_res.unwrap().write(VTX_ARRAY)); // The flag are set properly
    return vtx_buffer_res;
  }

  static auto create_idx_buffer(EngineCore& core)
      -> vk::VulkanResult<vk::Buffer<unsigned int>> {
    auto idx_buffer_res = vk::Buffer<uint32_t>::create(

        core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        IDX_COUNT, vk::BufferUsageFlag::IndexBuffer, vk::MemoryUsage::Auto);
    if (!idx_buffer_res)
      return idx_buffer_res;
    assert_ok(
        idx_buffer_res.unwrap().write(IDX_ARRAY)); // The flag are set properly

    return idx_buffer_res;
  }

  static auto create_default_sampler(EngineCore& core)
      -> vk::VulkanResult<vk::Sampler> {
    vk::Sampler::CreateInfo create_infos{
        .flags = {},
        .mag_filter = vk::Filter::Nearest,
        .min_filter = vk::Filter::Nearest,
        .mipmap_mode = vk::SamplerMipmapMode::Nearest,
        .address_mode_u = vk::SamplerAddressMode::Repeat,
        .address_mode_v = vk::SamplerAddressMode::Repeat,
        .address_mode_w = vk::SamplerAddressMode::Repeat,
    };

    return vk::Sampler::create(core.manager, create_infos);
  }

  auto make_instance_buffer(PrepareCtx& ctx, const Scene& scene)
      -> vk::VulkanResult<vk::Buffer<Instance>> {
    std::vector<Instance> instances{scene.sprite_collection.size()};

    uint32_t index = 0u;
    for (auto& inst : instances) {
      inst.transform = scene.sprite_collection[index].transform;
      inst.texture_idx = index;
      index++;
    }

    auto buff_res = vk::Buffer<Instance>::create(
        ctx.core.allocator, {},
        {vk::AllocationCreateFlag::Mapped,
         vk::AllocationCreateFlag::HostAccessSequentialWrite},
        index, vk::BufferUsageFlag::StorageBuffer, vk::MemoryUsage::Auto);

    if (!buff_res)
      buff_res.unwrap().write(instances).unwrap(); // Flags are set properly

    return buff_res;
  }

  auto write_descr_set(PrepareCtx& ctx, const Scene& scene,
                       vk::Buffer<Vertex>& vtx_buff,
                       vk::Buffer<Instance>& instances,
                       vk::DescriptorSetRef descr_set) -> void {

    vk::DescriptorWriter w{};
    w.write_buffer(0, vtx_buff.buffer_ref(), VTX_COUNT, 0,
                   vk::DescriptorType::StorageBuffer);

    auto sampler_ref = sampler.ref();
    uint32_t index = 0;
    for (auto& s : scene.sprite_collection)
      w.write_image(1, s.view.ref(), vk::ImageLayout::ShaderReadOnlyOptimal,
                    vk::DescriptorType::SampledImage, std::nullopt, index);

    w.write_sampler(2, sampler_ref);
    w.write_buffer(3, instances.buffer_ref(), instances.size(), 0,
                   vk::DescriptorType::StorageBuffer);

    w.update_set(ctx.core.manager.device, descr_set);
  }
};

#undef RET_IF_ERR

} // namespace mjt