#pragma once

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/device_manager.hpp"
#include "backend/vk/vk_utils.hpp"
#include "common.hpp"

namespace mjt::vk {

enum class ShaderModulCreateFlag {

};

class ShaderModuleRef : public HandleRef<VkShaderModule> {
public:
  ShaderModuleRef(HandleRef<VkShaderModule> val)
      : HandleRef<VkShaderModule>(val) {}
};

using ShaderModuleRAII = HandlerLock<VkShaderModule, DestroyerFromDevice>;
class ShaderModule : public ShaderModuleRAII {

public:
  using ShaderModuleRAII::ShaderModuleRAII;
  ShaderModule(ShaderModuleRAII&& rval) : ShaderModuleRAII(std::move(rval)) {}
  EXPLICIT_MOVE(ShaderModule);

  [[nodiscard]]
  static auto load_shader(DestroyerFromDevice manager,
                          std::span<const uint32_t> shader_code)
      -> VulkanResult<ShaderModule> {

    VkShaderModuleCreateInfo create_info{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext = nullptr,
        .flags = {}, // no use, reserved for future use.
        .codeSize = shader_code.size() * sizeof(uint32_t),
        .pCode = shader_code.data(),
    };

    VkShaderModule shader_mod;
    return MakeVulkanResult(vkCreateShaderModule(manager.device, &create_info,
                                                 manager.palloc, &shader_mod))
        .replace_ok(ShaderModule{shader_mod, manager});
  }
};

} // namespace mjt::vk