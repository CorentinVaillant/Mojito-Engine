#pragma once

#include "backend/vk/device_manager.hpp"
#include "mjt_utils/assert.hpp"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/descriptor_set_layout.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_utils/log.hpp"

namespace mjt::vk {

class Backend;

class GraphicPipeline;
class ComputePipeline;

using PipelineRAII = HandlerLock<VkPipeline, DestroyerFromDevice>;

using PipelineLayoutRAII = HandlerLock<VkPipelineLayout, DestroyerFromDevice>;

//------ Pipeline creation Helpers ------//

class PipelineLayoutDescriptor {
  //== Inner types ==//
private:
  struct ReducedDescriptorSetLayoutCreateInfo {
    VkDescriptorSetLayoutCreateFlags flags;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
  };

  //== Attributs ==//
private:
  VkPipelineLayoutCreateFlags _flags = {};
  std::vector<ReducedDescriptorSetLayoutCreateInfo> _set_layouts{};
  std::vector<VkPushConstantRange> _push_constants_ranges{};

  //== Setters ==//
public:
  auto clear() -> PipelineLayoutDescriptor& { return *this = {}; }

  auto set_create_flags(PipelineLayoutCreateFlags flags)
      -> PipelineLayoutDescriptor& {
    this->_flags = flags;
    return *this;
  }

  auto add_create_flags(PipelineLayoutCreateFlags flags)
      -> PipelineLayoutDescriptor& {
    this->_flags |= flags;
    return *this;
  }

  auto clear_create_flags() -> PipelineLayoutDescriptor& {
    this->_flags = {};
    return *this;
  }

  auto add_set_layout(DescriptorSetLayoutCreateFlags flags = {})
      -> PipelineLayoutDescriptor& {
    _set_layouts.emplace_back(
        ReducedDescriptorSetLayoutCreateInfo{.flags = flags, .bindings = {}});
    return *this;
  }

  auto add_binding(uint32_t binding, DescriptorType descr_type,
                   ShaderStages stages, uint32_t descr_count = 1)
      -> PipelineLayoutDescriptor& {
    mjtassert(!_set_layouts.empty(),
              "call add_set_layout() before add_binding().");
    _set_layouts.back().bindings.emplace_back(VkDescriptorSetLayoutBinding{
        .binding = binding,
        .descriptorType = static_cast<VkDescriptorType>(descr_type),
        .descriptorCount = descr_count,
        .stageFlags = stages,
        .pImmutableSamplers = nullptr,
    });
    return *this;
  }

  auto clear_set_layouts() -> PipelineLayoutDescriptor& {
    _set_layouts.clear();
    return *this;
  }

  auto add_push_constant_range(ShaderStages stages, uint32_t offset,
                               uint32_t size) -> PipelineLayoutDescriptor& {
    _push_constants_ranges.emplace_back(VkPushConstantRange{
        .stageFlags = stages,
        .offset = offset,
        .size = size,
    });
    return *this;
  }

  auto clear_push_constant_ranges() -> PipelineLayoutDescriptor& {
    _push_constants_ranges.clear();
    return *this;
  }

  //== Methods ==//
public:
  struct CreationResult {
    PipelineLayoutRAII layout;
    std::vector<DescriptorSetLayoutRAII> set_layouts; // To keep alive
  };

  [[nodiscard]] auto create(DestroyerFromDevice manager) const
      -> VulkanResult<CreationResult> {

    std::vector<DescriptorSetLayoutRAII> set_layouts;
    set_layouts.reserve(_set_layouts.size());

    for (const auto& reduced : _set_layouts) {
      VkDescriptorSetLayoutCreateInfo create_info{
          .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
          .pNext = nullptr,
          .flags = reduced.flags,
          .bindingCount = static_cast<uint32_t>(reduced.bindings.size()),
          .pBindings = reduced.bindings.data(),
      };

      VkDescriptorSetLayout raw_layout;
      VulkanResult<> res = MakeVulkanResult(vkCreateDescriptorSetLayout(
          manager.device, &create_info, manager.palloc, &raw_layout));
      if (!res) {
        return std::move(res.unwrap_err());
      }

      set_layouts.emplace_back(raw_layout, manager);
    }

    std::vector<VkDescriptorSetLayout> raw_set_layouts;
    raw_set_layouts.reserve(set_layouts.size());
    for (auto& sl : set_layouts) raw_set_layouts.emplace_back(sl.ref());

    VkPipelineLayoutCreateInfo layout_info{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pNext = nullptr,
        .flags = _flags,
        .setLayoutCount = static_cast<uint32_t>(raw_set_layouts.size()),
        .pSetLayouts = raw_set_layouts.data(),
        .pushConstantRangeCount =
            static_cast<uint32_t>(_push_constants_ranges.size()),
        .pPushConstantRanges = _push_constants_ranges.data(),
    };

    VkPipelineLayout raw_layout;
    return MakeVulkanResult(vkCreatePipelineLayout(manager.device, &layout_info,
                                                   manager.palloc, &raw_layout))
        .replace_ok(CreationResult{
            .layout = PipelineLayoutRAII{raw_layout, manager},
            .set_layouts = std::move(set_layouts),
        });
  }
};

class PipelineCreationParameters {
  friend GraphicPipeline;
  friend ComputePipeline;

  struct ReducedPipelineShaderStageCreateInfo {
    VkPipelineShaderStageCreateFlags _pipeline_shader_stage_create_flags = {};
    VkShaderStageFlagBits _shader_stages = {};
    VkShaderModule module = VK_NULL_HANDLE;
    const char* name = "main";
  };

  //== Attributs ==//
private:
  VkPipelineCreateFlags _create_flags;
  std::vector<ReducedPipelineShaderStageCreateInfo> _pipeline_shader_stages =
      {};

  //== Setters ==//
public:
  auto clear() -> PipelineCreationParameters& {
    *this = {};
    return *this;
  }

  auto set_create_flags(PipelineCreateFlags flags)
      -> PipelineCreationParameters& {
    _create_flags = flags;

    return *this;
  }

  auto clear_create_flags() -> PipelineCreationParameters& {
    _create_flags = {};

    return *this;
  }

  auto add_create_flags(PipelineCreateFlags flags)
      -> PipelineCreationParameters& {
    _create_flags |= flags.flags;

    return *this;
  }

  auto add_shader_stage(PipelineShaderStageCreateFlags flags, ShaderStage stage,
                        HandleRef<VkShaderModule> module,
                        const char* name = "main")
      -> PipelineCreationParameters& {
    _pipeline_shader_stages.emplace_back(ReducedPipelineShaderStageCreateInfo{
        ._pipeline_shader_stage_create_flags = flags,
        ._shader_stages = static_cast<VkShaderStageFlagBits>(stage),
        .module = module,
        .name = name,
    });

    return *this;
  }

  auto add_shader_stage() -> PipelineCreationParameters& {
    _pipeline_shader_stages.clear();
    return *this;
  }

  //== Getters ==//

  [[nodiscard]] auto get_pipeline_shader_stages() const
      -> std::vector<VkPipelineShaderStageCreateInfo> {
    std::vector<VkPipelineShaderStageCreateInfo> stages{
        _pipeline_shader_stages.size()};
    for (size_t i = 0; i < _pipeline_shader_stages.size(); i++) {
      const auto& infos = _pipeline_shader_stages[i];
      stages[i] = VkPipelineShaderStageCreateInfo{
          .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .pNext = nullptr,
          .flags = infos._pipeline_shader_stage_create_flags,
          .stage = infos._shader_stages,
          .module = infos.module,
          .pName = infos.name,
          .pSpecializationInfo = nullptr,
      };
    }
    return stages;
  }
};

//------ GraphicPipeline ------//

class GraphicPipelineCreationParameters : public PipelineCreationParameters {
  friend GraphicPipeline;

  // VkPipelineVertexInputStateCreateInfo
  std::vector<VkVertexInputBindingDescription> _vtx_input_binding_desc = {};
  std::vector<VkVertexInputAttributeDescription> _vtx_input_attr_desc = {};
  // VkPipelineInputAssemblyStateCreateInfo
  VkPrimitiveTopology _topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
  VkBool32 _primitive_restart_enable = VK_FALSE;

  // VkPipelineTessellationStateCreateInfo
  uint32_t _patch_control_point = 0;

  // VkPipelineViewportStateCreateInfo
  std::vector<VkViewport> _viewports = {};
  std::vector<VkRect2D> _scissors = {};

  // VkPipelineRasterizationStateCreateInfo
  VkBool32 _depth_clamp_enabled = VK_FALSE,
           _rasterizer_discard_enable = VK_FALSE, _depth_bias_enable = VK_FALSE;
  VkPolygonMode _polygon_mode = VK_POLYGON_MODE_FILL;
  VkCullModeFlags _cullmode = VK_CULL_MODE_NONE;
  VkFrontFace _front_face = VK_FRONT_FACE_COUNTER_CLOCKWISE;
  float _depth_bias_constant_factor = 0;
  float _depth_bias_clamp = 0;
  float _depth_bias_slope_factor = 0;
  float _line_width = 1.f;

  // VkPipelineMultisampleStateCreateInfo
  VkSampleCountFlagBits _rasterization_samples = VK_SAMPLE_COUNT_1_BIT;
  VkBool32 _alpha_to_coverage_enable = VK_FALSE,
           _alpha_to_one_enable = VK_FALSE;
  float _min_sample_shading = NAN; // NAN means no sample shading
  std::vector<VkSampleMask> _sample_masks = {};

  // VkPipelineDepthStencilStateCreateInfo
  PipelineDepthStencilStatesCreate _depth_stencil_flags = {};
  VkBool32 _depth_test_enable = VK_TRUE;
  VkBool32 _depth_write_enable = VK_TRUE;
  VkCompareOp _depth_compare_op = VK_COMPARE_OP_LESS;
  VkBool32 _depth_bounds_test_enable = VK_FALSE;
  VkBool32 _stencil_test_enable = VK_FALSE;
  VkStencilOpState _front = {
      .failOp = VK_STENCIL_OP_KEEP,
      .passOp = VK_STENCIL_OP_KEEP,
      .depthFailOp = VK_STENCIL_OP_KEEP,
      .compareOp = VK_COMPARE_OP_ALWAYS,
      .compareMask = 0,
      .writeMask = 0,
      .reference = 0,
  };
  VkStencilOpState _back = _front;
  float _min_depth_bounds = 0.f;
  float _max_depth_bounds = 1.f;

  // VkPipelineColorBlendStateCreateInfo
  std::vector<VkPipelineColorBlendAttachmentState> _color_blend_attachments =
      {};
  VkBool32 _logic_op_enable = VK_FALSE;
  VkLogicOp _logic_op = VK_LOGIC_OP_COPY;
  std::array<float, 4> _blend_constants = {0.f, 0.f, 0.f, 0.f};

  // VkPipelineDynamicStateCreateInfo
  std::vector<VkDynamicState> _dynamic_states = {};

  // VkPipelineRenderingCreateInfo (dynamic rendering)
  uint32_t _view_mask = 0;
  std::vector<VkFormat> _color_attachment_formats = {};
  VkFormat _depth_attachment_format = VK_FORMAT_UNDEFINED;
  VkFormat _stencil_attachment_format = VK_FORMAT_UNDEFINED;

public:
  //== Methods ==//
  auto clear() -> GraphicPipelineCreationParameters& {
    *this = GraphicPipelineCreationParameters{};
    return *this;
  }

  //== Setters ==//

  //-- VkPipelineVertexInputStateCreateInfo
  auto add_vtx_input_binding_desc(uint32_t binding, uint32_t stride,
                                  bool input_rate_vertex = true)
      -> GraphicPipelineCreationParameters& {
    this->_vtx_input_binding_desc.emplace_back(VkVertexInputBindingDescription{
        .binding = binding,
        .stride = stride,
        .inputRate = input_rate_vertex ? VK_VERTEX_INPUT_RATE_VERTEX
                                       : VK_VERTEX_INPUT_RATE_INSTANCE,
    });
    return *this;
  }

  auto clear_vtx_input_binding_desc() -> GraphicPipelineCreationParameters& {
    this->_vtx_input_binding_desc.clear();
    return *this;
  }

  auto add_vtx_input_attribut_desc(uint32_t location, uint32_t binding,
                                   VkFormat format, uint32_t offset)
      -> GraphicPipelineCreationParameters& {
    this->_vtx_input_attr_desc.emplace_back(VkVertexInputAttributeDescription{
        .location = location,
        .binding = binding,
        .format = format,
        .offset = offset,
    });
    return *this;
  }

  auto clear_vtx_input_attr_desc() -> GraphicPipelineCreationParameters& {
    this->_vtx_input_attr_desc.clear();
    return *this;
  }

  //-- VkPipelineInputAssemblyStateCreateInfo
  auto set_primitve_topology(PrimitiveTopology val)
      -> GraphicPipelineCreationParameters& {
    this->_topology = static_cast<VkPrimitiveTopology>(val);
    return *this;
  }

  auto set_primitve_restart(bool val = true)
      -> GraphicPipelineCreationParameters& {
    this->_primitive_restart_enable = static_cast<VkBool32>(val);
    return *this;
  }

  //-- VkPipelineTessellationStateCreateInfo
  auto set_patch_control_points(uint32_t v)
      -> GraphicPipelineCreationParameters& {
    this->_patch_control_point = v;
    return *this;
  }

  //-- VkPipelineViewportStateCreateInfo
  auto add_viewport(VkViewport viewport, VkRect2D rect)
      -> GraphicPipelineCreationParameters& {
    this->_viewports.emplace_back(viewport);
    this->_scissors.emplace_back(rect);
    return *this;
  }

  auto add_viewport(Vec2 upper_left, Vec2 sizes, float min_depth,
                    float max_depth, I32Vec2 offset, U32Vec2 extent)
      -> GraphicPipelineCreationParameters& {
    return add_viewport(
        VkViewport{
            .x = upper_left.x,
            .y = upper_left.y,
            .width = sizes.x,
            .height = sizes.y,
            .minDepth = min_depth,
            .maxDepth = max_depth,
        },
        VkRect2D{
            .offset = {.x = offset.x, .y = offset.y},
            .extent = {.width = extent.x, .height = extent.y},
        });
  }

  auto clear_viewports() -> GraphicPipelineCreationParameters& {
    this->_viewports.clear();
    this->_scissors.clear();
    return *this;
  }

  //-- VkPipelineRasterizationStateCreateInfo
  auto set_depth_clamp_enabled(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_depth_clamp_enabled = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_rasterizer_discard_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_rasterizer_discard_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_polygon_mode(VkPolygonMode mode)
      -> GraphicPipelineCreationParameters& {
    this->_polygon_mode = mode;
    return *this;
  }

  auto set_depth_bias_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_depth_bias_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_cullmode(CullMode cull_mode) -> GraphicPipelineCreationParameters& {
    this->_cullmode = static_cast<VkCullModeFlags>(cull_mode);
    return *this;
  }

  auto set_front_face(bool clock_wise) -> GraphicPipelineCreationParameters& {
    this->_front_face =
        clock_wise ? VK_FRONT_FACE_CLOCKWISE : VK_FRONT_FACE_COUNTER_CLOCKWISE;
    return *this;
  }

  auto set_depth_bias_constant_factor(float val)
      -> GraphicPipelineCreationParameters& {
    this->_depth_bias_constant_factor = val;
    return *this;
  }
  auto set_depth_bias_clamp(float val) -> GraphicPipelineCreationParameters& {
    this->_depth_bias_clamp = val;
    return *this;
  }
  auto set_depth_bias_slope_factor(float val)
      -> GraphicPipelineCreationParameters& {
    this->_depth_bias_slope_factor = val;
    return *this;
  }
  auto set_line_width(float val) -> GraphicPipelineCreationParameters& {
    this->_line_width = val;
    return *this;
  }

  //-- VkPipelineMultisampleStateCreateInfo
  auto set_rasterization_samples(SampleCount v)
      -> GraphicPipelineCreationParameters& {
    this->_rasterization_samples = static_cast<VkSampleCountFlagBits>(v);
    return *this;
  }

  auto disable_sample_shading() -> GraphicPipelineCreationParameters& {
    this->_min_sample_shading = NAN;
    return *this;
  }

  auto set_min_sample_shading(float v) -> GraphicPipelineCreationParameters& {
    this->_min_sample_shading = v;
    return *this;
  }

  auto enable_alpha_to_coverage(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_alpha_to_coverage_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto enable_alpha_to_one(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_alpha_to_one_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_masks(std::vector<VkSampleMask>&& masks)
      -> GraphicPipelineCreationParameters& {
    this->_sample_masks = std::move(masks);
    return *this;
  }

  //-- VkPipelineDepthStencilStateCreateInfo
  auto set_depth_stencil_flags(PipelineDepthStencilStatesCreate flags)
      -> GraphicPipelineCreationParameters& {
    this->_depth_stencil_flags = flags;
    return *this;
  }

  auto set_depth_test_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_depth_test_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_depth_write_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_depth_write_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_depth_compare_op(VkCompareOp op)
      -> GraphicPipelineCreationParameters& {
    this->_depth_compare_op = op;
    return *this;
  }

  auto set_depth_bounds_test_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_depth_bounds_test_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_depth_bounds(float min, float max)
      -> GraphicPipelineCreationParameters& {
    this->_min_depth_bounds = min;
    this->_max_depth_bounds = max;
    return *this;
  }

  auto set_stencil_test_enable(bool enable = true)
      -> GraphicPipelineCreationParameters& {
    this->_stencil_test_enable = static_cast<VkBool32>(enable);
    return *this;
  }

  auto set_stencil_front(VkStencilOpState state)
      -> GraphicPipelineCreationParameters& {
    this->_front = state;
    return *this;
  }

  auto set_stencil_back(VkStencilOpState state)
      -> GraphicPipelineCreationParameters& {
    this->_back = state;
    return *this;
  }

  //-- VkPipelineColorBlendStateCreateInfo
  auto add_color_blend_attachment(VkPipelineColorBlendAttachmentState state)
      -> GraphicPipelineCreationParameters& {
    this->_color_blend_attachments.emplace_back(state);
    return *this;
  }

  auto add_color_blend_attachment(
      bool blend_enable, BlendFactor src_color_blend_factor,
      BlendFactor dst_color_blend_factor, BlendOp color_blend_op,
      BlendFactor src_alpha_blend_factor, BlendFactor dst_alpha_blend_factor,
      BlendOp alpha_blend_op,
      ColorComponentFlags color_write_mask = ColorComponentFlag::All)
      -> GraphicPipelineCreationParameters& {
    this->_color_blend_attachments.emplace_back(
        VkPipelineColorBlendAttachmentState{
            .blendEnable = static_cast<VkBool32>(blend_enable),
            .srcColorBlendFactor =
                static_cast<VkBlendFactor>(src_color_blend_factor),
            .dstColorBlendFactor =
                static_cast<VkBlendFactor>(dst_color_blend_factor),
            .colorBlendOp = static_cast<VkBlendOp>(color_blend_op),
            .srcAlphaBlendFactor =
                static_cast<VkBlendFactor>(src_alpha_blend_factor),
            .dstAlphaBlendFactor =
                static_cast<VkBlendFactor>(dst_alpha_blend_factor),
            .alphaBlendOp = static_cast<VkBlendOp>(alpha_blend_op),
            .colorWriteMask = color_write_mask,
        });
    return *this;
  }

  auto add_default_color_blend_attachment(bool blend_enable = false)
      -> GraphicPipelineCreationParameters& {
    return add_color_blend_attachment(VkPipelineColorBlendAttachmentState{
        .blendEnable = static_cast<VkBool32>(blend_enable),
        .srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA,
        .dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
        .colorBlendOp = VK_BLEND_OP_ADD,
        .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
        .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
        .alphaBlendOp = VK_BLEND_OP_ADD,
        .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                          VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
    });
  }

  auto clear_color_blend_attachments() -> GraphicPipelineCreationParameters& {
    this->_color_blend_attachments.clear();
    return *this;
  }

  auto set_logic_op(VkLogicOp op) -> GraphicPipelineCreationParameters& {
    this->_logic_op_enable = VK_TRUE;
    this->_logic_op = op;
    return *this;
  }

  auto disable_logic_op() -> GraphicPipelineCreationParameters& {
    this->_logic_op_enable = VK_FALSE;
    return *this;
  }

  auto set_blend_constants(float r, float g, float b, float a)
      -> GraphicPipelineCreationParameters& {
    this->_blend_constants[0] = r;
    this->_blend_constants[1] = g;
    this->_blend_constants[2] = b;
    this->_blend_constants[3] = a;
    return *this;
  }

  //-- VkPipelineDynamicStateCreateInfo
  auto add_dynamic_state(DynamicState state)
      -> GraphicPipelineCreationParameters& {
    this->_dynamic_states.emplace_back(static_cast<VkDynamicState>(state));
    return *this;
  }

  auto clear_dynamic_states() -> GraphicPipelineCreationParameters& {
    this->_dynamic_states.clear();
    return *this;
  }

  //-- VkPipelineRenderingCreateInfo
  auto set_view_mask(uint32_t mask) -> GraphicPipelineCreationParameters& {
    this->_view_mask = mask;
    return *this;
  }

  auto add_color_attachment_format(Format format)
      -> GraphicPipelineCreationParameters& {
    this->_color_attachment_formats.emplace_back(static_cast<VkFormat>(format));
    return *this;
  }

  auto clear_color_attachment_formats() -> GraphicPipelineCreationParameters& {
    this->_color_attachment_formats.clear();
    return *this;
  }

  auto set_depth_attachment_format(Format format)
      -> GraphicPipelineCreationParameters& {
    this->_depth_attachment_format = static_cast<VkFormat>(format);
    return *this;
  }

  auto set_stencil_attachment_format(Format format)
      -> GraphicPipelineCreationParameters& {
    this->_stencil_attachment_format = static_cast<VkFormat>(format);
    return *this;
  }

  //== Getters ==//
public:
  [[nodiscard]] auto
  get_vertex_input_state() const& -> VkPipelineVertexInputStateCreateInfo {
    return VkPipelineVertexInputStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .vertexBindingDescriptionCount =
            static_cast<uint32_t>(this->_vtx_input_binding_desc.size()),
        .pVertexBindingDescriptions = this->_vtx_input_binding_desc.data(),
        .vertexAttributeDescriptionCount =
            static_cast<uint32_t>(this->_vtx_input_attr_desc.size()),
        .pVertexAttributeDescriptions = this->_vtx_input_attr_desc.data(),
    };
  }

  [[nodiscard]] auto get_pipeline_input_assembly_state_create_info()
      const& -> VkPipelineInputAssemblyStateCreateInfo {
    return VkPipelineInputAssemblyStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .topology = this->_topology,
        .primitiveRestartEnable = this->_primitive_restart_enable,
    };
  }

  [[nodiscard]] auto get_pipeline_tessellation_state_create_info()
      const& -> VkPipelineTessellationStateCreateInfo {
    return VkPipelineTessellationStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .patchControlPoints = this->_patch_control_point,
    };
  }

  [[nodiscard]] auto get_pipeline_viewport_state_create_info()
      const& -> VkPipelineViewportStateCreateInfo {
    return VkPipelineViewportStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .viewportCount = static_cast<uint32_t>(this->_viewports.size()),
        .pViewports = this->_viewports.data(),
        .scissorCount = static_cast<uint32_t>(this->_scissors.size()),
        .pScissors = this->_scissors.data(),
    };
  }

  [[nodiscard]] auto get_pipeline_rasterization_state_create_info()
      const& -> VkPipelineRasterizationStateCreateInfo {
    return VkPipelineRasterizationStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .depthClampEnable = this->_depth_clamp_enabled,
        .rasterizerDiscardEnable = this->_rasterizer_discard_enable,
        .polygonMode = this->_polygon_mode,
        .cullMode = this->_cullmode,
        .frontFace = this->_front_face,
        .depthBiasEnable = this->_depth_bias_enable,
        .depthBiasConstantFactor = this->_depth_bias_constant_factor,
        .depthBiasClamp = this->_depth_bias_clamp,
        .depthBiasSlopeFactor = this->_depth_bias_slope_factor,
        .lineWidth = this->_line_width,
    };
  }

  [[nodiscard]] auto get_pipeline_multisample_state_create_info()
      const& -> VkPipelineMultisampleStateCreateInfo {
    return VkPipelineMultisampleStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .rasterizationSamples = _rasterization_samples,
        .sampleShadingEnable =
            std::isnan(_min_sample_shading) ? VK_FALSE : VK_TRUE,
        .minSampleShading = _min_sample_shading,
        .pSampleMask = _sample_masks.data(),
        .alphaToCoverageEnable = _alpha_to_coverage_enable,
        .alphaToOneEnable = _alpha_to_one_enable,
    };
  }

  [[nodiscard]] auto get_pipeline_color_blend_state_create_info()
      const& -> VkPipelineColorBlendStateCreateInfo {
    return VkPipelineColorBlendStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .logicOpEnable = this->_logic_op_enable,
        .logicOp = this->_logic_op,
        .attachmentCount =
            static_cast<uint32_t>(this->_color_blend_attachments.size()),
        .pAttachments = this->_color_blend_attachments.data(),
        .blendConstants = {this->_blend_constants[0], this->_blend_constants[1],
                           this->_blend_constants[2],
                           this->_blend_constants[3]},
    };
  }

  [[nodiscard]] auto get_pipeline_depth_stencil_state_create_info()
      const& -> VkPipelineDepthStencilStateCreateInfo {
    return VkPipelineDepthStencilStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = this->_depth_stencil_flags,
        .depthTestEnable = this->_depth_test_enable,
        .depthWriteEnable = this->_depth_write_enable,
        .depthCompareOp = this->_depth_compare_op,
        .depthBoundsTestEnable = this->_depth_bounds_test_enable,
        .stencilTestEnable = this->_stencil_test_enable,
        .front = this->_front,
        .back = this->_back,
        .minDepthBounds = this->_min_depth_bounds,
        .maxDepthBounds = this->_max_depth_bounds,
    };
  }

  [[nodiscard]] auto get_pipeline_dynamic_state_create_info()
      const& -> VkPipelineDynamicStateCreateInfo {
    return VkPipelineDynamicStateCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {},
        .dynamicStateCount =
            static_cast<uint32_t>(this->_dynamic_states.size()),
        .pDynamicStates = this->_dynamic_states.data(),
    };
  }

  [[nodiscard]] auto
  get_pipeline_rendering_create_info() const& -> VkPipelineRenderingCreateInfo {
    return VkPipelineRenderingCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .pNext = nullptr,
        .viewMask = this->_view_mask,
        .colorAttachmentCount =
            static_cast<uint32_t>(this->_color_attachment_formats.size()),
        .pColorAttachmentFormats = this->_color_attachment_formats.data(),
        .depthAttachmentFormat = this->_depth_attachment_format,
        .stencilAttachmentFormat = this->_stencil_attachment_format,
    };
  }
};

class GraphicPipeline final : public PipelineRAII {

  //== Constructor ==//
private:
  GraphicPipeline(PipelineRAII&& v) : PipelineRAII(std::move(v)) {
    Logger::log_debug("Graphical pipeline instanciate at {:x}",
                      reinterpret_cast<size_t>(this));
  }

  GraphicPipeline(DestroyerFromDevice manager, VkPipeline v)
      : GraphicPipeline(PipelineRAII{v, manager}) {}

public:
  static auto create(DestroyerFromDevice manager,
                     const GraphicPipelineCreationParameters& param,
                     HandleRef<VkPipelineLayout> layout)
      -> VulkanResult<GraphicPipeline> {

    auto stages = param.get_pipeline_shader_stages();

    auto vertex_input_state = param.get_vertex_input_state();
    auto input_assembly_state =
        param.get_pipeline_input_assembly_state_create_info();
    auto tessellation_state =
        param.get_pipeline_tessellation_state_create_info();
    auto viewport_state = param.get_pipeline_viewport_state_create_info();
    auto rasterization_state =
        param.get_pipeline_rasterization_state_create_info();
    auto multisample_state = param.get_pipeline_multisample_state_create_info();
    auto depth_stencil_state =
        param.get_pipeline_depth_stencil_state_create_info();
    auto color_blend_state = param.get_pipeline_color_blend_state_create_info();
    auto dynamic_state = param.get_pipeline_dynamic_state_create_info();
    auto rendering_info = param.get_pipeline_rendering_create_info();

    VkGraphicsPipelineCreateInfo create_info{
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .pNext = &rendering_info,
        .flags = param._create_flags,
        .stageCount = static_cast<uint32_t>(stages.size()),
        .pStages = stages.data(),
        .pVertexInputState = &vertex_input_state,
        .pInputAssemblyState = &input_assembly_state,
        .pTessellationState = &tessellation_state,
        .pViewportState = &viewport_state,
        .pRasterizationState = &rasterization_state,
        .pMultisampleState = &multisample_state,
        .pDepthStencilState = &depth_stencil_state,
        .pColorBlendState = &color_blend_state,
        .pDynamicState = &dynamic_state,
        .layout = layout,
        .renderPass = VK_NULL_HANDLE,
        .subpass = ~0u,
        .basePipelineHandle = VK_NULL_HANDLE,
        .basePipelineIndex = ~0,
    };

    VkPipeline result;

    return MakeVulkanResult(
               vkCreateGraphicsPipelines(manager.device, VK_NULL_HANDLE, 1,
                                         &create_info, manager.palloc, &result))
        .replace_ok(GraphicPipeline{manager, result});
  }

  //== Methods ==//

  auto bind(HandleRef<VkCommandBuffer> cmd) -> void {
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, handle);
  }
};

class ComputePipelineCreationParameter : public PipelineCreationParameters {};

class ComputePipeline : public PipelineRAII {

  //== Constructor ==//
public:
  ComputePipeline(PipelineRAII&& rval) : PipelineRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager,
                     const ComputePipelineCreationParameter& params,
                     HandleRef<VkPipelineLayout> layout)
      -> VulkanResult<ComputePipeline> {

    auto stages = params.get_pipeline_shader_stages();
    if (stages.size() > 1)
      Logger::log_warning("{} stages are found inside the pipeline creation "
                          "parameters, only the first one will be used",
                          stages.size());

    VkComputePipelineCreateInfo info{
        .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .pNext = nullptr,
        .flags = params._create_flags,
        .stage = stages.empty() ? VkPipelineShaderStageCreateInfo{} : stages[0],
        .layout = layout,
        .basePipelineHandle = VK_NULL_HANDLE,
        .basePipelineIndex = 0,
    };

    VkPipeline result;
    return MakeVulkanResult(vkCreateComputePipelines(manager.device,
                                                     VK_NULL_HANDLE, 1, &info,
                                                     manager.palloc, &result))
        .replace_ok(ComputePipeline{PipelineRAII{result, manager}});
  }

  //== Methods ==//
  auto bind(HandleRef<VkCommandBuffer> cmd) -> void {
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, handle);
  }
};

//------ Futur other pipeliens ------//
} // namespace mjt::vk