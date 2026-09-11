#pragma once

#include "common.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include <vma/vk_mem_alloc.h>

namespace mjt::vk {

/****************************************************************************************************************
Queue flags
 *****************************************************************************************************************/

///@brief reduce set of supported `VkQueueFlags` enumerations
enum class QueueFlag : uint32_t {
  Graphics = VK_QUEUE_GRAPHICS_BIT,
  Compute = VK_QUEUE_COMPUTE_BIT,
  Transfer = VK_QUEUE_TRANSFER_BIT,
};

using QueueFlags = EnumFlagsWrapper<VkQueueFlags, QueueFlag>;

struct QueueCapabilities {
  QueueFlags flags;
  bool present;
};

///@enum BeginCmdUsage
///@brief different vulkan command buffer usages that can be combined with the
/// struct BeginCmdUsage.
enum class BeginCmdUsage : uint32_t {
  OneTimeSubmit = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
  RenderPassContinue = VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT,
  SimultaneousUse = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,
};

///@struct BeginCmdUsage
///@brief Describe different command buffer usages using BeginCmdUsage
///@note See @ref EnumFlagsWrapper
using BeginCmdUsages =
    EnumFlagsWrapper<VkCommandBufferUsageFlags, BeginCmdUsage>;

/****************************************************************************************************************
Swapchain flags
*****************************************************************************************************************/

enum class Format {
  Undefined = VK_FORMAT_UNDEFINED,
  R4G4UnormPACK8 = VK_FORMAT_R4G4_UNORM_PACK8,
  R4G4B4A4UnormPACK16 = VK_FORMAT_R4G4B4A4_UNORM_PACK16,
  B4G4R4A4UnormPACK16 = VK_FORMAT_B4G4R4A4_UNORM_PACK16,
  R5G6B5UnormPACK16 = VK_FORMAT_R5G6B5_UNORM_PACK16,
  B5G6R5UnormPACK16 = VK_FORMAT_B5G6R5_UNORM_PACK16,
  R5G5B5A1UnormPACK16 = VK_FORMAT_R5G5B5A1_UNORM_PACK16,
  B5G5R5A1UnormPACK16 = VK_FORMAT_B5G5R5A1_UNORM_PACK16,
  A1R5G5B5UnormPACK16 = VK_FORMAT_A1R5G5B5_UNORM_PACK16,
  R8Unorm = VK_FORMAT_R8_UNORM,
  R8Snorm = VK_FORMAT_R8_SNORM,
  R8Uscaled = VK_FORMAT_R8_USCALED,
  R8Sscaled = VK_FORMAT_R8_SSCALED,
  R8Uint = VK_FORMAT_R8_UINT,
  R8Sint = VK_FORMAT_R8_SINT,
  R8Srgb = VK_FORMAT_R8_SRGB,
  R8G8Unorm = VK_FORMAT_R8G8_UNORM,
  R8G8Snorm = VK_FORMAT_R8G8_SNORM,
  R8G8Uscaled = VK_FORMAT_R8G8_USCALED,
  R8G8Sscaled = VK_FORMAT_R8G8_SSCALED,
  R8G8Uint = VK_FORMAT_R8G8_UINT,
  R8G8Sint = VK_FORMAT_R8G8_SINT,
  R8G8Srgb = VK_FORMAT_R8G8_SRGB,
  R8G8B8Unorm = VK_FORMAT_R8G8B8_UNORM,
  R8G8B8Snorm = VK_FORMAT_R8G8B8_SNORM,
  R8G8B8Uscaled = VK_FORMAT_R8G8B8_USCALED,
  R8G8B8Sscaled = VK_FORMAT_R8G8B8_SSCALED,
  R8G8B8Uint = VK_FORMAT_R8G8B8_UINT,
  R8G8B8Sint = VK_FORMAT_R8G8B8_SINT,
  R8G8B8Srgb = VK_FORMAT_R8G8B8_SRGB,
  B8G8R8Unorm = VK_FORMAT_B8G8R8_UNORM,
  B8G8R8Snorm = VK_FORMAT_B8G8R8_SNORM,
  B8G8R8Uscaled = VK_FORMAT_B8G8R8_USCALED,
  B8G8R8Sscaled = VK_FORMAT_B8G8R8_SSCALED,
  B8G8R8Uint = VK_FORMAT_B8G8R8_UINT,
  B8G8R8Sint = VK_FORMAT_B8G8R8_SINT,
  B8G8R8Srgb = VK_FORMAT_B8G8R8_SRGB,
  R8G8B8A8Unorm = VK_FORMAT_R8G8B8A8_UNORM,
  R8G8B8A8Snorm = VK_FORMAT_R8G8B8A8_SNORM,
  R8G8B8A8Uscaled = VK_FORMAT_R8G8B8A8_USCALED,
  R8G8B8A8Sscaled = VK_FORMAT_R8G8B8A8_SSCALED,
  R8G8B8A8Uint = VK_FORMAT_R8G8B8A8_UINT,
  R8G8B8A8Sint = VK_FORMAT_R8G8B8A8_SINT,
  R8G8B8A8Srgb = VK_FORMAT_R8G8B8A8_SRGB,
  B8G8R8A8Unorm = VK_FORMAT_B8G8R8A8_UNORM,
  B8G8R8A8Snorm = VK_FORMAT_B8G8R8A8_SNORM,
  B8G8R8A8Uscaled = VK_FORMAT_B8G8R8A8_USCALED,
  B8G8R8A8Sscaled = VK_FORMAT_B8G8R8A8_SSCALED,
  B8G8R8A8Uint = VK_FORMAT_B8G8R8A8_UINT,
  B8G8R8A8Sint = VK_FORMAT_B8G8R8A8_SINT,
  B8G8R8A8Srgb = VK_FORMAT_B8G8R8A8_SRGB,
  A8B8G8R8UnormPACK32 = VK_FORMAT_A8B8G8R8_UNORM_PACK32,
  A8B8G8R8SnormPACK32 = VK_FORMAT_A8B8G8R8_SNORM_PACK32,
  A8B8G8R8UscaledPACK32 = VK_FORMAT_A8B8G8R8_USCALED_PACK32,
  A8B8G8R8SscaledPACK32 = VK_FORMAT_A8B8G8R8_SSCALED_PACK32,
  A8B8G8R8UintPACK32 = VK_FORMAT_A8B8G8R8_UINT_PACK32,
  A8B8G8R8SintPACK32 = VK_FORMAT_A8B8G8R8_SINT_PACK32,
  A8B8G8R8SrgbPACK32 = VK_FORMAT_A8B8G8R8_SRGB_PACK32,
  A2R10G10B10UnormPACK32 = VK_FORMAT_A2R10G10B10_UNORM_PACK32,
  A2R10G10B10SnormPACK32 = VK_FORMAT_A2R10G10B10_SNORM_PACK32,
  A2R10G10B10UscaledPACK32 = VK_FORMAT_A2R10G10B10_USCALED_PACK32,
  A2R10G10B10SscaledPACK32 = VK_FORMAT_A2R10G10B10_SSCALED_PACK32,
  A2R10G10B10UintPACK32 = VK_FORMAT_A2R10G10B10_UINT_PACK32,
  A2R10G10B10SintPACK32 = VK_FORMAT_A2R10G10B10_SINT_PACK32,
  A2B10G10R10UnormPACK32 = VK_FORMAT_A2B10G10R10_UNORM_PACK32,
  A2B10G10R10SnormPACK32 = VK_FORMAT_A2B10G10R10_SNORM_PACK32,
  A2B10G10R10UscaledPACK32 = VK_FORMAT_A2B10G10R10_USCALED_PACK32,
  A2B10G10R10SscaledPACK32 = VK_FORMAT_A2B10G10R10_SSCALED_PACK32,
  A2B10G10R10UintPACK32 = VK_FORMAT_A2B10G10R10_UINT_PACK32,
  A2B10G10R10SintPACK32 = VK_FORMAT_A2B10G10R10_SINT_PACK32,
  R16Unorm = VK_FORMAT_R16_UNORM,
  R16Snorm = VK_FORMAT_R16_SNORM,
  R16Uscaled = VK_FORMAT_R16_USCALED,
  R16Sscaled = VK_FORMAT_R16_SSCALED,
  R16Uint = VK_FORMAT_R16_UINT,
  R16Sint = VK_FORMAT_R16_SINT,
  R16Sfloat = VK_FORMAT_R16_SFLOAT,
  R16G16Unorm = VK_FORMAT_R16G16_UNORM,
  R16G16Snorm = VK_FORMAT_R16G16_SNORM,
  R16G16Uscaled = VK_FORMAT_R16G16_USCALED,
  R16G16Sscaled = VK_FORMAT_R16G16_SSCALED,
  R16G16Uint = VK_FORMAT_R16G16_UINT,
  R16G16Sint = VK_FORMAT_R16G16_SINT,
  R16G16Sfloat = VK_FORMAT_R16G16_SFLOAT,
  R16G16B16Unorm = VK_FORMAT_R16G16B16_UNORM,
  R16G16B16Snorm = VK_FORMAT_R16G16B16_SNORM,
  R16G16B16Uscaled = VK_FORMAT_R16G16B16_USCALED,
  R16G16B16Sscaled = VK_FORMAT_R16G16B16_SSCALED,
  R16G16B16Uint = VK_FORMAT_R16G16B16_UINT,
  R16G16B16Sint = VK_FORMAT_R16G16B16_SINT,
  R16G16B16Sfloat = VK_FORMAT_R16G16B16_SFLOAT,
  R16G16B16A16Unorm = VK_FORMAT_R16G16B16A16_UNORM,
  R16G16B16A16Snorm = VK_FORMAT_R16G16B16A16_SNORM,
  R16G16B16A16Uscaled = VK_FORMAT_R16G16B16A16_USCALED,
  R16G16B16A16Sscaled = VK_FORMAT_R16G16B16A16_SSCALED,
  R16G16B16A16Uint = VK_FORMAT_R16G16B16A16_UINT,
  R16G16B16A16Sint = VK_FORMAT_R16G16B16A16_SINT,
  R16G16B16A16Sfloat = VK_FORMAT_R16G16B16A16_SFLOAT,
  R32Uint = VK_FORMAT_R32_UINT,
  R32Sint = VK_FORMAT_R32_SINT,
  R32Sfloat = VK_FORMAT_R32_SFLOAT,
  R32G32Uint = VK_FORMAT_R32G32_UINT,
  R32G32Sint = VK_FORMAT_R32G32_SINT,
  R32G32Sfloat = VK_FORMAT_R32G32_SFLOAT,
  R32G32B32Uint = VK_FORMAT_R32G32B32_UINT,
  R32G32B32Sint = VK_FORMAT_R32G32B32_SINT,
  R32G32B32Sfloat = VK_FORMAT_R32G32B32_SFLOAT,
  R32G32B32A32Uint = VK_FORMAT_R32G32B32A32_UINT,
  R32G32B32A32Sint = VK_FORMAT_R32G32B32A32_SINT,
  R32G32B32A32Sfloat = VK_FORMAT_R32G32B32A32_SFLOAT,
  R64Uint = VK_FORMAT_R64_UINT,
  R64Sint = VK_FORMAT_R64_SINT,
  R64Sfloat = VK_FORMAT_R64_SFLOAT,
  R64G64Uint = VK_FORMAT_R64G64_UINT,
  R64G64Sint = VK_FORMAT_R64G64_SINT,
  R64G64Sfloat = VK_FORMAT_R64G64_SFLOAT,
  R64G64B64Uint = VK_FORMAT_R64G64B64_UINT,
  R64G64B64Sint = VK_FORMAT_R64G64B64_SINT,
  R64G64B64Sfloat = VK_FORMAT_R64G64B64_SFLOAT,
  R64G64B64A64Uint = VK_FORMAT_R64G64B64A64_UINT,
  R64G64B64A64Sint = VK_FORMAT_R64G64B64A64_SINT,
  R64G64B64A64Sfloat = VK_FORMAT_R64G64B64A64_SFLOAT,
  B10G11R11UfloatPACK32 = VK_FORMAT_B10G11R11_UFLOAT_PACK32,
  E5B9G9R9UfloatPACK32 = VK_FORMAT_E5B9G9R9_UFLOAT_PACK32,
  D16Unorm = VK_FORMAT_D16_UNORM,
  X8D24UnormPACK32 = VK_FORMAT_X8_D24_UNORM_PACK32,
  D32Sfloat = VK_FORMAT_D32_SFLOAT,
  S8Uint = VK_FORMAT_S8_UINT,
  D16UnormS8Uint = VK_FORMAT_D16_UNORM_S8_UINT,
  D24UnormS8Uint = VK_FORMAT_D24_UNORM_S8_UINT,
  D32SfloatS8Uint = VK_FORMAT_D32_SFLOAT_S8_UINT,
  BC1RgbUnormBlock = VK_FORMAT_BC1_RGB_UNORM_BLOCK,
  BC1RgbSrgbBlock = VK_FORMAT_BC1_RGB_SRGB_BLOCK,
  BC1RgbaUnormBlock = VK_FORMAT_BC1_RGBA_UNORM_BLOCK,
  BC1RgbaSrgbBlock = VK_FORMAT_BC1_RGBA_SRGB_BLOCK,
  BC2UnormBlock = VK_FORMAT_BC2_UNORM_BLOCK,
  BC2SrgbBlock = VK_FORMAT_BC2_SRGB_BLOCK,
  BC3UnormBlock = VK_FORMAT_BC3_UNORM_BLOCK,
  BC3SrgbBlock = VK_FORMAT_BC3_SRGB_BLOCK,
  BC4UnormBlock = VK_FORMAT_BC4_UNORM_BLOCK,
  BC4SnormBlock = VK_FORMAT_BC4_SNORM_BLOCK,
  BC5UnormBlock = VK_FORMAT_BC5_UNORM_BLOCK,
  BC5SnormBlock = VK_FORMAT_BC5_SNORM_BLOCK,
  BC6HUfloatBlock = VK_FORMAT_BC6H_UFLOAT_BLOCK,
  BC6HSfloatBlock = VK_FORMAT_BC6H_SFLOAT_BLOCK,
  BC7UnormBlock = VK_FORMAT_BC7_UNORM_BLOCK,
  BC7SrgbBlock = VK_FORMAT_BC7_SRGB_BLOCK,
  ETC2R8G8B8UnormBlock = VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK,
  ETC2R8G8B8SrgbBlock = VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK,
  ETC2R8G8B8A1UnormBlock = VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK,
  ETC2R8G8B8A1SrgbBlock = VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK,
  ETC2R8G8B8A8UnormBlock = VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK,
  ETC2R8G8B8A8SrgbBlock = VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK,
  EacR11UnormBlock = VK_FORMAT_EAC_R11_UNORM_BLOCK,
  EacR11SnormBlock = VK_FORMAT_EAC_R11_SNORM_BLOCK,
  EacR11G11UnormBlock = VK_FORMAT_EAC_R11G11_UNORM_BLOCK,
  EacR11G11SnormBlock = VK_FORMAT_EAC_R11G11_SNORM_BLOCK,
  Astc4x4UnormBlock = VK_FORMAT_ASTC_4x4_UNORM_BLOCK,
  Astc4x4SrgbBlock = VK_FORMAT_ASTC_4x4_SRGB_BLOCK,
  Astc5x4UnormBlock = VK_FORMAT_ASTC_5x4_UNORM_BLOCK,
  Astc5x4SrgbBlock = VK_FORMAT_ASTC_5x4_SRGB_BLOCK,
  Astc5x5UnormBlock = VK_FORMAT_ASTC_5x5_UNORM_BLOCK,
  Astc5x5SrgbBlock = VK_FORMAT_ASTC_5x5_SRGB_BLOCK,
  Astc6x5UnormBlock = VK_FORMAT_ASTC_6x5_UNORM_BLOCK,
  Astc6x5SrgbBlock = VK_FORMAT_ASTC_6x5_SRGB_BLOCK,
  Astc6x6UnormBlock = VK_FORMAT_ASTC_6x6_UNORM_BLOCK,
  Astc6x6SrgbBlock = VK_FORMAT_ASTC_6x6_SRGB_BLOCK,
  Astc8x5UnormBlock = VK_FORMAT_ASTC_8x5_UNORM_BLOCK,
  Astc8x5SrgbBlock = VK_FORMAT_ASTC_8x5_SRGB_BLOCK,
  Astc8x6UnormBlock = VK_FORMAT_ASTC_8x6_UNORM_BLOCK,
  Astc8x6SrgbBlock = VK_FORMAT_ASTC_8x6_SRGB_BLOCK,
  Astc8x8UnormBlock = VK_FORMAT_ASTC_8x8_UNORM_BLOCK,
  Astc8x8SrgbBlock = VK_FORMAT_ASTC_8x8_SRGB_BLOCK,
  Astc10x5UnormBlock = VK_FORMAT_ASTC_10x5_UNORM_BLOCK,
  Astc10x5SrgbBlock = VK_FORMAT_ASTC_10x5_SRGB_BLOCK,
  Astc10x6UnormBlock = VK_FORMAT_ASTC_10x6_UNORM_BLOCK,
  Astc10x6SrgbBlock = VK_FORMAT_ASTC_10x6_SRGB_BLOCK,
  Astc10x8UnormBlock = VK_FORMAT_ASTC_10x8_UNORM_BLOCK,
  Astc10x8SrgbBlock = VK_FORMAT_ASTC_10x8_SRGB_BLOCK,
  Astc10x10UnormBlock = VK_FORMAT_ASTC_10x10_UNORM_BLOCK,
  Astc10x10SrgbBlock = VK_FORMAT_ASTC_10x10_SRGB_BLOCK,
  Astc12x10UnormBlock = VK_FORMAT_ASTC_12x10_UNORM_BLOCK,
  Astc12x10SrgbBlock = VK_FORMAT_ASTC_12x10_SRGB_BLOCK,
  Astc12x12UnormBlock = VK_FORMAT_ASTC_12x12_UNORM_BLOCK,
  Astc12x12SrgbBlock = VK_FORMAT_ASTC_12x12_SRGB_BLOCK,
  // Provided by VK_VERSION_1_1
  G8B8G8R8422Unorm = VK_FORMAT_G8B8G8R8_422_UNORM,
  // Provided by VK_VERSION_1_1
  B8G8R8G8422Unorm = VK_FORMAT_B8G8R8G8_422_UNORM,
  // Provided by VK_VERSION_1_1
  G8B8R83PLANE420Unorm = VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM,
  // Provided by VK_VERSION_1_1
  G8B8R82PLANE420Unorm = VK_FORMAT_G8_B8R8_2PLANE_420_UNORM,
  // Provided by VK_VERSION_1_1
  G8B8R83PLANE422Unorm = VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM,
  // Provided by VK_VERSION_1_1
  G8B8R82PLANE422Unorm = VK_FORMAT_G8_B8R8_2PLANE_422_UNORM,
  // Provided by VK_VERSION_1_1
  G8B8R83PLANE444Unorm = VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM,
  // Provided by VK_VERSION_1_1
  R10X6UnormPACK16 = VK_FORMAT_R10X6_UNORM_PACK16,
  // Provided by VK_VERSION_1_1
  R10X6G10X6Unorm2PACK16 = VK_FORMAT_R10X6G10X6_UNORM_2PACK16,
  // Provided by VK_VERSION_1_1
  R10X6G10X6B10X6A10X6Unorm4PACK16 =
      VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6G10X6R10X6422Unorm4PACK16 =
      VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  B10X6G10X6R10X6G10X6422Unorm4PACK16 =
      VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6R10X63PLANE420Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6R10X62PLANE420Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6R10X63PLANE422Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6R10X62PLANE422Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G10X6B10X6R10X63PLANE444Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  R12X4UnormPACK16 = VK_FORMAT_R12X4_UNORM_PACK16,
  // Provided by VK_VERSION_1_1
  R12X4G12X4Unorm2PACK16 = VK_FORMAT_R12X4G12X4_UNORM_2PACK16,
  // Provided by VK_VERSION_1_1
  R12X4G12X4B12X4A12X4Unorm4PACK16 =
      VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4G12X4R12X4422Unorm4PACK16 =
      VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  B12X4G12X4R12X4G12X4422Unorm4PACK16 =
      VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4R12X43PLANE420Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4R12X42PLANE420Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4R12X43PLANE422Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4R12X42PLANE422Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G12X4B12X4R12X43PLANE444Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16,
  // Provided by VK_VERSION_1_1
  G16B16G16R16422Unorm = VK_FORMAT_G16B16G16R16_422_UNORM,
  // Provided by VK_VERSION_1_1
  B16G16R16G16422Unorm = VK_FORMAT_B16G16R16G16_422_UNORM,
  // Provided by VK_VERSION_1_1
  G16B16R163PLANE420Unorm = VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM,
  // Provided by VK_VERSION_1_1
  G16B16R162PLANE420Unorm = VK_FORMAT_G16_B16R16_2PLANE_420_UNORM,
  // Provided by VK_VERSION_1_1
  G16B16R163PLANE422Unorm = VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM,
  // Provided by VK_VERSION_1_1
  G16B16R162PLANE422Unorm = VK_FORMAT_G16_B16R16_2PLANE_422_UNORM,
  // Provided by VK_VERSION_1_1
  G16B16R163PLANE444Unorm = VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM,
  // Provided by VK_VERSION_1_3
  G8B8R82PLANE444Unorm = VK_FORMAT_G8_B8R8_2PLANE_444_UNORM,
  // Provided by VK_VERSION_1_3
  G10X6B10X6R10X62PLANE444Unorm3PACK16 =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16,
  // Provided by VK_VERSION_1_3
  G12X4B12X4R12X42PLANE444Unorm3PACK16 =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16,
  // Provided by VK_VERSION_1_3
  G16B16R162PLANE444Unorm = VK_FORMAT_G16_B16R16_2PLANE_444_UNORM,
  // Provided by VK_VERSION_1_3
  A4R4G4B4UnormPACK16 = VK_FORMAT_A4R4G4B4_UNORM_PACK16,
  // Provided by VK_VERSION_1_3
  A4B4G4R4UnormPACK16 = VK_FORMAT_A4B4G4R4_UNORM_PACK16,
  // Provided by VK_VERSION_1_3
  Astc4x4SfloatBlock = VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc5x4SfloatBlock = VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc5x5SfloatBlock = VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc6x5SfloatBlock = VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc6x6SfloatBlock = VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc8x5SfloatBlock = VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc8x6SfloatBlock = VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc8x8SfloatBlock = VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc10x5SfloatBlock = VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc10x6SfloatBlock = VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc10x8SfloatBlock = VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc10x10SfloatBlock = VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc12x10SfloatBlock = VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_3
  Astc12x12SfloatBlock = VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK,
  // Provided by VK_VERSION_1_4
  A1B5G5R5UnormPACK16 = VK_FORMAT_A1B5G5R5_UNORM_PACK16,
  // Provided by VK_VERSION_1_4
  A8Unorm = VK_FORMAT_A8_UNORM,
  // Provided by VK_IMG_format_pvrtc
  PVRTC12BPPUnormBlockImg = VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC14BPPUnormBlockImg = VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC22BPPUnormBlockImg = VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC24BPPUnormBlockImg = VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC12BPPSrgbBlockImg = VK_FORMAT_PVRTC1_2BPP_SRGB_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC14BPPSrgbBlockImg = VK_FORMAT_PVRTC1_4BPP_SRGB_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC22BPPSrgbBlockImg = VK_FORMAT_PVRTC2_2BPP_SRGB_BLOCK_IMG,
  // Provided by VK_IMG_format_pvrtc
  PVRTC24BPPSrgbBlockImg = VK_FORMAT_PVRTC2_4BPP_SRGB_BLOCK_IMG,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc3x3x3UnormBlockExt = VK_FORMAT_ASTC_3x3x3_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc3x3x3SrgbBlockExt = VK_FORMAT_ASTC_3x3x3_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc3x3x3SfloatBlockExt = VK_FORMAT_ASTC_3x3x3_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x3x3UnormBlockExt = VK_FORMAT_ASTC_4x3x3_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x3x3SrgbBlockExt = VK_FORMAT_ASTC_4x3x3_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x3x3SfloatBlockExt = VK_FORMAT_ASTC_4x3x3_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x3UnormBlockExt = VK_FORMAT_ASTC_4x4x3_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x3SrgbBlockExt = VK_FORMAT_ASTC_4x4x3_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x3SfloatBlockExt = VK_FORMAT_ASTC_4x4x3_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x4UnormBlockExt = VK_FORMAT_ASTC_4x4x4_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x4SrgbBlockExt = VK_FORMAT_ASTC_4x4x4_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc4x4x4SfloatBlockExt = VK_FORMAT_ASTC_4x4x4_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x4x4UnormBlockExt = VK_FORMAT_ASTC_5x4x4_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x4x4SrgbBlockExt = VK_FORMAT_ASTC_5x4x4_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x4x4SfloatBlockExt = VK_FORMAT_ASTC_5x4x4_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x4UnormBlockExt = VK_FORMAT_ASTC_5x5x4_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x4SrgbBlockExt = VK_FORMAT_ASTC_5x5x4_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x4SfloatBlockExt = VK_FORMAT_ASTC_5x5x4_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x5UnormBlockExt = VK_FORMAT_ASTC_5x5x5_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x5SrgbBlockExt = VK_FORMAT_ASTC_5x5x5_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc5x5x5SfloatBlockExt = VK_FORMAT_ASTC_5x5x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x5x5UnormBlockExt = VK_FORMAT_ASTC_6x5x5_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x5x5SrgbBlockExt = VK_FORMAT_ASTC_6x5x5_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x5x5SfloatBlockExt = VK_FORMAT_ASTC_6x5x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x5UnormBlockExt = VK_FORMAT_ASTC_6x6x5_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x5SrgbBlockExt = VK_FORMAT_ASTC_6x6x5_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x5SfloatBlockExt = VK_FORMAT_ASTC_6x6x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x6UnormBlockExt = VK_FORMAT_ASTC_6x6x6_UNORM_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x6SrgbBlockExt = VK_FORMAT_ASTC_6x6x6_SRGB_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_3d
  Astc6x6x6SfloatBlockExt = VK_FORMAT_ASTC_6x6x6_SFLOAT_BLOCK_EXT,
  // Provided by VK_ARM_tensors
  R8BoolArm = VK_FORMAT_R8_BOOL_ARM,
  // Provided by VK_KHR_shader_bfloat16 with VK_ARM_tensors
  R16SfloatFpencodingBFLOAT16Arm = VK_FORMAT_R16_SFLOAT_FPENCODING_BFLOAT16_ARM,
  // Provided by VK_EXT_shader_float8 with VK_ARM_tensors
  R8SfloatFpencodingFLOAT8E4M3Arm =
      VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E4M3_ARM,
  // Provided by VK_EXT_shader_float8 with VK_ARM_tensors
  R8SfloatFpencodingFLOAT8E5M2Arm =
      VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E5M2_ARM,
  // Provided by VK_NV_optical_flow
  R16G16SFIXED5Nv = VK_FORMAT_R16G16_SFIXED5_NV,
  // Provided by VK_ARM_format_pack
  R10X6UintPACK16Arm = VK_FORMAT_R10X6_UINT_PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R10X6G10X6Uint2PACK16Arm = VK_FORMAT_R10X6G10X6_UINT_2PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R10X6G10X6B10X6A10X6Uint4PACK16Arm =
      VK_FORMAT_R10X6G10X6B10X6A10X6_UINT_4PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R12X4UintPACK16Arm = VK_FORMAT_R12X4_UINT_PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R12X4G12X4Uint2PACK16Arm = VK_FORMAT_R12X4G12X4_UINT_2PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R12X4G12X4B12X4A12X4Uint4PACK16Arm =
      VK_FORMAT_R12X4G12X4B12X4A12X4_UINT_4PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2UintPACK16Arm = VK_FORMAT_R14X2_UINT_PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2G14X2Uint2PACK16Arm = VK_FORMAT_R14X2G14X2_UINT_2PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2G14X2B14X2A14X2Uint4PACK16Arm =
      VK_FORMAT_R14X2G14X2B14X2A14X2_UINT_4PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2UnormPACK16Arm = VK_FORMAT_R14X2_UNORM_PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2G14X2Unorm2PACK16Arm = VK_FORMAT_R14X2G14X2_UNORM_2PACK16_ARM,
  // Provided by VK_ARM_format_pack
  R14X2G14X2B14X2A14X2Unorm4PACK16Arm =
      VK_FORMAT_R14X2G14X2B14X2A14X2_UNORM_4PACK16_ARM,
  // Provided by VK_ARM_format_pack
  G14X2B14X2R14X22PLANE420Unorm3PACK16Arm =
      VK_FORMAT_G14X2_B14X2R14X2_2PLANE_420_UNORM_3PACK16_ARM,
  // Provided by VK_ARM_format_pack
  G14X2B14X2R14X22PLANE422Unorm3PACK16Arm =
      VK_FORMAT_G14X2_B14X2R14X2_2PLANE_422_UNORM_3PACK16_ARM,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc4x4SfloatBlockExt = VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc5x4SfloatBlockExt = VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc5x5SfloatBlockExt = VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc6x5SfloatBlockExt = VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc6x6SfloatBlockExt = VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc8x5SfloatBlockExt = VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc8x6SfloatBlockExt = VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc8x8SfloatBlockExt = VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc10x5SfloatBlockExt = VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc10x6SfloatBlockExt = VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc10x8SfloatBlockExt = VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc10x10SfloatBlockExt = VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc12x10SfloatBlockExt = VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK_EXT,
  // Provided by VK_EXT_texture_compression_astc_hdr
  Astc12x12SfloatBlockExt = VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK_EXT,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8G8R8422UnormKhr = VK_FORMAT_G8B8G8R8_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  B8G8R8G8422UnormKhr = VK_FORMAT_B8G8R8G8_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8R83PLANE420UnormKhr = VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8R82PLANE420UnormKhr = VK_FORMAT_G8_B8R8_2PLANE_420_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8R83PLANE422UnormKhr = VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8R82PLANE422UnormKhr = VK_FORMAT_G8_B8R8_2PLANE_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G8B8R83PLANE444UnormKhr = VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R10X6UnormPACK16Khr = VK_FORMAT_R10X6_UNORM_PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R10X6G10X6Unorm2PACK16Khr = VK_FORMAT_R10X6G10X6_UNORM_2PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R10X6G10X6B10X6A10X6Unorm4PACK16Khr =
      VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6G10X6R10X6422Unorm4PACK16Khr =
      VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  B10X6G10X6R10X6G10X6422Unorm4PACK16Khr =
      VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6R10X63PLANE420Unorm3PACK16Khr =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6R10X62PLANE420Unorm3PACK16Khr =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6R10X63PLANE422Unorm3PACK16Khr =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6R10X62PLANE422Unorm3PACK16Khr =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G10X6B10X6R10X63PLANE444Unorm3PACK16Khr =
      VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R12X4UnormPACK16Khr = VK_FORMAT_R12X4_UNORM_PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R12X4G12X4Unorm2PACK16Khr = VK_FORMAT_R12X4G12X4_UNORM_2PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  R12X4G12X4B12X4A12X4Unorm4PACK16Khr =
      VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4G12X4R12X4422Unorm4PACK16Khr =
      VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  B12X4G12X4R12X4G12X4422Unorm4PACK16Khr =
      VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4R12X43PLANE420Unorm3PACK16Khr =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4R12X42PLANE420Unorm3PACK16Khr =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4R12X43PLANE422Unorm3PACK16Khr =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4R12X42PLANE422Unorm3PACK16Khr =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G12X4B12X4R12X43PLANE444Unorm3PACK16Khr =
      VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16G16R16422UnormKhr = VK_FORMAT_G16B16G16R16_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  B16G16R16G16422UnormKhr = VK_FORMAT_B16G16R16G16_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16R163PLANE420UnormKhr = VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16R162PLANE420UnormKhr = VK_FORMAT_G16_B16R16_2PLANE_420_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16R163PLANE422UnormKhr = VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16R162PLANE422UnormKhr = VK_FORMAT_G16_B16R16_2PLANE_422_UNORM_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  G16B16R163PLANE444UnormKhr = VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM_KHR,
  // Provided by VK_EXT_ycbcr_2plane_444_formats
  G8B8R82PLANE444UnormExt = VK_FORMAT_G8_B8R8_2PLANE_444_UNORM_EXT,
  // Provided by VK_EXT_ycbcr_2plane_444_formats
  G10X6B10X6R10X62PLANE444Unorm3PACK16Ext =
      VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT,
  // Provided by VK_EXT_ycbcr_2plane_444_formats
  G12X4B12X4R12X42PLANE444Unorm3PACK16Ext =
      VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT,
  // Provided by VK_EXT_ycbcr_2plane_444_formats
  G16B16R162PLANE444UnormExt = VK_FORMAT_G16_B16R16_2PLANE_444_UNORM_EXT,
  // Provided by VK_EXT_4444_formats
  A4R4G4B4UnormPACK16Ext = VK_FORMAT_A4R4G4B4_UNORM_PACK16_EXT,
  // Provided by VK_EXT_4444_formats
  A4B4G4R4UnormPACK16Ext = VK_FORMAT_A4B4G4R4_UNORM_PACK16_EXT,
  // Provided by VK_NV_optical_flow VK_FORMAT_R16G16_S10_5_NV is a legacy alias
  R16G16S105Nv = VK_FORMAT_R16G16_S10_5_NV,
  // Provided by VK_KHR_maintenance5
  A1B5G5R5UnormPACK16Khr = VK_FORMAT_A1B5G5R5_UNORM_PACK16_KHR,
  // Provided by VK_KHR_maintenance5
  A8UnormKhr = VK_FORMAT_A8_UNORM_KHR,
};

enum class ColorSpace {
  SrgbNonlinearKhr = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
  // Provided by VK_EXT_swapchain_colorspace
  DisplayP3NonlinearExt = VK_COLOR_SPACE_DISPLAY_P3_NONLINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  ExtendedSrgbLinearExt = VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  DisplayP3LinearExt = VK_COLOR_SPACE_DISPLAY_P3_LINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  DciP3NonlinearExt = VK_COLOR_SPACE_DCI_P3_NONLINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  BT709LinearExt = VK_COLOR_SPACE_BT709_LINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  BT709NonlinearExt = VK_COLOR_SPACE_BT709_NONLINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  BT2020LinearExt = VK_COLOR_SPACE_BT2020_LINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  HDR10ST2084Ext = VK_COLOR_SPACE_HDR10_ST2084_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  // VK_COLOR_SPACE_DOLBYVISION_EXT is legacy, but no reason was given in the
  // API XML
  DolbyvisionExt = VK_COLOR_SPACE_DOLBYVISION_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  HDR10HlgExt = VK_COLOR_SPACE_HDR10_HLG_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  AdobergbLinearExt = VK_COLOR_SPACE_ADOBERGB_LINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  AdobergbNonlinearExt = VK_COLOR_SPACE_ADOBERGB_NONLINEAR_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  PassThroughExt = VK_COLOR_SPACE_PASS_THROUGH_EXT,
  // Provided by VK_EXT_swapchain_colorspace
  ExtendedSrgbNonlinearExt = VK_COLOR_SPACE_EXTENDED_SRGB_NONLINEAR_EXT,
  // Provided by VK_AMD_display_native_hdr
  DisplayNativeAmd = VK_COLOR_SPACE_DISPLAY_NATIVE_AMD,
  // VK_COLORSPACE_SRGB_NONLINEAR_KHR is a legacy alias
  RgbNonlinearKhr = VK_COLORSPACE_SRGB_NONLINEAR_KHR,
  // Provided by VK_EXT_swapchain_colorspace
  // VK_COLOR_SPACE_DCI_P3_LINEAR_EXT is a legacy alias
  DciP3LinearExt = VK_COLOR_SPACE_DCI_P3_LINEAR_EXT,
};

enum class PresentMode {
  Immediate = VK_PRESENT_MODE_IMMEDIATE_KHR,
  Mailbox = VK_PRESENT_MODE_MAILBOX_KHR,
  Fifo = VK_PRESENT_MODE_FIFO_KHR,
  FifoRelaxed = VK_PRESENT_MODE_FIFO_RELAXED_KHR,
  // Provided by VK_KHR_shared_presentable_image
  SharedDemandRefresh = VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR,
  // Provided by VK_KHR_shared_presentable_image
  SharedContinuousRefresh = VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR,
  // Provided by VK_KHR_present_mode_fifo_latest_ready
  FifoLatestReady = VK_PRESENT_MODE_FIFO_LATEST_READY_KHR,
  // Provided by VK_EXT_present_mode_fifo_latest_ready
  FifoLatestReadyExt = VK_PRESENT_MODE_FIFO_LATEST_READY_EXT,

};

enum class SwapchainCreateFlag {
  // Provided by VK_VERSION_1_1 with VK_KHR_swapchain, VK_KHR_device_group with
  // VK_KHR_swapchain
  SplitInstanceBindRegionsKhr =
      VK_SWAPCHAIN_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR,
  // Provided by VK_VERSION_1_1 with VK_KHR_swapchain
  ProtectedKhr = VK_SWAPCHAIN_CREATE_PROTECTED_BIT_KHR,
  // Provided by VK_KHR_swapchain_mutable_format
  MutableFormatKhr = VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR,
  // Provided by VK_EXT_present_timing
  PresentTimingExt = VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT,
  // Provided by VK_KHR_present_id2
  PresentId2Khr = VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR,
  // Provided by VK_KHR_present_wait2
  PresentWait2Khr = VK_SWAPCHAIN_CREATE_PRESENT_WAIT_2_BIT_KHR,
  // Provided by VK_KHR_swapchain_maintenance1
  DeferredMemoryAllocationKhr =
      VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR,
  // Provided by VK_EXT_multisampled_render_to_swapchain
  MultisampledRenderToSingleSampledExt =
      VK_SWAPCHAIN_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT,
  // Provided by VK_EXT_swapchain_maintenance1
  DeferredMemoryAllocationExt =
      VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_EXT,
};

using SwapchainCreateFlags =
    EnumFlagsWrapper<VkSwapchainCreateFlagsKHR, SwapchainCreateFlag>;

enum class SurfaceTransformFlag {
  Identity = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
  Rotate90 = VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR,
  Rotate180 = VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR,
  Rotate270 = VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR,
  HorizontalMirror = VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR,
  HorizontalMirrorRotate90 =
      VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR,
  HorizontalMirrorRotate180 =
      VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR,
  HorizontalMirrorRotate270 =
      VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR,
  Inherit = VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR,
};

using SurfaceTransformFlags =
    EnumFlagsWrapper<VkSurfaceTransformFlagsKHR, SurfaceTransformFlag>;

enum class CompositeAlphaFlag {
  Opaque = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
  PreMultiplied = VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
  PostMultiplied = VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
  Inherit = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,

};

using CompositeAlphaFlags =
    EnumFlagsWrapper<VkCompositeAlphaFlagsKHR, CompositeAlphaFlag>;

/****************************************************************************************************************
Cmd flags
*****************************************************************************************************************/

///@enum CmdPoolCreateFlag
///@brief CmdPool creation flags
enum class CmdPoolCreateFlag : uint32_t {
  ///@brief specifies that command buffers allocated from the pool will be
  /// short-lived, meaning that they will be reset or freed in a relatively
  /// short
  /// timeframe. This flag may be used by the implementation to control memory
  /// allocation behavior within the pool
  Transient = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
  ///@brief allows any command buffer allocated from a pool to be individually
  /// reset to the initial state; either by calling vkResetCommandBuffer, or via
  /// the implicit reset when calling vkBeginCommandBuffer. If this flag is not
  /// set on a pool, then vkResetCommandBuffer must not be called for any
  /// command
  /// buffer allocated from that pool.
  ResetCommandBuffer = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
  ///@brief specifies that command buffers allocated from the pool are protected
  /// command buffers.
  Protected = VK_COMMAND_POOL_CREATE_PROTECTED_BIT,
};

///@struct CmdPoolCreateFlags
///= EnumFlagsWrapper<VkCommandPoolCreateFlags, CmdPoolCreateFlag>
///@brief A wrapper for supported VkCommandPoolCreateFlags
using CmdPoolCreateFlags =
    EnumFlagsWrapper<VkCommandPoolCreateFlags, CmdPoolCreateFlag>;

enum class DependencyFlag {
  ByRegion = VK_DEPENDENCY_BY_REGION_BIT,
  DeviceGroup = VK_DEPENDENCY_DEVICE_GROUP_BIT,
  ViewLocal = VK_DEPENDENCY_VIEW_LOCAL_BIT,
  FeedbackLoopExt = VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT,
  QueueFamilyOwnershipTransferUseAllStagesKhr =
      VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR,
  AsymmetricEventKhr = VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR,
  ViewLocalKhr = VK_DEPENDENCY_VIEW_LOCAL_BIT_KHR,
  DeviceGroupKhr = VK_DEPENDENCY_DEVICE_GROUP_BIT_KHR,
};

///@struct DependencyFlags
///= EnumFlagsWrapper<VkDependencyFlags, DependencyFlag>
///@brief A wrapper for supported VkDependencyFlags
using DependencyFlags = EnumFlagsWrapper<VkDependencyFlags, DependencyFlag>;

/****************************************************************************************************************
Memory flags
*****************************************************************************************************************/

enum class AllocatorCreateFlag {
  /** \brief Allocator and all objects created from it will not be synchronized
  internally, so you must guarantee they are used from only one thread at a time
  or synchronized externally by you.

  Using this flag may increase performance because internal mutexes are not
  used.
  */
  ExternallySynchronized = VMA_ALLOCATOR_CREATE_EXTERNALLY_SYNCHRONIZED_BIT,
  /** \brief Enables usage of VK_KHR_dedicated_allocation extension.

  The flag works only if VmaAllocatorCreateInfo::vulkanApiVersion `==
  VK_API_VERSION_1_0`. When it is `VK_API_VERSION_1_1`, the flag is ignored
  because the extension has been promoted to Vulkan 1.1.

  Using this extension will automatically allocate dedicated blocks of memory
  for some buffers and images instead of suballocating place for them out of
  bigger memory blocks (as if you explicitly used
  #VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT flag) when it is recommended by
  the driver. It may improve performance on some GPUs.

  You may set this flag only if you found out that following device extensions
  are supported, you enabled them while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device, and you want them to be used internally by
  this library:

  - VK_KHR_get_memory_requirements2 (device extension)
  - VK_KHR_dedicated_allocation (device extension)

  When this flag is set, you can experience following warnings reported by
  Vulkan validation layer. You can ignore them.

  > vkBindBufferMemory(): Binding memory to buffer 0x2d but
  vkGetBufferMemoryRequirements() has not been called on that buffer.
  */
  KhrDedicatedAllocation = VMA_ALLOCATOR_CREATE_KHR_DEDICATED_ALLOCATION_BIT,
  /**
  Enables usage of VK_KHR_bind_memory2 extension.

  The flag works only if VmaAllocatorCreateInfo::vulkanApiVersion `==
  VK_API_VERSION_1_0`. When it is `VK_API_VERSION_1_1`, the flag is ignored
  because the extension has been promoted to Vulkan 1.1.

  You may set this flag only if you found out that this device extension is
  supported, you enabled it while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device, and you want it to be used internally by this
  library.

  The extension provides functions `vkBindBufferMemory2KHR` and
  `vkBindImageMemory2KHR`, which allow to pass a chain of `pNext` structures
  while binding. This flag is required if you use `pNext` parameter in
  vmaBindBufferMemory2() or vmaBindImageMemory2().
  */
  KhrBindMEMORY2 = VMA_ALLOCATOR_CREATE_KHR_BIND_MEMORY2_BIT,
  /**
  Enables usage of VK_EXT_memory_budget extension.

  You may set this flag only if you found out that this device extension is
  supported, you enabled it while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device, and you want it to be used internally by this
  library, along with another instance extension
  VK_KHR_get_physical_device_properties2, which is required by it (or
  Vulkan 1.1, where this extension is promoted).

  The extension provides query for current memory usage and budget, which will
  probably be more accurate than an estimation used by the library otherwise.
  */
  ExtMemoryBudget = VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT,
  /**
  Enables usage of VK_AMD_device_coherent_memory extension.

  You may set this flag only if you:

  - found out that this device extension is supported and enabled it while
  creating Vulkan device passed as VmaAllocatorCreateInfo::device,
  - checked that
  `VkPhysicalDeviceCoherentMemoryFeaturesAMD::deviceCoherentMemory` is true and
  set it while creating the Vulkan device,
  - want it to be used internally by this library.

  The extension and accompanying device feature provide access to memory types
  with `VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD` and
  `VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD` flags. They are useful mostly for
  writing breadcrumb markers - a common method for debugging GPU crash/hang/TDR.

  When the extension is not enabled, such memory types are still enumerated, but
  their usage is illegal. To protect from this error, if you don't create the
  allocator with this flag, it will refuse to allocate any memory or create a
  custom pool in such memory type, returning `VK_ERROR_FEATURE_NOT_PRESENT`.
  */
  AmdDeviceCoherentMemory = VMA_ALLOCATOR_CREATE_AMD_DEVICE_COHERENT_MEMORY_BIT,
  /**
  Enables usage of "buffer device address" feature, which allows you to use
  function `vkGetBufferDeviceAddress*` to get raw GPU pointer to a buffer and
  pass it for usage inside a shader.

  You may set this flag only if you:

  1. (For Vulkan version < 1.2) Found as available and enabled device extension
  VK_KHR_buffer_device_address.
  This extension is promoted to core Vulkan 1.2.
  2. Found as available and enabled device feature
  `VkPhysicalDeviceBufferDeviceAddressFeatures::bufferDeviceAddress`.

  When this flag is set, you can create buffers with
  `VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT` using VMA. The library
  automatically adds `VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT` to allocated memory
  blocks wherever it might be needed.

  For more information, see documentation chapter \ref
  enabling_buffer_device_address.
  */
  BufferDeviceAddress = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
  /**
  Enables usage of VK_EXT_memory_priority extension in the library.

  You may set this flag only if you found available and enabled this device
  extension, along with
  `VkPhysicalDeviceMemoryPriorityFeaturesEXT::memoryPriority == VK_TRUE`, while
  creating Vulkan device passed as VmaAllocatorCreateInfo::device.

  When this flag is used, VmaAllocationCreateInfo::priority and
  VmaPoolCreateInfo::priority are used to set priorities of allocated Vulkan
  memory. Without it, these variables are ignored.

  A priority must be a floating-point value between 0 and 1, indicating the
  priority of the allocation relative to other memory allocations. Larger values
  are higher priority. The granularity of the priorities is
  implementation-dependent. It is automatically passed to every call to
  `vkAllocateMemory` done by the library using structure
  `VkMemoryPriorityAllocateInfoEXT`. The value to be used for default priority
  is 0.5. For more details, see the documentation of the VK_EXT_memory_priority
  extension.
  */
  ExtMemoryPriority = VMA_ALLOCATOR_CREATE_EXT_MEMORY_PRIORITY_BIT,
  /**
  Enables usage of VK_KHR_maintenance4 extension in the library.

  You may set this flag only if you found available and enabled this device
  extension, while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device.
  */
  KhrMAINTENANCE4 = VMA_ALLOCATOR_CREATE_KHR_MAINTENANCE4_BIT,
  /**
  Enables usage of VK_KHR_maintenance5 extension in the library.

  You should set this flag if you found available and enabled this device
  extension, while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device.
  */
  KhrMAINTENANCE5 = VMA_ALLOCATOR_CREATE_KHR_MAINTENANCE5_BIT,

  /**
  Enables usage of VK_KHR_external_memory_win32 extension in the library.

  You should set this flag if you found available and enabled this device
  extension, while creating Vulkan device passed as
  VmaAllocatorCreateInfo::device. For more information, see \ref
  other_api_interop.
  */
  KhrExternalMemoryWIN32 = VMA_ALLOCATOR_CREATE_KHR_EXTERNAL_MEMORY_WIN32_BIT,

  FlagsMaxEnum = VMA_ALLOCATOR_CREATE_FLAG_BITS_MAX_ENUM
};

using AllocatorCreateFlags =
    EnumFlagsWrapper<VmaAllocatorCreateFlags, AllocatorCreateFlag>;

enum class BufferCreateFlag {

  SparseBinding = VK_BUFFER_CREATE_SPARSE_BINDING_BIT,
  SparseResidency = VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT,
  SparseAliased = VK_BUFFER_CREATE_SPARSE_ALIASED_BIT,
  // Provided by VK_VERSION_1_1
  Protected = VK_BUFFER_CREATE_PROTECTED_BIT,
  // Provided by VK_VERSION_1_2
  DeviceAddressCaptureReplay =
      VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferCaptureReplayExt =
      VK_BUFFER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_KHR_video_maintenance1
  VideoProfileIndependentKhr =
      VK_BUFFER_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR,
  // Provided by VK_EXT_buffer_device_address
  DeviceAddressCaptureReplayExt =
      VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_KHR_buffer_device_address
  DeviceAddressCaptureReplayKhr =
      VK_BUFFER_CREATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT_KHR,

};

using BufferCreateFlags =
    EnumFlagsWrapper<VkBufferCreateFlags, BufferCreateFlag>;

enum class AllocationCreateFlag {
  /** \brief Set this flag if the allocation should have its own memory block.

  Use it for special, big resources, like fullscreen images used as attachments.

  If you use this flag while creating a buffer or an image,
  `VkMemoryDedicatedAllocateInfo` structure is applied if possible.
  */
  DedicatedMemory = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,

  /** \brief Set this flag to only try to allocate from existing
  `VkDeviceMemory` blocks and never create new such block.

  If new allocation cannot be placed in any of the existing blocks, allocation
  fails with `VK_ERROR_OUT_OF_DEVICE_MEMORY` error.

  You should not use #VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT and
  #VMA_ALLOCATION_CREATE_NEVER_ALLOCATE_BIT at the same time. It makes no sense.
  */
  NeverAllocate = VMA_ALLOCATION_CREATE_NEVER_ALLOCATE_BIT,
  /** \brief Set this flag to use a memory that will be persistently mapped and
  retrieve pointer to it.

  Pointer to mapped memory will be returned through
  VmaAllocationInfo::pMappedData.

  It is valid to use this flag for allocation made from memory type that is not
  `HOST_VISIBLE`. This flag is then ignored and memory is not mapped. This is
  useful if you need an allocation that is efficient to use on GPU
  (`DEVICE_LOCAL`) and still want to map it directly if possible on platforms
  that support it (e.g. Intel GPU).
  */
  Mapped = VMA_ALLOCATION_CREATE_MAPPED_BIT,
  /** Allocation will be created from upper stack in a double stack pool.

  This flag is only allowed for custom pools created with
  #VMA_POOL_CREATE_LINEAR_ALGORITHM_BIT flag.
  */
  UpperAddress = 0x00000040,
  /** Create both buffer/image and allocation, but don't bind them together.
  It is useful when you want to bind yourself to do some more advanced binding,
  e.g. using some extensions. The flag is meaningful only with functions that
  bind by default: vmaCreateBuffer(), vmaCreateImage(). Otherwise it is ignored.

  If you want to make sure the new buffer/image is not tied to the new memory
  allocation through `VkMemoryDedicatedAllocateInfoKHR` structure in case the
  allocation ends up in its own memory block, use also flag
  #VMA_ALLOCATION_CREATE_CAN_ALIAS_BIT.
  */
  DontBind = 0x00000080,
  /** Create allocation only if additional device memory required for it, if
  any, won't exceed memory budget. Otherwise return
  `VK_ERROR_OUT_OF_DEVICE_MEMORY`.
  */
  WithinBudget = 0x00000100,
  /** \brief Set this flag if the allocated memory will have aliasing resources.

  Usage of this flag prevents supplying `VkMemoryDedicatedAllocateInfoKHR` when
  #VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT is specified. Otherwise created
  dedicated memory will not be suitable for aliasing resources, resulting in
  Vulkan Validation Layer errors.
  */
  CanAlias = 0x00000200,
  /**
  Requests possibility to map the allocation (using vmaMapMemory() or
  #VMA_ALLOCATION_CREATE_MAPPED_BIT).

  - If you use #VMA_MEMORY_USAGE_AUTO or other `VMA_MEMORY_USAGE_AUTO*` value,
    you must use this flag to be able to map the allocation. Otherwise, mapping
  is incorrect.
  - If you use other value of #, this flag is ignored and mapping
  is always possible in memory types that are `HOST_VISIBLE`. This includes
  allocations created in \ref custom_memory_pools.

  Declares that mapped memory will only be written sequentially, e.g. using
  `memcpy()` or a loop writing number-by-number, never read or accessed
  randomly, so a memory type can be selected that is uncached and
  write-combined.

  \warning Violating this declaration may work correctly, but will likely be
  very slow. Watch out for implicit reads introduced by doing e.g.
  `pMappedData[i] += x;` Better prepare your data in a local variable and
  `memcpy()` it to the mapped pointer all at once.
  */
  HostAccessSequentialWrite = 0x00000400,
  /**
  Requests possibility to map the allocation (using vmaMapMemory() or
  #VMA_ALLOCATION_CREATE_MAPPED_BIT).

  - If you use #VMA_MEMORY_USAGE_AUTO or other `VMA_MEMORY_USAGE_AUTO*` value,
    you must use this flag to be able to map the allocation. Otherwise, mapping
  is incorrect.
  - If you use other value of #, this flag is ignored and mapping
  is always possible in memory types that are `HOST_VISIBLE`. This includes
  allocations created in \ref custom_memory_pools.

  Declares that mapped memory can be read, written, and accessed in random
  order, so a `HOST_CACHED` memory type is preferred.
  */
  HostAccessRandom = 0x00000800,
  /**
  Together with #VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT or
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT, it says that despite request
  for host access, a not-`HOST_VISIBLE` memory type can be selected if it may
  improve performance.

  By using this flag, you declare that you will check if the allocation ended up
  in a `HOST_VISIBLE` memory type (e.g. using
  vmaGetAllocationMemoryProperties()) and if not, you will create some "staging"
  buffer and issue an explicit transfer to write/read your data. To prepare for
  this possibility, don't forget to add appropriate flags like
  `VK_BUFFER_USAGE_TRANSFER_DST_BIT`, `VK_BUFFER_USAGE_TRANSFER_SRC_BIT` to the
  parameters of created buffer or image.
  */
  HostAccessAllowTransferInstead = 0x00001000,
  /** Allocation strategy that chooses smallest possible free range for the
  allocation to minimize memory usage and fragmentation, possibly at the expense
  of allocation time.
  */
  StrategyMinMemory = 0x00010000,
  /** Allocation strategy that chooses first suitable free range for the
  allocation - not necessarily in terms of the smallest offset but the one that
  is easiest and fastest to find to minimize allocation time, possibly at the
  expense of allocation quality.
  */
  StrategyMinTime = 0x00020000,
  /** Allocation strategy that chooses always the lowest offset in available
  space. This is not the most efficient strategy but achieves highly packed
  data. Used internally by defragmentation, not recommended in typical usage.
  */
  StrategyMinOffset = 0x00040000,
  /** Alias to #VMA_ALLOCATION_CREATE_STRATEGY_MIN_MEMORY_BIT.
   */
  StrategyBestFit = VMA_ALLOCATION_CREATE_STRATEGY_MIN_MEMORY_BIT,
  /** Alias to #VMA_ALLOCATION_CREATE_STRATEGY_MIN_TIME_BIT.
   */
  StrategyFirstFit = VMA_ALLOCATION_CREATE_STRATEGY_MIN_TIME_BIT,
  /** A bit mask to extract only `STRATEGY` bits from entire set of flags.
   */
  StrategyMask = VMA_ALLOCATION_CREATE_STRATEGY_MIN_MEMORY_BIT |
                 VMA_ALLOCATION_CREATE_STRATEGY_MIN_TIME_BIT |
                 VMA_ALLOCATION_CREATE_STRATEGY_MIN_OFFSET_BIT,

};

using AllocationCreateFlags =
    EnumFlagsWrapper<VmaAllocationCreateFlags, AllocationCreateFlag>;

enum class BufferUsageFlag {
  TransferSrc = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
  TransferDst = VK_BUFFER_USAGE_TRANSFER_DST_BIT,
  UniformTexelBuffer = VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT,
  StorageTexelBuffer = VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT,
  UniformBuffer = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
  StorageBuffer = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
  IndexBuffer = VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
  VertexBuffer = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
  IndirectBuffer = VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
  // Provided by VK_VERSION_1_2
  ShaderDeviceAddress = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeSrcKhr = VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeDstKhr = VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR,
  // Provided by VK_EXT_transform_feedback
  TransformFeedbackBufferExt =
      VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT,
  // Provided by VK_EXT_transform_feedback
  TransformFeedbackCounterBufferExt =
      VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT,
  // Provided by VK_EXT_conditional_rendering
  ConditionalRenderingExt = VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT,
#ifdef VK_ENABLE_BETA_EXTENSIONS
  // Provided by VK_AMDX_shader_enqueue
  ExecutionGraphScratchAmdx = VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX,
#endif
  // Provided by VK_EXT_descriptor_heap
  DescriptorHeapExt = VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT,
  // Provided by VK_KHR_acceleration_structure
  AccelerationStructureBuildInputReadOnlyKhr =
      VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,
  // Provided by VK_KHR_acceleration_structure
  AccelerationStructureStorageKhr =
      VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  ShaderBindingTableKhr = VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeDstKhr = VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeSrcKhr = VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR,
  // Provided by VK_EXT_descriptor_buffer
  SamplerDescriptorBufferExt =
      VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_EXT_descriptor_buffer
  ResourceDescriptorBufferExt =
      VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_EXT_descriptor_buffer
  PushDescriptorsDescriptorBufferExt =
      VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_EXT_opacity_micromap
  MicromapBuildInputReadOnlyExt =
      VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT,
  // Provided by VK_EXT_opacity_micromap
  MicromapStorageExt = VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT,
  // Provided by VK_QCOM_tile_memory_heap
  TileMemoryQcom = VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM,
  // Provided by VK_NV_ray_tracing
  RayTracingNv = VK_BUFFER_USAGE_RAY_TRACING_BIT_NV,
  // Provided by VK_EXT_buffer_device_address
  ShaderDeviceAddressExt = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_EXT,
  // Provided by VK_KHR_buffer_device_address
  ShaderDeviceAddressKhr = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_KHR,
};

using BufferUsageFlags = EnumFlagsWrapper<VkBufferUsageFlags, BufferUsageFlag>;

enum class BufferUsageFlag2 : VkFlags64 {
  TransferSrc = VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT,
  TransferDst = VK_BUFFER_USAGE_2_TRANSFER_DST_BIT,
  UniformTexelBuffer = VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT,
  StorageTexelBuffer = VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT,
  UniformBuffer = VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT,
  StorageBuffer = VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT,
  IndexBuffer = VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT,
  VertexBuffer = VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT,
  IndirectBuffer = VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT,
  // Provided by VK_VERSION_1_4
  ShaderDeviceAddress = VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT,
// Provided by VK_AMDX_shader_enqueue with VK_VERSION_1_4 or
// VK_KHR_extended_flags or VK_KHR_maintenance5
#ifdef VK_ENABLE_BETA_EXTENSIONS
  ExecutionGraphScratchAmdx =
      VK_BUFFER_USAGE_2_EXECUTION_GRAPH_SCRATCH_BIT_AMDX,
#endif
  // Provided by VK_EXT_descriptor_heap
  DescriptorHeapExt = VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_opacity_micromap,
  // VK_EXT_opacity_micromap with VK_KHR_maintenance5 or VK_VERSION_1_4
  MicromapBuildInputReadOnlyExt =
      VK_BUFFER_USAGE_2_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_opacity_micromap,
  // VK_EXT_opacity_micromap with VK_KHR_maintenance5 or VK_VERSION_1_4
  MicromapStorageExt = VK_BUFFER_USAGE_2_MICROMAP_STORAGE_BIT_EXT,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  TransferSrcKhr = VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  TransferDstKhr = VK_BUFFER_USAGE_2_TRANSFER_DST_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  UniformTexelBufferKhr = VK_BUFFER_USAGE_2_UNIFORM_TEXEL_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  StorageTexelBufferKhr = VK_BUFFER_USAGE_2_STORAGE_TEXEL_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  UniformBufferKhr = VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  StorageBufferKhr = VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  IndexBufferKhr = VK_BUFFER_USAGE_2_INDEX_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  VertexBufferKhr = VK_BUFFER_USAGE_2_VERTEX_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  IndirectBufferKhr = VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_EXT_conditional_rendering,
  // VK_KHR_maintenance5 with VK_EXT_conditional_rendering
  ConditionalRenderingExt = VK_BUFFER_USAGE_2_CONDITIONAL_RENDERING_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  ShaderBindingTableKhr = VK_BUFFER_USAGE_2_SHADER_BINDING_TABLE_BIT_KHR,
  // Provided by VK_KHR_maintenance5 with VK_NV_ray_tracing
  RayTracingNv = VK_BUFFER_USAGE_2_RAY_TRACING_BIT_NV,
  // Provided by VK_KHR_extended_flags with VK_EXT_transform_feedback,
  // VK_KHR_maintenance5 with VK_EXT_transform_feedback
  TransformFeedbackBufferExt =
      VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_transform_feedback,
  // VK_KHR_maintenance5 with VK_EXT_transform_feedback
  TransformFeedbackCounterBufferExt =
      VK_BUFFER_USAGE_2_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_KHR_video_decode_queue,
  // VK_KHR_maintenance5 with VK_KHR_video_decode_queue
  VideoDecodeSrcKhr = VK_BUFFER_USAGE_2_VIDEO_DECODE_SRC_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_video_decode_queue,
  // VK_KHR_maintenance5 with VK_KHR_video_decode_queue
  VideoDecodeDstKhr = VK_BUFFER_USAGE_2_VIDEO_DECODE_DST_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_video_encode_queue,
  // VK_KHR_maintenance5 with VK_KHR_video_encode_queue
  VideoEncodeDstKhr = VK_BUFFER_USAGE_2_VIDEO_ENCODE_DST_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_video_encode_queue,
  // VK_KHR_maintenance5 with VK_KHR_video_encode_queue
  VideoEncodeSrcKhr = VK_BUFFER_USAGE_2_VIDEO_ENCODE_SRC_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_VERSION_1_2 or
  // VK_KHR_buffer_device_address or VK_EXT_buffer_device_address,
  // VK_KHR_maintenance5 with VK_VERSION_1_2 or VK_KHR_buffer_device_address or
  // VK_EXT_buffer_device_address
  ShaderDeviceAddressKhr = VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT_KHR,
  // Provided by VK_KHR_acceleration_structure with VK_KHR_extended_flags,
  // VK_KHR_acceleration_structure with VK_KHR_maintenance5
  AccelerationStructureBuildInputReadOnlyKhr =
      VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,
  // Provided by VK_KHR_acceleration_structure with VK_KHR_extended_flags,
  // VK_KHR_acceleration_structure with VK_KHR_maintenance5
  AccelerationStructureStorageKhr =
      VK_BUFFER_USAGE_2_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_EXT_descriptor_buffer,
  // VK_KHR_maintenance5 with VK_EXT_descriptor_buffer
  SamplerDescriptorBufferExt =
      VK_BUFFER_USAGE_2_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_descriptor_buffer,
  // VK_KHR_maintenance5 with VK_EXT_descriptor_buffer
  ResourceDescriptorBufferExt =
      VK_BUFFER_USAGE_2_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_descriptor_buffer,
  // VK_KHR_maintenance5 with VK_EXT_descriptor_buffer
  PushDescriptorsDescriptorBufferExt =
      VK_BUFFER_USAGE_2_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT,
// Provided by VK_AMDX_dense_geometry_format
#ifdef VK_ENABLE_BETA_EXTENSIONS
  CompressedDataDGF1Amdx = VK_BUFFER_USAGE_2_COMPRESSED_DATA_DGF1_BIT_AMDX,
#endif
  // Provided by VK_ARM_data_graph
  DataGraphForeignDescriptorArm =
      VK_BUFFER_USAGE_2_DATA_GRAPH_FOREIGN_DESCRIPTOR_BIT_ARM,
  // Provided by VK_QCOM_tile_memory_heap
  TileMemoryQcom = VK_BUFFER_USAGE_2_TILE_MEMORY_BIT_QCOM,
  // Provided by VK_EXT_memory_decompression
  MemoryDecompressionExt = VK_BUFFER_USAGE_2_MEMORY_DECOMPRESSION_BIT_EXT,
  // Provided by VK_EXT_device_generated_commands
  PreprocessBufferExt = VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT,
};

using BufferUsageFlags2 =
    EnumFlagsWrapper<VkBufferUsageFlags2, BufferUsageFlag2>;

enum class MemoryUsage {
  /** No intended memory usage specified.
  Use other members of VmaAllocationCreateInfo to specify your requirements.
  */
  Unknown = VMA_MEMORY_USAGE_UNKNOWN,
  /**
  Lazily allocated GPU memory having `VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT`.
  Exists mostly on mobile platforms. Using it on desktop PC or other GPUs with
  no such memory type present will fail the allocation.

  Usage: Memory for transient attachment images (color attachments, depth
  attachments etc.), created with `VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT`.

  Allocations with this usage are always created as dedicated - it implies
  #VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT.
  */
  GpuLazilyAllocated = VMA_MEMORY_USAGE_GPU_LAZILY_ALLOCATED,
  /**
  Selects best memory type automatically.
  This flag is recommended for most common use cases.

  When using this flag, if you want to map the allocation (using vmaMapMemory()
  or #VMA_ALLOCATION_CREATE_MAPPED_BIT), you must pass one of the flags:
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT or
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT in
  VmaAllocationCreateInfo::flags.

  It can be used only with functions that let the library know
  `VkBufferCreateInfo` or `VkImageCreateInfo`, e.g. vmaCreateBuffer(),
  vmaCreateImage(), vmaFindMemoryTypeIndexForBufferInfo(),
  vmaFindMemoryTypeIndexForImageInfo() and not with generic memory allocation
  functions.
  */
  Auto = VMA_MEMORY_USAGE_AUTO,
  /**
  Selects best memory type automatically with preference for GPU (device)
  memory.

  When using this flag, if you want to map the allocation (using vmaMapMemory()
  or #VMA_ALLOCATION_CREATE_MAPPED_BIT), you must pass one of the flags:
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT or
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT in
  VmaAllocationCreateInfo::flags.

  It can be used only with functions that let the library know
  `VkBufferCreateInfo` or `VkImageCreateInfo`, e.g. vmaCreateBuffer(),
  vmaCreateImage(), vmaFindMemoryTypeIndexForBufferInfo(),
  vmaFindMemoryTypeIndexForImageInfo() and not with generic memory allocation
  functions.
  */
  AutoPreferDevice = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
  /**
  Selects best memory type automatically with preference for CPU (host) memory.

  When using this flag, if you want to map the allocation (using vmaMapMemory()
  or #VMA_ALLOCATION_CREATE_MAPPED_BIT), you must pass one of the flags:
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT or
  #VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT in
  VmaAllocationCreateInfo::flags.

  It can be used only with functions that let the library know
  `VkBufferCreateInfo` or `VkImageCreateInfo`, e.g. vmaCreateBuffer(),
  vmaCreateImage(), vmaFindMemoryTypeIndexForBufferInfo(),
  vmaFindMemoryTypeIndexForImageInfo() and not with generic memory allocation
  functions.
  */
  AutoPreferHost = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
};

enum class MemoryProperty {
  DeviceLocal = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
  HostVisible = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
  HostCoherent = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
  HostCached = VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
  LazilyAllocated = VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT,
  // Provided by VK_VERSION_1_1
  Protected = VK_MEMORY_PROPERTY_PROTECTED_BIT,
  // Provided by VK_AMD_device_coherent_memory
  DeviceCoherentAmd = VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD,
  // Provided by VK_AMD_device_coherent_memory
  DeviceUncachedAmd = VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD,
  // Provided by VK_NV_external_memory_rdma
  RdmaCapableNv = VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV,
};

using MemoryProperties =
    EnumFlagsWrapper<VkMemoryPropertyFlags, MemoryProperty>;

enum class ImageCreateFlag {
  SparseBinding = VK_IMAGE_CREATE_SPARSE_BINDING_BIT,
  SparseResidency = VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT,
  SparseAliased = VK_IMAGE_CREATE_SPARSE_ALIASED_BIT,
  MutableFormat = VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT,
  CubeCompatible = VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT,
  // Provided by VK_VERSION_1_1
  Alias = VK_IMAGE_CREATE_ALIAS_BIT,
  // Provided by VK_VERSION_1_1
  SplitInstanceBindRegions = VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT,
  // Provided by VK_VERSION_1_1
  Create2DArrayCompatible = VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT,
  // Provided by VK_VERSION_1_1
  BlockTexelViewCompatible = VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT,
  // Provided by VK_VERSION_1_1
  ExtendedUsage = VK_IMAGE_CREATE_EXTENDED_USAGE_BIT,
  // Provided by VK_VERSION_1_1
  Protected = VK_IMAGE_CREATE_PROTECTED_BIT,
  // Provided by VK_VERSION_1_1
  Disjoint = VK_IMAGE_CREATE_DISJOINT_BIT,
  // Provided by VK_NV_corner_sampled_image
  CornerSampledNv = VK_IMAGE_CREATE_CORNER_SAMPLED_BIT_NV,
  // Provided by VK_EXT_descriptor_heap
  DescriptorHeapCaptureReplayExt =
      VK_IMAGE_CREATE_DESCRIPTOR_HEAP_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_EXT_sample_locations
  SampleLocationsCompatibleDepthExt =
      VK_IMAGE_CREATE_SAMPLE_LOCATIONS_COMPATIBLE_DEPTH_BIT_EXT,
  // Provided by VK_EXT_fragment_density_map
  SubsampledExt = VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT,
  // Provided by VK_EXT_multisampled_render_to_single_sampled
  MultisampledRenderToSingleSampledExt =
      VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT,
  // Provided by VK_EXT_image_2d_view_of_3d
  Create2DViewCompatibleExt = VK_IMAGE_CREATE_2D_VIEW_COMPATIBLE_BIT_EXT,
  // Provided by VK_KHR_video_maintenance1
  VideoProfileIndependentKhr =
      VK_IMAGE_CREATE_VIDEO_PROFILE_INDEPENDENT_BIT_KHR,
  // Provided by VK_EXT_fragment_density_map_offset
  FragmentDensityMapOffsetExt =
      VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_EXT,
  // Provided by VK_KHR_maintenance11
  AliasSingleLayerDescriptorKhr =
      VK_IMAGE_CREATE_ALIAS_SINGLE_LAYER_DESCRIPTOR_BIT_KHR,
  // Provided by VK_KHR_bind_memory2 with VK_KHR_device_group
  SplitInstanceBindRegionsKhr =
      VK_IMAGE_CREATE_SPLIT_INSTANCE_BIND_REGIONS_BIT_KHR,
  // Provided by VK_KHR_maintenance1
  Create2DArrayCompatibleKhr = VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT_KHR,
  // Provided by VK_KHR_maintenance2
  BlockTexelViewCompatibleKhr =
      VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT_KHR,
  // Provided by VK_KHR_maintenance2
  ExtendedUsageKhr = VK_IMAGE_CREATE_EXTENDED_USAGE_BIT_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  DisjointKhr = VK_IMAGE_CREATE_DISJOINT_BIT_KHR,
  // Provided by VK_KHR_bind_memory2
  AliasKhr = VK_IMAGE_CREATE_ALIAS_BIT_KHR,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferCaptureReplayExt =
      VK_IMAGE_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_QCOM_fragment_density_map_offset
  FragmentDensityMapOffsetQcom =
      VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_QCOM,
};

using ImageCreateFlags = EnumFlagsWrapper<VkImageCreateFlags, ImageCreateFlag>;

enum class ImageType {
  Type1d = VK_IMAGE_TYPE_1D,
  Type2d = VK_IMAGE_TYPE_2D,
  Type3d = VK_IMAGE_TYPE_3D,
};

enum class SampleCount {
  Count1 = VK_SAMPLE_COUNT_1_BIT,
  Count2 = VK_SAMPLE_COUNT_2_BIT,
  Count4 = VK_SAMPLE_COUNT_4_BIT,
  Count8 = VK_SAMPLE_COUNT_8_BIT,
  Count16 = VK_SAMPLE_COUNT_16_BIT,
  Count32 = VK_SAMPLE_COUNT_32_BIT,
  Count64 = VK_SAMPLE_COUNT_64_BIT,
};

using SampleCounts = EnumFlagsWrapper<VkSampleCountFlags, SampleCount>;

enum class ImageTiling {
  Optimal = VK_IMAGE_TILING_OPTIMAL,
  Linear = VK_IMAGE_TILING_LINEAR,
  // Provided by VK_EXT_image_drm_format_modifier
  DrmFormatModifierExt = VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT
};

enum class ImageUsageFlag {
  TransferSrc = VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
  TransferDst = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
  Sampled = VK_IMAGE_USAGE_SAMPLED_BIT,
  Storage = VK_IMAGE_USAGE_STORAGE_BIT,
  ColorAttachment = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
  DepthStencilAttachment = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
  TransientAttachment = VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT,
  InputAttachment = VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT,
  // Provided by VK_VERSION_1_4
  HostTransfer = VK_IMAGE_USAGE_HOST_TRANSFER_BIT,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeDstKhr = VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeSrcKhr = VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeDpbKhr = VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR,
  // Provided by VK_EXT_fragment_density_map
  FragmentDensityMapExt = VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT,
  // Provided by VK_KHR_fragment_shading_rate
  FragmentShadingRateAttachmentKhr =
      VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeDstKhr = VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeSrcKhr = VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeDpbKhr = VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR,
  // Provided by VK_EXT_attachment_feedback_loop_layout
  AttachmentFeedbackLoopExt = VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
  // Provided by VK_HUAWEI_invocation_mask
  InvocationMaskHuawei = VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI,
  // Provided by VK_QCOM_image_processing
  SampleWeightQcom = VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM,
  // Provided by VK_QCOM_image_processing
  SampleBlockMatchQcom = VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM,
  // Provided by VK_ARM_tensors
  TensorAliasingArm = VK_IMAGE_USAGE_TENSOR_ALIASING_BIT_ARM,
  // Provided by VK_QCOM_tile_memory_heap
  TileMemoryQcom = VK_IMAGE_USAGE_TILE_MEMORY_BIT_QCOM,
  // Provided by VK_KHR_video_encode_quantization_map
  VideoEncodeQuantizationDeltaMapKhr =
      VK_IMAGE_USAGE_VIDEO_ENCODE_QUANTIZATION_DELTA_MAP_BIT_KHR,
  // Provided by VK_KHR_video_encode_quantization_map
  VideoEncodeEmphasisMapKhr = VK_IMAGE_USAGE_VIDEO_ENCODE_EMPHASIS_MAP_BIT_KHR,
  // Provided by VK_NV_shading_rate_image
  ShadingRateImageNv = VK_IMAGE_USAGE_SHADING_RATE_IMAGE_BIT_NV,
  // Provided by VK_EXT_host_image_copy
  HostTransferExt = VK_IMAGE_USAGE_HOST_TRANSFER_BIT_EXT,
};

using ImageUsageFlags = EnumFlagsWrapper<VkImageUsageFlags, ImageUsageFlag>;

enum class ImageLayout {
  Undefined = VK_IMAGE_LAYOUT_UNDEFINED,
  General = VK_IMAGE_LAYOUT_GENERAL,
  ColorAttachmentOptimal = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
  DepthStencilAttachmentOptimal =
      VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
  DepthStencilReadOnlyOptimal = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL,
  ShaderReadOnlyOptimal = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
  TransferSrcOptimal = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
  TransferDstOptimal = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
  Preinitialized = VK_IMAGE_LAYOUT_PREINITIALIZED,
  // Provided by VK_VERSION_1_1
  DepthReadOnlyStencilAttachmentOptimal =
      VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL,
  // Provided by VK_VERSION_1_1
  DepthAttachmentStencilReadOnlyOptimal =
      VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL,
  // Provided by VK_VERSION_1_2
  DepthAttachmentOptimal = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
  // Provided by VK_VERSION_1_2
  DepthReadOnlyOptimal = VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL,
  // Provided by VK_VERSION_1_2
  StencilAttachmentOptimal = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL,
  // Provided by VK_VERSION_1_2
  StencilReadOnlyOptimal = VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL,
  // Provided by VK_VERSION_1_3
  ReadOnlyOptimal = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL,
  // Provided by VK_VERSION_1_3
  AttachmentOptimal = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL,
  // Provided by VK_VERSION_1_4
  RenderingLocalRead = VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ,
  // Provided by VK_KHR_swapchain
  PresentSrcKhr = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeDstKhr = VK_IMAGE_LAYOUT_VIDEO_DECODE_DST_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeSrcKhr = VK_IMAGE_LAYOUT_VIDEO_DECODE_SRC_KHR,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeDpbKhr = VK_IMAGE_LAYOUT_VIDEO_DECODE_DPB_KHR,
  // Provided by VK_KHR_shared_presentable_image
  SharedPresentKhr = VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR,
  // Provided by VK_EXT_fragment_density_map
  FragmentDensityMapOptimalExt =
      VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT,
  // Provided by VK_KHR_fragment_shading_rate
  FragmentShadingRateAttachmentOptimalKhr =
      VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeDstKhr = VK_IMAGE_LAYOUT_VIDEO_ENCODE_DST_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeSrcKhr = VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeDpbKhr = VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR,
  // Provided by VK_EXT_attachment_feedback_loop_layout
  AttachmentFeedbackLoopOptimalExt =
      VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT,
  // Provided by VK_ARM_tensors
  TensorAliasingArm = VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM,
  // Provided by VK_KHR_video_encode_quantization_map
  VideoEncodeQuantizationMapKhr =
      VK_IMAGE_LAYOUT_VIDEO_ENCODE_QUANTIZATION_MAP_KHR,
  // Provided by VK_EXT_zero_initialize_device_memory
  ZeroInitializedExt = VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT,
  // Provided by VK_KHR_maintenance2
  DepthReadOnlyStencilAttachmentOptimalKhr =
      VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL_KHR,
  // Provided by VK_KHR_maintenance2
  DepthAttachmentStencilReadOnlyOptimalKhr =
      VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL_KHR,
  // Provided by VK_NV_shading_rate_image
  ShadingRateOptimalNv = VK_IMAGE_LAYOUT_SHADING_RATE_OPTIMAL_NV,
  // Provided by VK_KHR_dynamic_rendering_local_read
  RenderingLocalReadKhr = VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ_KHR,
  // Provided by VK_KHR_separate_depth_stencil_layouts
  DepthAttachmentOptimalKhr = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL_KHR,
  // Provided by VK_KHR_separate_depth_stencil_layouts
  DepthReadOnlyOptimalKhr = VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL_KHR,
  // Provided by VK_KHR_separate_depth_stencil_layouts
  StencilAttachmentOptimalKhr = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL_KHR,
  // Provided by VK_KHR_separate_depth_stencil_layouts
  StencilReadOnlyOptimalKhr = VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL_KHR,
  // Provided by VK_KHR_synchronization2
  ReadOnlyOptimalKhr = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL_KHR,
  // Provided by VK_KHR_synchronization2
  AttachmentOptimalKhr = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL_KHR,
};

enum class ImageViewCreateFlag {
  // Provided by VK_EXT_fragment_density_map
  FragmentDensityMapDynamicExt =
      VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DYNAMIC_BIT_EXT,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferCaptureReplayExt =
      VK_IMAGE_VIEW_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_EXT_fragment_density_map2
  FragmentDensityMapDeferredExt =
      VK_IMAGE_VIEW_CREATE_FRAGMENT_DENSITY_MAP_DEFERRED_BIT_EXT,
};

using ImageViewCreateFlags =
    EnumFlagsWrapper<VkImageViewCreateFlags, ImageViewCreateFlag>;

enum class ImageViewType {
  Type1D = VK_IMAGE_VIEW_TYPE_1D,
  Type2D = VK_IMAGE_VIEW_TYPE_2D,
  Type3D = VK_IMAGE_VIEW_TYPE_3D,
  TypeCube = VK_IMAGE_VIEW_TYPE_CUBE,
  Type1DArray = VK_IMAGE_VIEW_TYPE_1D_ARRAY,
  Type2DArray = VK_IMAGE_VIEW_TYPE_2D_ARRAY,
  TypeCubeArray = VK_IMAGE_VIEW_TYPE_CUBE_ARRAY,
};

enum class Filter {
  Nearest = VK_FILTER_NEAREST,
  Linear = VK_FILTER_LINEAR,
  CubicExt = VK_FILTER_CUBIC_EXT,
  CubicImg = VK_FILTER_CUBIC_IMG,
};

enum class ComponentSwizzle {
  Identity = VK_COMPONENT_SWIZZLE_IDENTITY,
  Zero = VK_COMPONENT_SWIZZLE_ZERO,
  One = VK_COMPONENT_SWIZZLE_ONE,
  R = VK_COMPONENT_SWIZZLE_R,
  G = VK_COMPONENT_SWIZZLE_G,
  B = VK_COMPONENT_SWIZZLE_B,
  A = VK_COMPONENT_SWIZZLE_A,
};

enum class ImageAspectFlag {
  Color = VK_IMAGE_ASPECT_COLOR_BIT,
  Depth = VK_IMAGE_ASPECT_DEPTH_BIT,
  Stencil = VK_IMAGE_ASPECT_STENCIL_BIT,
  Metadata = VK_IMAGE_ASPECT_METADATA_BIT,
  // Provided by VK_VERSION_1_1
  Plane0 = VK_IMAGE_ASPECT_PLANE_0_BIT,
  // Provided by VK_VERSION_1_1
  Plane1 = VK_IMAGE_ASPECT_PLANE_1_BIT,
  // Provided by VK_VERSION_1_1
  Plane2 = VK_IMAGE_ASPECT_PLANE_2_BIT,
  // Provided by VK_VERSION_1_3
  None = VK_IMAGE_ASPECT_NONE,
  // Provided by VK_EXT_image_drm_format_modifier
  MemoryPlane0Ext = VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT,
  // Provided by VK_EXT_image_drm_format_modifier
  MemoryPlane1Ext = VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT,
  // Provided by VK_EXT_image_drm_format_modifier
  MemoryPlane2Ext = VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT,
  // Provided by VK_EXT_image_drm_format_modifier
  MemoryPlane3Ext = VK_IMAGE_ASPECT_MEMORY_PLANE_3_BIT_EXT,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  Plane0Khr = VK_IMAGE_ASPECT_PLANE_0_BIT_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  Plane1Khr = VK_IMAGE_ASPECT_PLANE_1_BIT_KHR,
  // Provided by VK_KHR_sampler_ycbcr_conversion
  Plane2Khr = VK_IMAGE_ASPECT_PLANE_2_BIT_KHR,
  // Provided by VK_KHR_maintenance4
  NoneKhr = VK_IMAGE_ASPECT_NONE_KHR,
};

using ImageAspectFlags = EnumFlagsWrapper<VkImageAspectFlags, ImageAspectFlag>;

enum class SamplerCreateFlag {
  // Provided by VK_EXT_fragment_density_map
  SubsampledExt = VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT,
  // Provided by VK_EXT_fragment_density_map
  SubsampledCoarseReconstructionExt =
      VK_SAMPLER_CREATE_SUBSAMPLED_COARSE_RECONSTRUCTION_BIT_EXT,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferCaptureReplayExt =
      VK_SAMPLER_CREATE_DESCRIPTOR_BUFFER_CAPTURE_REPLAY_BIT_EXT,
  // Provided by VK_EXT_non_seamless_cube_map
  NonSeamlessCubeMapExt = VK_SAMPLER_CREATE_NON_SEAMLESS_CUBE_MAP_BIT_EXT,
  // Provided by VK_QCOM_image_processing
  ImageProcessingQcom = VK_SAMPLER_CREATE_IMAGE_PROCESSING_BIT_QCOM,
};

using SamplerCreateFlags =
    EnumFlagsWrapper<VkSampleCountFlags, SamplerCreateFlag>;

enum class SamplerMipmapMode {
  Nearest = VK_SAMPLER_MIPMAP_MODE_NEAREST,
  Linear = VK_SAMPLER_MIPMAP_MODE_LINEAR,
};

enum class SamplerAddressMode {
  Repeat = VK_SAMPLER_ADDRESS_MODE_REPEAT,
  MirroredRepeat = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT,
  ClampToEdge = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
  ClampToBorder = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
  // Provided by VK_VERSION_1_2, VK_KHR_sampler_mirror_clamp_to_edge
  MirrorClampToEdge = VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE,
  // Provided by VK_KHR_sampler_mirror_clamp_to_edge
  // VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE_KHR is a legacy alias
  MirrorClampToEdgeKhr = VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE_KHR,
};

enum class CompareOp {
  Never = VK_COMPARE_OP_NEVER,
  Less = VK_COMPARE_OP_LESS,
  Equal = VK_COMPARE_OP_EQUAL,
  LessOrEqual = VK_COMPARE_OP_LESS_OR_EQUAL,
  Greater = VK_COMPARE_OP_GREATER,
  NotEqual = VK_COMPARE_OP_NOT_EQUAL,
  GreaterOrEqual = VK_COMPARE_OP_GREATER_OR_EQUAL,
  Always = VK_COMPARE_OP_ALWAYS,
};

enum class BorderColor {
  FloatTransparentBlack = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK,
  IntTransparentBlack = VK_BORDER_COLOR_INT_TRANSPARENT_BLACK,
  FloatOpaqueBlack = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK,
  IntOpaqueBlack = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
  FloatOpaqueWhite = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE,
  IntOpaqueWhite = VK_BORDER_COLOR_INT_OPAQUE_WHITE,
  // Provided by VK_EXT_custom_border_color
  FloatCustomExt = VK_BORDER_COLOR_FLOAT_CUSTOM_EXT,
  // Provided by VK_EXT_custom_border_color
  IntCustomExt = VK_BORDER_COLOR_INT_CUSTOM_EXT,
};

/****************************************************************************************************************
  Pipeline flags
 *****************************************************************************************************************/

enum class DynamicState {
  Viewport = VK_DYNAMIC_STATE_VIEWPORT,
  Scissor = VK_DYNAMIC_STATE_SCISSOR,
  LineWidth = VK_DYNAMIC_STATE_LINE_WIDTH,
  DepthBias = VK_DYNAMIC_STATE_DEPTH_BIAS,
  BlendConstants = VK_DYNAMIC_STATE_BLEND_CONSTANTS,
  DepthBounds = VK_DYNAMIC_STATE_DEPTH_BOUNDS,
  StencilCompareMask = VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
  StencilWriteMask = VK_DYNAMIC_STATE_STENCIL_WRITE_MASK,
  StencilReference = VK_DYNAMIC_STATE_STENCIL_REFERENCE,
  // Provided by VK_VERSION_1_3
  CullMode = VK_DYNAMIC_STATE_CULL_MODE,
  // Provided by VK_VERSION_1_3
  FrontFace = VK_DYNAMIC_STATE_FRONT_FACE,
  // Provided by VK_VERSION_1_3
  PrimitiveTopology = VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
  // Provided by VK_VERSION_1_3
  ViewportWithCount = VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT,
  // Provided by VK_VERSION_1_3
  ScissorWithCount = VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT,
  // Provided by VK_VERSION_1_3
  VertexInputBindingStride = VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE,
  // Provided by VK_VERSION_1_3
  DepthTestEnable = VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
  // Provided by VK_VERSION_1_3
  DepthWriteEnable = VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE,
  // Provided by VK_VERSION_1_3
  DepthCompareOp = VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
  // Provided by VK_VERSION_1_3
  DepthBoundsTestEnable = VK_DYNAMIC_STATE_DEPTH_BOUNDS_TEST_ENABLE,
  // Provided by VK_VERSION_1_3
  StencilTestEnable = VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,
  // Provided by VK_VERSION_1_3
  StencilOp = VK_DYNAMIC_STATE_STENCIL_OP,
  // Provided by VK_VERSION_1_3
  RasterizerDiscardEnable = VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE,
  // Provided by VK_VERSION_1_3
  DepthBiasEnable = VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
  // Provided by VK_VERSION_1_3
  PrimitiveRestartEnable = VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE,
  // Provided by VK_VERSION_1_4
  LineStipple = VK_DYNAMIC_STATE_LINE_STIPPLE,
  // Provided by VK_NV_clip_space_w_scaling
  ViewportWScalingNv = VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_NV,
  // Provided by VK_EXT_discard_rectangles
  DiscardRectangleExt = VK_DYNAMIC_STATE_DISCARD_RECTANGLE_EXT,
  // Provided by VK_EXT_discard_rectangles
  DiscardRectangleEnableExt = VK_DYNAMIC_STATE_DISCARD_RECTANGLE_ENABLE_EXT,
  // Provided by VK_EXT_discard_rectangles
  DiscardRectangleModeExt = VK_DYNAMIC_STATE_DISCARD_RECTANGLE_MODE_EXT,
  // Provided by VK_EXT_sample_locations
  SampleLocationsExt = VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_EXT,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingPipelineStackSizeKhr =
      VK_DYNAMIC_STATE_RAY_TRACING_PIPELINE_STACK_SIZE_KHR,
  // Provided by VK_NV_shading_rate_image
  ViewportShadingRatePaletteNv =
      VK_DYNAMIC_STATE_VIEWPORT_SHADING_RATE_PALETTE_NV,
  // Provided by VK_NV_shading_rate_image
  ViewportCoarseSampleOrderNv =
      VK_DYNAMIC_STATE_VIEWPORT_COARSE_SAMPLE_ORDER_NV,
  // Provided by VK_NV_scissor_exclusive
  ExclusiveScissorEnableNv = VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_ENABLE_NV,
  // Provided by VK_NV_scissor_exclusive
  ExclusiveScissorNv = VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_NV,
  // Provided by VK_KHR_fragment_shading_rate
  FragmentShadingRateKhr = VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR,
  // Provided by VK_EXT_vertex_input_dynamic_state
  VertexInputExt = VK_DYNAMIC_STATE_VERTEX_INPUT_EXT,
  // Provided by VK_EXT_extended_dynamic_state2
  PatchControlPointsExt = VK_DYNAMIC_STATE_PATCH_CONTROL_POINTS_EXT,
  // Provided by VK_EXT_extended_dynamic_state2
  LogicOpExt = VK_DYNAMIC_STATE_LOGIC_OP_EXT,
  // Provided by VK_EXT_color_write_enable
  ColorWriteEnableExt = VK_DYNAMIC_STATE_COLOR_WRITE_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  DepthClampEnableExt = VK_DYNAMIC_STATE_DEPTH_CLAMP_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  PolygonModeExt = VK_DYNAMIC_STATE_POLYGON_MODE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  RasterizationSamplesExt = VK_DYNAMIC_STATE_RASTERIZATION_SAMPLES_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  SampleMaskExt = VK_DYNAMIC_STATE_SAMPLE_MASK_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  AlphaToCoverageEnableExt = VK_DYNAMIC_STATE_ALPHA_TO_COVERAGE_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  AlphaToOneEnableExt = VK_DYNAMIC_STATE_ALPHA_TO_ONE_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  LogicOpEnableExt = VK_DYNAMIC_STATE_LOGIC_OP_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  ColorBlendEnableExt = VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  ColorBlendEquationExt = VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT,
  // Provided by VK_EXT_extended_dynamic_state3
  ColorWriteMaskExt = VK_DYNAMIC_STATE_COLOR_WRITE_MASK_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_KHR_maintenance2 or
  // VK_VERSION_1_1
  TessellationDomainOriginExt = VK_DYNAMIC_STATE_TESSELLATION_DOMAIN_ORIGIN_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_EXT_transform_feedback
  RasterizationStreamExt = VK_DYNAMIC_STATE_RASTERIZATION_STREAM_EXT,
  // Provided by VK_EXT_conservative_rasterization with
  // VK_EXT_extended_dynamic_state3
  ConservativeRasterizationModeExt =
      VK_DYNAMIC_STATE_CONSERVATIVE_RASTERIZATION_MODE_EXT,
  // Provided by VK_EXT_conservative_rasterization with
  // VK_EXT_extended_dynamic_state3
  ExtraPrimitiveOverestimationSizeExt =
      VK_DYNAMIC_STATE_EXTRA_PRIMITIVE_OVERESTIMATION_SIZE_EXT,
  // Provided by VK_EXT_depth_clip_enable with VK_EXT_extended_dynamic_state3
  DepthClipEnableExt = VK_DYNAMIC_STATE_DEPTH_CLIP_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_EXT_sample_locations
  SampleLocationsEnableExt = VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_ENABLE_EXT,
  // Provided by VK_EXT_blend_operation_advanced with
  // VK_EXT_extended_dynamic_state3
  ColorBlendAdvancedExt = VK_DYNAMIC_STATE_COLOR_BLEND_ADVANCED_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_EXT_provoking_vertex
  ProvokingVertexModeExt = VK_DYNAMIC_STATE_PROVOKING_VERTEX_MODE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_VERSION_1_4 or
  // VK_KHR_line_rasterization or VK_EXT_line_rasterization
  LineRasterizationModeExt = VK_DYNAMIC_STATE_LINE_RASTERIZATION_MODE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_VERSION_1_4 or
  // VK_KHR_line_rasterization or VK_EXT_line_rasterization
  LineStippleEnableExt = VK_DYNAMIC_STATE_LINE_STIPPLE_ENABLE_EXT,
  // Provided by VK_EXT_depth_clip_control with VK_EXT_extended_dynamic_state3
  DepthClipNegativeOneToOneExt =
      VK_DYNAMIC_STATE_DEPTH_CLIP_NEGATIVE_ONE_TO_ONE_EXT,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_NV_clip_space_w_scaling
  ViewportWScalingEnableNv = VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_ENABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_NV_viewport_swizzle
  ViewportSwizzleNv = VK_DYNAMIC_STATE_VIEWPORT_SWIZZLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_fragment_coverage_to_color
  CoverageToColorEnableNv = VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_ENABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_fragment_coverage_to_color
  CoverageToColorLocationNv = VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_LOCATION_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_framebuffer_mixed_samples
  CoverageModulationModeNv = VK_DYNAMIC_STATE_COVERAGE_MODULATION_MODE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_framebuffer_mixed_samples
  CoverageModulationTableEnableNv =
      VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_ENABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_framebuffer_mixed_samples
  CoverageModulationTableNv = VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with VK_NV_shading_rate_image
  ShadingRateImageEnableNv = VK_DYNAMIC_STATE_SHADING_RATE_IMAGE_ENABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_representative_fragment_test
  RepresentativeFragmentTestEnableNv =
      VK_DYNAMIC_STATE_REPRESENTATIVE_FRAGMENT_TEST_ENABLE_NV,
  // Provided by VK_EXT_extended_dynamic_state3 with
  // VK_NV_coverage_reduction_mode
  CoverageReductionModeNv = VK_DYNAMIC_STATE_COVERAGE_REDUCTION_MODE_NV,
  // Provided by VK_EXT_attachment_feedback_loop_dynamic_state
  AttachmentFeedbackLoopEnableExt =
      VK_DYNAMIC_STATE_ATTACHMENT_FEEDBACK_LOOP_ENABLE_EXT,
  // Provided by VK_EXT_depth_clamp_control
  DepthClampRangeExt = VK_DYNAMIC_STATE_DEPTH_CLAMP_RANGE_EXT,
  // Provided by VK_EXT_line_rasterization
  LineStippleExt = VK_DYNAMIC_STATE_LINE_STIPPLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  CullModeExt = VK_DYNAMIC_STATE_CULL_MODE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  FrontFaceExt = VK_DYNAMIC_STATE_FRONT_FACE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  PrimitiveTopologyExt = VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  ViewportWithCountExt = VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  ScissorWithCountExt = VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  VertexInputBindingStrideExt =
      VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  DepthTestEnableExt = VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  DepthWriteEnableExt = VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  DepthCompareOpExt = VK_DYNAMIC_STATE_DEPTH_COMPARE_OP_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  DepthBoundsTestEnableExt = VK_DYNAMIC_STATE_DEPTH_BOUNDS_TEST_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  StencilTestEnableExt = VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state
  StencilOpExt = VK_DYNAMIC_STATE_STENCIL_OP_EXT,
  // Provided by VK_EXT_extended_dynamic_state2
  RasterizerDiscardEnableExt = VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state2
  DepthBiasEnableExt = VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE_EXT,
  // Provided by VK_EXT_extended_dynamic_state2
  PrimitiveRestartEnableExt = VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE_EXT,
  // Provided by VK_KHR_line_rasterization
  LineStippleKhr = VK_DYNAMIC_STATE_LINE_STIPPLE_KHR,
};

enum class BlendFactor {
  Zero = VK_BLEND_FACTOR_ZERO,
  One = VK_BLEND_FACTOR_ONE,
  SrcColor = VK_BLEND_FACTOR_SRC_COLOR,
  OneMinusSrcColor = VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR,
  DstColor = VK_BLEND_FACTOR_DST_COLOR,
  OneMinusDstColor = VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR,
  SrcAlpha = VK_BLEND_FACTOR_SRC_ALPHA,
  OneMinusSrcAlpha = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
  DstAlpha = VK_BLEND_FACTOR_DST_ALPHA,
  OneMinusDstAlpha = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA,
  ConstantColor = VK_BLEND_FACTOR_CONSTANT_COLOR,
  OneMinusConstantColor = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR,
  ConstantAlpha = VK_BLEND_FACTOR_CONSTANT_ALPHA,
  OneMinusConstantAlpha = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA,
  SrcAlphaSaturate = VK_BLEND_FACTOR_SRC_ALPHA_SATURATE,
  Src1Color = VK_BLEND_FACTOR_SRC1_COLOR,
  OneMinusSrc1Color = VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR,
  Src1Alpha = VK_BLEND_FACTOR_SRC1_ALPHA,
  OneMinusSrc1Alpha = VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA,
};

enum class BlendOp {
  Add = VK_BLEND_OP_ADD,
  Subtract = VK_BLEND_OP_SUBTRACT,
  ReverseSubtract = VK_BLEND_OP_REVERSE_SUBTRACT,
  Min = VK_BLEND_OP_MIN,
  Max = VK_BLEND_OP_MAX,
  // Provided by VK_EXT_blend_operation_advanced
  ZeroExt = VK_BLEND_OP_ZERO_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SrcExt = VK_BLEND_OP_SRC_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DstExt = VK_BLEND_OP_DST_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SrcOverExt = VK_BLEND_OP_SRC_OVER_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DstOverExt = VK_BLEND_OP_DST_OVER_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SrcInExt = VK_BLEND_OP_SRC_IN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DstInExt = VK_BLEND_OP_DST_IN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SrcOutExt = VK_BLEND_OP_SRC_OUT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DstOutExt = VK_BLEND_OP_DST_OUT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SrcAtopExt = VK_BLEND_OP_SRC_ATOP_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DstAtopExt = VK_BLEND_OP_DST_ATOP_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  XorExt = VK_BLEND_OP_XOR_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  MultiplyExt = VK_BLEND_OP_MULTIPLY_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  ScreenExt = VK_BLEND_OP_SCREEN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  OverlayExt = VK_BLEND_OP_OVERLAY_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DarkenExt = VK_BLEND_OP_DARKEN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  LightenExt = VK_BLEND_OP_LIGHTEN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  ColordodgeExt = VK_BLEND_OP_COLORDODGE_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  ColorburnExt = VK_BLEND_OP_COLORBURN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HardlightExt = VK_BLEND_OP_HARDLIGHT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  SoftlightExt = VK_BLEND_OP_SOFTLIGHT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  DifferenceExt = VK_BLEND_OP_DIFFERENCE_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  ExclusionExt = VK_BLEND_OP_EXCLUSION_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  InvertExt = VK_BLEND_OP_INVERT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  InvertRgbExt = VK_BLEND_OP_INVERT_RGB_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  LineardodgeExt = VK_BLEND_OP_LINEARDODGE_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  LinearburnExt = VK_BLEND_OP_LINEARBURN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  VividlightExt = VK_BLEND_OP_VIVIDLIGHT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  LinearlightExt = VK_BLEND_OP_LINEARLIGHT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  PinlightExt = VK_BLEND_OP_PINLIGHT_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HardmixExt = VK_BLEND_OP_HARDMIX_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HslHueExt = VK_BLEND_OP_HSL_HUE_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HslSaturationExt = VK_BLEND_OP_HSL_SATURATION_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HslColorExt = VK_BLEND_OP_HSL_COLOR_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  HslLuminosityExt = VK_BLEND_OP_HSL_LUMINOSITY_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  PlusExt = VK_BLEND_OP_PLUS_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  PlusClampedExt = VK_BLEND_OP_PLUS_CLAMPED_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  PlusClampedAlphaExt = VK_BLEND_OP_PLUS_CLAMPED_ALPHA_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  PlusDarkerExt = VK_BLEND_OP_PLUS_DARKER_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  MinusExt = VK_BLEND_OP_MINUS_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  MinusClampedExt = VK_BLEND_OP_MINUS_CLAMPED_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  ContrastExt = VK_BLEND_OP_CONTRAST_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  InvertOvgExt = VK_BLEND_OP_INVERT_OVG_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  RedExt = VK_BLEND_OP_RED_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  GreenExt = VK_BLEND_OP_GREEN_EXT,
  // Provided by VK_EXT_blend_operation_advanced
  BlueExt = VK_BLEND_OP_BLUE_EXT,
};

enum class ColorComponentFlag {
  R = VK_COLOR_COMPONENT_R_BIT,
  G = VK_COLOR_COMPONENT_G_BIT,
  B = VK_COLOR_COMPONENT_B_BIT,
  A = VK_COLOR_COMPONENT_A_BIT,
  All = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
};

using ColorComponentFlags =
    EnumFlagsWrapper<VkColorComponentFlags, ColorComponentFlag>;

enum class CullMode {
  None = VK_CULL_MODE_NONE,
  Front = VK_CULL_MODE_FRONT_BIT,
  Back = VK_CULL_MODE_BACK_BIT,
  FrontAndBack = VK_CULL_MODE_FRONT_AND_BACK,
};

using CullModes = EnumFlagsWrapper<VkCullModeFlags, CullMode>;

enum class PipelineDepthStencilStateCreate {
  // Provided by VK_EXT_rasterization_order_attachment_acces
  RasterizationOrderAttachmentDepthAccessExt =
      VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_EXT,
  // Provided by VK_EXT_rasterization_order_attachment_access
  RasterizationOrderAttachmentStencilAccessExt =
      VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_EXT,
  // Provided by VK_ARM_rasterization_order_attachment_access
  RasterizationOrderAttachmentDepthAccessArm =
      VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_DEPTH_ACCESS_BIT_ARM,
  // Provided by VK_ARM_rasterization_order_attachment_access
  RasterizationOrderAttachmentStencilAccessArm =
      VK_PIPELINE_DEPTH_STENCIL_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_STENCIL_ACCESS_BIT_ARM,
};

using PipelineDepthStencilStatesCreate =
    EnumFlagsWrapper<VkPipelineDepthStencilStateCreateFlags,
                     PipelineDepthStencilStateCreate>;

enum class PipelineLayoutCreateFlag {
  // Provided by VK_KHR_maintenance11 with VK_EXT_shader_object,
  // VK_EXT_graphics_pipeline_library
  IndependentSetsExt = VK_PIPELINE_LAYOUT_CREATE_INDEPENDENT_SETS_BIT_EXT,
  // Provided by VK_KHR_maintenance11 with VK_EXT_shader_object and
  // (VK_EXT_mesh_shader or VK_NV_mesh_shader)
  NoTaskShaderKhr = VK_PIPELINE_LAYOUT_CREATE_NO_TASK_SHADER_BIT_KHR,
};

using PipelineLayoutCreateFlags =
    EnumFlagsWrapper<VkPipelineLayoutCreateFlags, PipelineLayoutCreateFlag>;

enum class PipelineCreateFlag : VkFlags {
  DisableOptimization = VK_PIPELINE_CREATE_DISABLE_OPTIMIZATION_BIT,
  AllowDerivatives = VK_PIPELINE_CREATE_ALLOW_DERIVATIVES_BIT,
  Derivative = VK_PIPELINE_CREATE_DERIVATIVE_BIT,
  // Provided by VK_VERSION_1_1
  DispatchBase = VK_PIPELINE_CREATE_DISPATCH_BASE_BIT,
  // Provided by VK_VERSION_1_1
  ViewIndexFromDeviceIndex =
      VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT,
  // Provided by VK_VERSION_1_3
  FailOnPipelineCompileRequired =
      VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT,
  // Provided by VK_VERSION_1_3
  EarlyReturnOnFailure = VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT,
  // Provided by VK_VERSION_1_4
  NoProtectedAccess = VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT,
  // Provided by VK_VERSION_1_4
  ProtectedAccessOnly = VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingNoNullAnyHitShadersKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingNoNullClosestHitShadersKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingNoNullMissShadersKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingNoNullIntersectionShadersKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingSkipTrianglesKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingSkipAabbsKhr = VK_PIPELINE_CREATE_RAY_TRACING_SKIP_AABBS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingShaderGroupHandleCaptureReplayKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR,
  // Provided by VK_NV_ray_tracing
  DeferCompileNv = VK_PIPELINE_CREATE_DEFER_COMPILE_BIT_NV,
  // Provided by VK_EXT_fragment_density_map with VK_VERSION_1_3 or
  // VK_KHR_dynamic_rendering
  RenderingFragmentDensityMapAttachmentExt =
      VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT,
  // Provided by VK_KHR_fragment_shading_rate with VK_VERSION_1_3 or
  // VK_KHR_dynamic_rendering
  RenderingFragmentShadingRateAttachmentKhr =
      VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_KHR_pipeline_executable_properties
  CaptureStatisticsKhr = VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR,
  // Provided by VK_KHR_pipeline_executable_properties
  CaptureInternalRepresentationsKhr =
      VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR,
  // Provided by VK_NV_device_generated_commands
  IndirectBindableNv = VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV,
  // Provided by VK_KHR_pipeline_library
  LibraryKhr = VK_PIPELINE_CREATE_LIBRARY_BIT_KHR,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferExt = VK_PIPELINE_CREATE_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_EXT_graphics_pipeline_library
  RetainLinkTimeOptimizationInfoExt =
      VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT,
  // Provided by VK_EXT_graphics_pipeline_library
  LinkTimeOptimizationExt = VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT,
  // Provided by VK_NV_ray_tracing_motion_blur
  RayTracingAllowMotionNv = VK_PIPELINE_CREATE_RAY_TRACING_ALLOW_MOTION_BIT_NV,
  // Provided by VK_EXT_attachment_feedback_loop_layout
  ColorAttachmentFeedbackLoopExt =
      VK_PIPELINE_CREATE_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
  // Provided by VK_EXT_attachment_feedback_loop_layout
  DepthStencilAttachmentFeedbackLoopExt =
      VK_PIPELINE_CREATE_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
#ifdef VK_ENABLE_BETA_EXTENSIONS
  // Provided by VK_NV_displacement_micromap
  RayTracingDisplacementMicromapNv =
      VK_PIPELINE_CREATE_RAY_TRACING_DISPLACEMENT_MICROMAP_BIT_NV,
#endif
  // Provided by VK_KHR_opacity_micromap
  RayTracingOpacityMicromapKhr =
      VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR,
  // Provided by VK_VERSION_1_1
  // Provided by VK_KHR_device_group
  ViewIndexFromDeviceIndexKhr =
      VK_PIPELINE_CREATE_VIEW_INDEX_FROM_DEVICE_INDEX_BIT_KHR,
  // Provided by VK_KHR_device_group
  DispatchBaseKhr = VK_PIPELINE_CREATE_DISPATCH_BASE_BIT_KHR,
  // Provided by VK_EXT_fragment_density_map with VK_VERSION_1_3 or
  // VK_KHR_dynamic_rendering
  // VK_PIPELINE_RASTERIZATION_STATE_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT
  // is a legacy alias
  ZationStateCreateFragmentDensityMapAttachmentExt =
      VK_PIPELINE_RASTERIZATION_STATE_CREATE_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT,
  // Provided by VK_KHR_fragment_shading_rate with VK_VERSION_1_3 or
  // VK_KHR_dynamic_rendering
  // VK_PIPELINE_RASTERIZATION_STATE_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR
  // is a legacy alias
  ZationStateCreateFragmentShadingRateAttachmentKhr =
      VK_PIPELINE_RASTERIZATION_STATE_CREATE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_EXT_pipeline_creation_cache_control
  FailOnPipelineCompileRequiredExt =
      VK_PIPELINE_CREATE_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT_EXT,
  // Provided by VK_EXT_pipeline_creation_cache_control
  EarlyReturnOnFailureExt = VK_PIPELINE_CREATE_EARLY_RETURN_ON_FAILURE_BIT_EXT,
  // Provided by VK_EXT_opacity_micromap
  RayTracingOpacityMicromapExt =
      VK_PIPELINE_CREATE_RAY_TRACING_OPACITY_MICROMAP_BIT_EXT,
  // Provided by VK_EXT_pipeline_protected_access
  NoProtectedAccessExt = VK_PIPELINE_CREATE_NO_PROTECTED_ACCESS_BIT_EXT,
  // Provided by VK_EXT_pipeline_protected_access
  ProtectedAccessOnlyExt = VK_PIPELINE_CREATE_PROTECTED_ACCESS_ONLY_BIT_EXT,
};

using PipelineCreateFlags =
    EnumFlagsWrapper<VkPipelineCreateFlags, PipelineCreateFlag>;

enum class PipelineCreateFlag2 : VkFlags64 {
  DisableOptimization = VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT,
  AllowDerivatives = VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT,
  Derivative = VK_PIPELINE_CREATE_2_DERIVATIVE_BIT,
  ViewIndexFromDeviceIndex =
      VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT,
  DispatchBase = VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT,
  FailOnPipelineCompileRequired =
      VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT,
  EarlyReturnOnFailure = VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT,
  NoProtectedAccess = VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT,
  ProtectedAccessOnly = VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT,
  // Provided by VK_EXT_descriptor_heap
  DescriptorHeapExt = VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingSkipBuiltInPrimitivesKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_BUILT_IN_PRIMITIVES_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_EXT_opacity_micromap,
  // VK_EXT_opacity_micromap with VK_KHR_maintenance5 or VK_VERSION_1_4
  RayTracingOpacityMicromapExt =
      VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_EXT,
  // Provided by VK_NV_ray_tracing_linear_swept_spheres
  RayTracingAllowSpheresAndLinearSweptSpheresNv =
      VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_SPHERES_AND_LINEAR_SWEPT_SPHERES_BIT_NV,
  // Provided by VK_EXT_legacy_dithering with (VK_KHR_dynamic_rendering or
  // VK_VERSION_1_3) and (VK_VERSION_1_4 or VK_KHR_extended_flags or
  // VK_KHR_maintenance5)
  EnableLegacyDitheringExt =
      VK_PIPELINE_CREATE_2_ENABLE_LEGACY_DITHERING_BIT_EXT,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  DisableOptimizationKhr = VK_PIPELINE_CREATE_2_DISABLE_OPTIMIZATION_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  AllowDerivativesKhr = VK_PIPELINE_CREATE_2_ALLOW_DERIVATIVES_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  DerivativeKhr = VK_PIPELINE_CREATE_2_DERIVATIVE_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  ViewIndexFromDeviceIndexKhr =
      VK_PIPELINE_CREATE_2_VIEW_INDEX_FROM_DEVICE_INDEX_BIT_KHR,
  // Provided by VK_KHR_extended_flags, VK_KHR_maintenance5
  DispatchBaseKhr = VK_PIPELINE_CREATE_2_DISPATCH_BASE_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_NV_ray_tracing,
  // VK_KHR_maintenance5 with VK_NV_ray_tracing
  DeferCompileNv = VK_PIPELINE_CREATE_2_DEFER_COMPILE_BIT_NV,
  // Provided by VK_KHR_extended_flags with
  // VK_KHR_pipeline_executable_properties, VK_KHR_maintenance5 with
  // VK_KHR_pipeline_executable_properties
  CaptureStatisticsKhr = VK_PIPELINE_CREATE_2_CAPTURE_STATISTICS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with
  // VK_KHR_pipeline_executable_properties, VK_KHR_maintenance5 with
  // VK_KHR_pipeline_executable_properties
  CaptureInternalRepresentationsKhr =
      VK_PIPELINE_CREATE_2_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_VERSION_1_3 or
  // VK_EXT_pipeline_creation_cache_control, VK_KHR_maintenance5 with
  // VK_VERSION_1_3 or VK_EXT_pipeline_creation_cache_control
  FailOnPipelineCompileRequiredKhr =
      VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_VERSION_1_3 or
  // VK_EXT_pipeline_creation_cache_control, VK_KHR_maintenance5 with
  // VK_VERSION_1_3 or VK_EXT_pipeline_creation_cache_control
  EarlyReturnOnFailureKhr =
      VK_PIPELINE_CREATE_2_EARLY_RETURN_ON_FAILURE_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_EXT_graphics_pipeline_library,
  // VK_KHR_maintenance5 with VK_EXT_graphics_pipeline_library
  LinkTimeOptimizationExt = VK_PIPELINE_CREATE_2_LINK_TIME_OPTIMIZATION_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_graphics_pipeline_library,
  // VK_KHR_maintenance5 with VK_EXT_graphics_pipeline_library
  RetainLinkTimeOptimizationInfoExt =
      VK_PIPELINE_CREATE_2_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_KHR_pipeline_library,
  // VK_KHR_maintenance5 with VK_KHR_pipeline_library
  LibraryKhr = VK_PIPELINE_CREATE_2_LIBRARY_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingSkipTrianglesKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_TRIANGLES_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingSkipAabbsKhr = VK_PIPELINE_CREATE_2_RAY_TRACING_SKIP_AABBS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingNoNullAnyHitShadersKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_ANY_HIT_SHADERS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingNoNullClosestHitShadersKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_CLOSEST_HIT_SHADERS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingNoNullMissShadersKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_MISS_SHADERS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingNoNullIntersectionShadersKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_NO_NULL_INTERSECTION_SHADERS_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_KHR_ray_tracing_pipeline,
  // VK_KHR_maintenance5 with VK_KHR_ray_tracing_pipeline
  RayTracingShaderGroupHandleCaptureReplayKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_SHADER_GROUP_HANDLE_CAPTURE_REPLAY_BIT_KHR,
  // Provided by VK_KHR_extended_flags with VK_NV_device_generated_commands,
  // VK_KHR_maintenance5 with VK_NV_device_generated_commands
  IndirectBindableNv = VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_NV,
  // Provided by VK_KHR_extended_flags with VK_NV_ray_tracing_motion_blur,
  // VK_KHR_maintenance5 with VK_NV_ray_tracing_motion_blur
  RayTracingAllowMotionNv =
      VK_PIPELINE_CREATE_2_RAY_TRACING_ALLOW_MOTION_BIT_NV,
  // Provided by VK_KHR_extended_flags with (VK_KHR_dynamic_rendering or
  // VK_VERSION_1_3) and VK_KHR_fragment_shading_rate, VK_KHR_maintenance5 with
  // (VK_KHR_dynamic_rendering or VK_VERSION_1_3) and
  // VK_KHR_fragment_shading_rate
  RenderingFragmentShadingRateAttachmentKhr =
      VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_KHR_extended_flags with (VK_KHR_dynamic_rendering or
  // VK_VERSION_1_3) and VK_EXT_fragment_density_map, VK_KHR_maintenance5 with
  // (VK_KHR_dynamic_rendering or VK_VERSION_1_3) and
  // VK_EXT_fragment_density_map
  RenderingFragmentDensityMapAttachmentExt =
      VK_PIPELINE_CREATE_2_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT,
  // Provided by VK_KHR_extended_flags with
  // VK_EXT_attachment_feedback_loop_layout, VK_KHR_maintenance5 with
  // VK_EXT_attachment_feedback_loop_layout
  ColorAttachmentFeedbackLoopExt =
      VK_PIPELINE_CREATE_2_COLOR_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
  // Provided by VK_KHR_extended_flags with
  // VK_EXT_attachment_feedback_loop_layout, VK_KHR_maintenance5 with
  // VK_EXT_attachment_feedback_loop_layout
  DepthStencilAttachmentFeedbackLoopExt =
      VK_PIPELINE_CREATE_2_DEPTH_STENCIL_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
  // Provided by VK_KHR_maintenance5 with VK_VERSION_1_4 or
  // VK_EXT_pipeline_protected_access
  NoProtectedAccessExt = VK_PIPELINE_CREATE_2_NO_PROTECTED_ACCESS_BIT_EXT,
  // Provided by VK_KHR_maintenance5 with VK_VERSION_1_4 or
  // VK_EXT_pipeline_protected_access
  ProtectedAccessOnlyExt = VK_PIPELINE_CREATE_2_PROTECTED_ACCESS_ONLY_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_EXT_descriptor_buffer,
  // VK_KHR_maintenance5 with VK_EXT_descriptor_buffer
  DescriptorBufferExt = VK_PIPELINE_CREATE_2_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_KHR_extended_flags with VK_ARM_pipeline_opacity_micromap,
  // VK_KHR_maintenance5 with VK_ARM_pipeline_opacity_micromap,
  // VK_ARM_pipeline_opacity_micromap
  DisallowOpacityMicromapArm =
      VK_PIPELINE_CREATE_2_DISALLOW_OPACITY_MICROMAP_BIT_ARM,
  // Provided by VK_KHR_maintenance5 with VK_ARM_shader_instrumentation,
  // VK_ARM_shader_instrumentation
  InstrumentShadersArm = VK_PIPELINE_CREATE_2_INSTRUMENT_SHADERS_BIT_ARM,
  // Provided by VK_KHR_pipeline_binary
  CaptureDataKhr = VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR,
  // Provided by VK_EXT_device_generated_commands
  IndirectBindableExt = VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT,
  // Provided by VK_VALVE_fragment_density_map_layered
  PerLayerFragmentDensityValve =
      VK_PIPELINE_CREATE_2_PER_LAYER_FRAGMENT_DENSITY_BIT_VALVE,
  // Provided by VK_KHR_opacity_micromap with VK_VERSION_1_4 or
  // VK_KHR_extended_flags or VK_KHR_maintenance5
  RayTracingOpacityMicromapKhr =
      VK_PIPELINE_CREATE_2_RAY_TRACING_OPACITY_MICROMAP_BIT_KHR,
  // Provided by VK_KHR_opacity_micromap with VK_VERSION_1_4 or
  // VK_KHR_extended_flags or VK_KHR_maintenance5
  OpacityMicromapDisallowMixedSpecialIndexKhr =
      VK_PIPELINE_CREATE_2_OPACITY_MICROMAP_DISALLOW_MIXED_SPECIAL_INDEX_BIT_KHR,
  // Provided by VK_EXT_shader_64bit_indexing
  Create64IndexingExt = VK_PIPELINE_CREATE_2_64_BIT_INDEXING_BIT_EXT,

};

using PipelineCreateFlags2 =
    EnumFlagsWrapper<VkPipelineCreateFlags, PipelineCreateFlag2>;

enum class PipelineBindPoint {
  Graphics = VK_PIPELINE_BIND_POINT_GRAPHICS,
  Compute = VK_PIPELINE_BIND_POINT_COMPUTE,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingKhr = VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR,
  // Provided by VK_HUAWEI_subpass_shading
  SubpassShadingHuawei = VK_PIPELINE_BIND_POINT_SUBPASS_SHADING_HUAWEI,
  // Provided by VK_ARM_data_graph
  DataGraphArm = VK_PIPELINE_BIND_POINT_DATA_GRAPH_ARM,
  // Provided by VK_NV_ray_tracing
  RayTracingNv = VK_PIPELINE_BIND_POINT_RAY_TRACING_NV,
};

enum class PipelineStage {
  TopOfPipe = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
  DrawIndirect = VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT,
  VertexInput = VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
  VertexShader = VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
  TessellationControlShader = VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT,
  TessellationEvaluationShader =
      VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT,
  GeometryShader = VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT,
  FragmentShader = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
  EarlyFragmentTests = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
  LateFragmentTests = VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
  ColorAttachmentOutput = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
  ComputeShader = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
  Transfer = VK_PIPELINE_STAGE_TRANSFER_BIT,
  BottomOfPipe = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
  Host = VK_PIPELINE_STAGE_HOST_BIT,
  AllGraphics = VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
  AllCommands = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
  // Provided by VK_VERSION_1_3
  None = VK_PIPELINE_STAGE_NONE,
  // Provided by VK_EXT_transform_feedback
  TransformFeedbackExt = VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT,
  // Provided by VK_EXT_conditional_rendering
  ConditionalRenderingExt = VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT,
  // Provided by VK_KHR_acceleration_structure
  AccelerationStructureBuildKhr =
      VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  RayTracingShaderKhr = VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR,
  // Provided by VK_EXT_fragment_density_map
  FragmentDensityProcessExt =
      VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT,
  // Provided by VK_KHR_fragment_shading_rate
  FragmentShadingRateAttachmentKhr =
      VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_EXT_mesh_shader
  TaskShaderExt = VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT,
  // Provided by VK_EXT_mesh_shader
  MeshShaderExt = VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT,
  // Provided by VK_EXT_device_generated_commands
  CommandPreprocessExt = VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_EXT,
  // Provided by VK_NV_shading_rate_image
  ShadingRateImageNv = VK_PIPELINE_STAGE_SHADING_RATE_IMAGE_BIT_NV,
  // Provided by VK_NV_ray_tracing
  RayTracingShaderNv = VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_NV,
  // Provided by VK_NV_ray_tracing
  AccelerationStructureBuildNv =
      VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_NV,
  // Provided by VK_NV_mesh_shader
  TaskShaderNv = VK_PIPELINE_STAGE_TASK_SHADER_BIT_NV,
  // Provided by VK_NV_mesh_shader
  MeshShaderNv = VK_PIPELINE_STAGE_MESH_SHADER_BIT_NV,
  // Provided by VK_NV_device_generated_commands
  CommandPreprocessNv = VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_NV,
  // Provided by VK_KHR_synchronization2
  NoneKhr = VK_PIPELINE_STAGE_NONE_KHR,
};

using PipelineStages = EnumFlagsWrapper<VkPipelineStageFlags, PipelineStage>;

enum class PipelineStage2 : VkFlags64 {
  None = VK_PIPELINE_STAGE_2_NONE,
  TopOfPipe = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
  DrawIndirect = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
  VertexInput = VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT,
  VertexShader = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT,
  TessellationControlShader =
      VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT,
  TessellationEvaluationShader =
      VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT,
  GeometryShader = VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT,
  FragmentShader = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
  EarlyFragmentTests = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT,
  LateFragmentTests = VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
  ColorAttachmentOutput = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
  ComputeShader = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
  AllTransfer = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
  Transfer = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
  BottomOfPipe = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT,
  Host = VK_PIPELINE_STAGE_2_HOST_BIT,
  AllGraphics = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT,
  AllCommands = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
  Copy = VK_PIPELINE_STAGE_2_COPY_BIT,
  Resolve = VK_PIPELINE_STAGE_2_RESOLVE_BIT,
  Blit = VK_PIPELINE_STAGE_2_BLIT_BIT,
  Clear = VK_PIPELINE_STAGE_2_CLEAR_BIT,
  IndexInput = VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT,
  VertexAttributeInput = VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT,
  PreRasterizationShaders = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT,
  // Provided by VK_KHR_video_decode_queue
  VideoDecodeKhr = VK_PIPELINE_STAGE_2_VIDEO_DECODE_BIT_KHR,
  // Provided by VK_KHR_video_encode_queue
  VideoEncodeKhr = VK_PIPELINE_STAGE_2_VIDEO_ENCODE_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  NoneKhr = VK_PIPELINE_STAGE_2_NONE_KHR,
  // Provided by VK_KHR_synchronization2
  TopOfPipeKhr = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  DrawIndirectKhr = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  VertexInputKhr = VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  VertexShaderKhr = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  TessellationControlShaderKhr =
      VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  TessellationEvaluationShaderKhr =
      VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  GeometryShaderKhr = VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  FragmentShaderKhr = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  EarlyFragmentTestsKhr = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  LateFragmentTestsKhr = VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  ColorAttachmentOutputKhr =
      VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  ComputeShaderKhr = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  AllTransferKhr = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  TransferKhr = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  BottomOfPipeKhr = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  HostKhr = VK_PIPELINE_STAGE_2_HOST_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  AllGraphicsKhr = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  AllCommandsKhr = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  CopyKhr = VK_PIPELINE_STAGE_2_COPY_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  ResolveKhr = VK_PIPELINE_STAGE_2_RESOLVE_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  BlitKhr = VK_PIPELINE_STAGE_2_BLIT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  ClearKhr = VK_PIPELINE_STAGE_2_CLEAR_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  IndexInputKhr = VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  VertexAttributeInputKhr = VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT_KHR,
  // Provided by VK_KHR_synchronization2
  PreRasterizationShadersKhr =
      VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT_KHR,
  // Provided by VK_KHR_synchronization2 with VK_EXT_transform_feedback
  TransformFeedbackExt = VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT,
  // Provided by VK_KHR_synchronization2 with VK_EXT_conditional_rendering
  ConditionalRenderingExt = VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT,
  // Provided by VK_KHR_synchronization2 with VK_NV_device_generated_commands
  CommandPreprocessNv = VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_NV,
  // Provided by VK_KHR_synchronization2 with VK_EXT_device_generated_commands
  CommandPreprocessExt = VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT,
  // Provided by VK_KHR_fragment_shading_rate with VK_KHR_synchronization2
  FragmentShadingRateAttachmentKhr =
      VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
  // Provided by VK_KHR_synchronization2 with VK_NV_shading_rate_image
  ShadingRateImageNv = VK_PIPELINE_STAGE_2_SHADING_RATE_IMAGE_BIT_NV,
  // Provided by VK_KHR_acceleration_structure with VK_KHR_synchronization2
  AccelerationStructureBuildKhr =
      VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline with VK_KHR_synchronization2
  RayTracingShaderKhr = VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR,
  // Provided by VK_KHR_synchronization2 with VK_NV_ray_tracing
  RayTracingShaderNv = VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_NV,
  // Provided by VK_KHR_synchronization2 with VK_NV_ray_tracing
  AccelerationStructureBuildNv =
      VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_NV,
  // Provided by VK_KHR_synchronization2 with VK_EXT_fragment_density_map
  FragmentDensityProcessExt =
      VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT,
  // Provided by VK_KHR_synchronization2 with VK_NV_mesh_shader
  TaskShaderNv = VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_NV,
  // Provided by VK_KHR_synchronization2 with VK_NV_mesh_shader
  MeshShaderNv = VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_NV,
  // Provided by VK_KHR_synchronization2 with VK_EXT_mesh_shader
  TaskShaderExt = VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT,
  // Provided by VK_KHR_synchronization2 with VK_EXT_mesh_shader
  MeshShaderExt = VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT,
  // Provided by VK_HUAWEI_subpass_shading
  SubpassShaderHuawei = VK_PIPELINE_STAGE_2_SUBPASS_SHADER_BIT_HUAWEI,
  // Provided by VK_HUAWEI_subpass_shading
  // VK_PIPELINE_STAGE_2_SUBPASS_SHADING_BIT_HUAWEI is a legacy alias
  SubpassShadingHuawei = VK_PIPELINE_STAGE_2_SUBPASS_SHADING_BIT_HUAWEI,
  // Provided by VK_HUAWEI_invocation_mask
  InvocationMaskHuawei = VK_PIPELINE_STAGE_2_INVOCATION_MASK_BIT_HUAWEI,
  // Provided by VK_KHR_ray_tracing_maintenance1 with VK_KHR_synchronization2 or
  // VK_VERSION_1_3
  AccelerationStructureCopyKhr =
      VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR,
  // Provided by VK_EXT_opacity_micromap
  MicromapBuildExt = VK_PIPELINE_STAGE_2_MICROMAP_BUILD_BIT_EXT,
  // Provided by VK_HUAWEI_cluster_culling_shader
  ClusterCullingShaderHuawei =
      VK_PIPELINE_STAGE_2_CLUSTER_CULLING_SHADER_BIT_HUAWEI,
  // Provided by VK_NV_optical_flow
  OpticalFlowNv = VK_PIPELINE_STAGE_2_OPTICAL_FLOW_BIT_NV,
  // Provided by VK_NV_cooperative_vector
  ConvertCooperativeVectorMatrixNv =
      VK_PIPELINE_STAGE_2_CONVERT_COOPERATIVE_VECTOR_MATRIX_BIT_NV,
  // Provided by VK_ARM_data_graph
  DataGraphArm = VK_PIPELINE_STAGE_2_DATA_GRAPH_BIT_ARM,
  // Provided by VK_KHR_copy_memory_indirect
  CopyIndirectKhr = VK_PIPELINE_STAGE_2_COPY_INDIRECT_BIT_KHR,
  // Provided by VK_EXT_memory_decompression
  MemoryDecompressionExt = VK_PIPELINE_STAGE_2_MEMORY_DECOMPRESSION_BIT_EXT,
};

using PipelineStages2 = EnumFlagsWrapper<VkPipelineStageFlags2, PipelineStage2>;

enum class ShaderStage {
  Vertex = VK_SHADER_STAGE_VERTEX_BIT,
  TessellationControl = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT,
  TessellationEvaluation = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT,
  Geometry = VK_SHADER_STAGE_GEOMETRY_BIT,
  Fragment = VK_SHADER_STAGE_FRAGMENT_BIT,
  Compute = VK_SHADER_STAGE_COMPUTE_BIT,
  AllGraphics = VK_SHADER_STAGE_ALL_GRAPHICS,
  All = VK_SHADER_STAGE_ALL,
  // Provided by VK_KHR_ray_tracing_pipeline
  RaygenKhr = VK_SHADER_STAGE_RAYGEN_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  AnyHitKhr = VK_SHADER_STAGE_ANY_HIT_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  ClosestHitKhr = VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  MissKhr = VK_SHADER_STAGE_MISS_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  IntersectionKhr = VK_SHADER_STAGE_INTERSECTION_BIT_KHR,
  // Provided by VK_KHR_ray_tracing_pipeline
  CallableKhr = VK_SHADER_STAGE_CALLABLE_BIT_KHR,
  // Provided by VK_EXT_mesh_shader
  TaskExt = VK_SHADER_STAGE_TASK_BIT_EXT,
  // Provided by VK_EXT_mesh_shader
  MeshExt = VK_SHADER_STAGE_MESH_BIT_EXT,
  // Provided by VK_HUAWEI_subpass_shading
  SubpassShadingHuawei = VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI,
  // Provided by VK_HUAWEI_cluster_culling_shader
  ClusterCullingHuawei = VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI,
  // Provided by VK_NV_ray_tracing
  RaygenNv = VK_SHADER_STAGE_RAYGEN_BIT_NV,
  // Provided by VK_NV_ray_tracing
  AnyHitNv = VK_SHADER_STAGE_ANY_HIT_BIT_NV,
  // Provided by VK_NV_ray_tracing
  ClosestHitNv = VK_SHADER_STAGE_CLOSEST_HIT_BIT_NV,
  // Provided by VK_NV_ray_tracing
  MissNv = VK_SHADER_STAGE_MISS_BIT_NV,
  // Provided by VK_NV_ray_tracing
  IntersectionNv = VK_SHADER_STAGE_INTERSECTION_BIT_NV,
  // Provided by VK_NV_ray_tracing
  CallableNv = VK_SHADER_STAGE_CALLABLE_BIT_NV,
  // Provided by VK_NV_mesh_shader
  TaskNv = VK_SHADER_STAGE_TASK_BIT_NV,
  // Provided by VK_NV_mesh_shader
  MeshNv = VK_SHADER_STAGE_MESH_BIT_NV,
};

using ShaderStages = EnumFlagsWrapper<VkShaderStageFlags, ShaderStage>;

enum class PipelineShaderStageCreateFlag {
  // Provided by VK_VERSION_1_3
  AllowVaryingSubgroupSize =
      VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT,
  // Provided by VK_VERSION_1_3
  RequireFullSubgroups =
      VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT,
  // Provided by VK_EXT_subgroup_size_control
  AllowVaryingSubgroupSizeExt =
      VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT,
  // Provided by VK_EXT_subgroup_size_control
  RequireFullSubgroupsExt =
      VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT_EXT,
};

using PipelineShaderStageCreateFlags =
    EnumFlagsWrapper<VkPipelineShaderStageCreateFlags,
                     PipelineShaderStageCreateFlag>;

enum class PolygonMode {
  Fill = VK_POLYGON_MODE_FILL,
  Line = VK_POLYGON_MODE_LINE,
  Point = VK_POLYGON_MODE_POINT,
  // Provided by VK_NV_fill_rectangle
  FillRectangleNv = VK_POLYGON_MODE_FILL_RECTANGLE_NV,
};

enum class PrimitiveTopology {
  PointList = VK_PRIMITIVE_TOPOLOGY_POINT_LIST,
  LineList = VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
  LineStrip = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP,
  TriangleList = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
  TriangleStrip = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP,
  TriangleFan = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN,
  LineListWithAdjacency = VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY,
  LineStripWithAdjacency = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY,
  TriangleListWithAdjacency =
      VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY,
  TriangleStripWithAdjacency =
      VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY,
  PatchList = VK_PRIMITIVE_TOPOLOGY_PATCH_LIST,

};

/****************************************************************************************************************
  Descriptor flags
 *****************************************************************************************************************/

enum class DescriptorPoolCreateFlag {
  FreeDescriptorSet = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
  // Provided by VK_VERSION_1_2
  UpdateAfterBind = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT,
  // Provided by VK_EXT_mutable_descriptor_type
  HostOnlyExt = VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_EXT,
  // Provided by VK_NV_descriptor_pool_overallocation
  AllowOverallocationSetsNv =
      VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_SETS_BIT_NV,
  // Provided by VK_NV_descriptor_pool_overallocation
  AllowOverallocationPoolsNv =
      VK_DESCRIPTOR_POOL_CREATE_ALLOW_OVERALLOCATION_POOLS_BIT_NV,
  // Provided by VK_EXT_descriptor_indexing
  UpdateAfterBindExt = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT_EXT,
  // Provided by VK_VALVE_mutable_descriptor_type
  HostOnlyValve = VK_DESCRIPTOR_POOL_CREATE_HOST_ONLY_BIT_VALVE,
};

using DescriptorPoolCreateFlags =
    EnumFlagsWrapper<VkDescriptorPoolCreateFlags, DescriptorPoolCreateFlag>;

enum class DescriptorType {
  Sampler = VK_DESCRIPTOR_TYPE_SAMPLER,
  CombinedImageSampler = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
  SampledImage = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
  StorageImage = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
  UniformTexelBuffer = VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER,
  StorageTexelBuffer = VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER,
  UniformBuffer = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
  StorageBuffer = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
  UniformBufferDynamic = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC,
  StorageBufferDynamic = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC,
  InputAttachment = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
  // Provided by VK_VERSION_1_3
  InlineUniformBlock = VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK,
  // Provided by VK_KHR_acceleration_structure
  AccelerationStructureKhr = VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,
  // Provided by VK_NV_ray_tracing
  AccelerationStructureNv = VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV,
  // Provided by VK_QCOM_image_processing
  SampleWeightImageQcom = VK_DESCRIPTOR_TYPE_SAMPLE_WEIGHT_IMAGE_QCOM,
  // Provided by VK_QCOM_image_processing
  BlockMatchImageQcom = VK_DESCRIPTOR_TYPE_BLOCK_MATCH_IMAGE_QCOM,
  // Provided by VK_ARM_tensors
  TensorArm = VK_DESCRIPTOR_TYPE_TENSOR_ARM,
  // Provided by VK_EXT_mutable_descriptor_type
  MutableExt = VK_DESCRIPTOR_TYPE_MUTABLE_EXT,
  // Provided by VK_NV_partitioned_acceleration_structure
  PartitionedAccelerationStructureNv =
      VK_DESCRIPTOR_TYPE_PARTITIONED_ACCELERATION_STRUCTURE_NV,
  // Provided by VK_EXT_inline_uniform_block
  InlineUniformBlockExt = VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK_EXT,
  // Provided by VK_VALVE_mutable_descriptor_type
  MutableValve = VK_DESCRIPTOR_TYPE_MUTABLE_VALVE,
};

enum class DescriptorSetLayoutCreateFlag {
  // Provided by VK_VERSION_1_2
  UpdateAfterBindPool =
      VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT,
  // Provided by VK_VERSION_1_4
  PushDescriptor = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT,
  // Provided by VK_EXT_descriptor_buffer
  DescriptorBufferExt =
      VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT,
  // Provided by VK_EXT_descriptor_buffer
  EmbeddedImmutableSamplersExt =
      VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT,
  // Provided by VK_NV_device_generated_commands_compute
  IndirectBindableNv = VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV,
  // Provided by VK_EXT_mutable_descriptor_type
  HostOnlyPoolExt = VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT,
  // Provided by VK_NV_per_stage_descriptor_set
  PerStageNv = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV,
  // Provided by VK_KHR_push_descriptor
  PushDescriptorKhr = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR,
  // Provided by VK_EXT_descriptor_indexing
  UpdateAfterBindPoolExt =
      VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT_EXT,
  // Provided by VK_VALVE_mutable_descriptor_type
  HostOnlyPoolValve = VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_VALVE,
};

using DescriptorSetLayoutCreateFlags =
    EnumFlagsWrapper<VkDescriptorSetLayoutCreateFlags,
                     DescriptorSetLayoutCreateFlag>;

} // namespace mjt::vk