#pragma once

#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/vk_utils.hpp"

namespace mjt::vk {

class SamplerRef : public HandleRef<VkSampler> {
public:
  SamplerRef(const HandleRef<VkSampler>& val) : HandleRef<VkSampler>(val) {}
};

using SamplerRAII = HandlerLock<VkSampler, DestroyerFromDevice>;

class Sampler : public SamplerRAII {

  //== Inner types ==//
public:
  struct CreateInfo {
    SamplerCreateFlags flags;
    Filter mag_filter;
    Filter min_filter;
    SamplerMipmapMode mipmap_mode;
    SamplerAddressMode address_mode_u;
    SamplerAddressMode address_mode_v;
    SamplerAddressMode address_mode_w;
    float mip_load_bias = 0.f;
    bool anisotropy_enable = false;
    float max_anisotropy = 1.f;
    bool compare_enable = false;
    CompareOp compare_op = CompareOp::Never;
    float min_load = 0.f;
    float max_load = 1.f;
    BorderColor border_color = BorderColor::FloatTransparentBlack;
    bool unormalized_coordinates = false;

    operator VkSamplerCreateInfo() const {

      return VkSamplerCreateInfo{
          .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
          .pNext = nullptr,
          .flags = flags,
          .magFilter = static_cast<VkFilter>(mag_filter),
          .minFilter = static_cast<VkFilter>(min_filter),
          .mipmapMode = static_cast<VkSamplerMipmapMode>(mipmap_mode),
          .addressModeU = static_cast<VkSamplerAddressMode>(address_mode_u),
          .addressModeV = static_cast<VkSamplerAddressMode>(address_mode_v),
          .addressModeW = static_cast<VkSamplerAddressMode>(address_mode_w),
          .mipLodBias = mip_load_bias,
          .anisotropyEnable = anisotropy_enable,
          .maxAnisotropy = max_anisotropy,
          .compareEnable = compare_enable,
          .compareOp = static_cast<VkCompareOp>(compare_op),
          .minLod = min_load,
          .maxLod = max_load,
          .borderColor = static_cast<VkBorderColor>(border_color),
          .unnormalizedCoordinates = unormalized_coordinates,
      };
    }
  };

  //== Constructors ==//
public:
  Sampler(SamplerRAII&& rval) : SamplerRAII(std::move(rval)) {}

  static auto create(DestroyerFromDevice manager,
                     const CreateInfo& create_infos) -> VulkanResult<Sampler> {
    VkSamplerCreateInfo vk_create_infos = create_infos;
    VkSampler result{};
    return MakeVulkanResult(vkCreateSampler(manager.device, &vk_create_infos,
                                            manager.palloc, &result))
        .replace_ok(Sampler{{result, manager}});
  }
};

} // namespace mjt::vk