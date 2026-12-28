#pragma once

#include <format>
#include <memory>

#include "backend/vk/enums.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/image_view.hpp"
#include "backend/vk/sampler.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/resource_manager.hpp"
#include "image/image.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/result.hpp"
namespace mjt {

enum class Wrapping { Repeat, MirroredRepeat, ClampToEdge, ClampToBorder };
enum class Filtering { Nearest, Linear };
using vk::Format;
using vk::ImageAspectFlag;
using vk::ImageAspectFlags;

struct Texture {
  std::shared_ptr<vk::Image> image;

  U32Vec2 extent;
  Format format;
  Wrapping wrapping = Wrapping::Repeat;
  Filtering min_filtering = Filtering::Linear,
            mag_filtering = Filtering::Linear;
  ImageAspectFlags aspects = ImageAspectFlag::Color;
};

struct TextureResourceParams {
  vk::Image::CreateInfos image_infos;
  vk::ImageView::CreateInfos view_infos;
  vk::Sampler::CreateInfo sampler_infos;
};

struct TextureResource : public IResource {
  vk::Image image;
  vk::ImageView view;
  vk::Sampler sampler;

  TextureResource(vk::Image&& image_, vk::ImageView&& view_,
                  vk::Sampler&& sampler_)
      : image{std::move(image_)}, view{std::move(view_)},
        sampler{std::move(sampler_)} {}

  static auto create(vk::DestroyerFromDevice manager,
                     vk::HandleRef<VmaAllocator> allocator,
                     const TextureResourceParams& params,
                     const std::span<const uint8_t> image_data)
      -> vk::VulkanResult<TextureResource> {
    using R = vk::VulkanResult<TextureResource>;

    auto image_res = vk::Image::create(allocator, params.image_infos);
    if (!image_res)
      return R::Err{image_res.unwrap_err()};

    auto view_res = vk::ImageView::create(
        manager, image_res.unwrap().ref().image_ref(), params.view_infos);
    if (!view_res)
      return R::Err{view_res.unwrap_err()};

    auto sampler_res = vk::Sampler::create(manager, params.sampler_infos);
    if (!sampler_res)
      return R::Err{sampler_res.unwrap_err()};

    auto write_res =
        image_res.unwrap().write(manager.device, image_data,
                                 {.aspectMask = params.view_infos.aspects,
                                  .mipLevel = 0,
                                  .baseArrayLayer = 0,
                                  .layerCount = 1});
    if (!write_res)
      return R::Err{write_res.unwrap_err()};

    return TextureResource{std::move(image_res.unwrap()),
                           std::move(view_res.unwrap()),
                           std::move(sampler_res.unwrap())};
  }

  using CPUImageLoadError =
      VariantError<CPUImage::CreationError, CouldNotOpenFile>;

  struct MismatchFormatError : public IError {
    ImageFormat loaded_format;
    vk::Format gpu_format;

    MismatchFormatError(ImageFormat loaded_format_, vk::Format gpu_format_)
        : loaded_format{loaded_format_}, gpu_format{gpu_format_} {}

    [[nodiscard]] auto to_string() const -> std::string override {

      const char* loaded_format_char = "Unknow";
      switch (loaded_format) {

      case ImageFormat::R:
        loaded_format_char = "R";
        break;
      case ImageFormat::RA:
        loaded_format_char = "RA";
        break;
      case ImageFormat::RGB:
        loaded_format_char = "RGB";
        break;
      case ImageFormat::RGBA:
        loaded_format_char = "RGBA";
        break;
      }
      return std::format(
          "Loaded format : {} and ask for texture of format {:x}",
          loaded_format_char, static_cast<uint32_t>(gpu_format));
    }
  };
  static auto
  create(vk::DestroyerFromDevice manager, vk::HandleRef<VmaAllocator> allocator,
         const TextureResourceParams& params, std::filesystem::path path)
      -> Result<TextureResource, VariantError<CPUImageLoadError, vk::Error>> {
    using R =
        Result<TextureResource, VariantError<CPUImageLoadError, vk::Error>>;

    auto load_res = CPUImage::create(path);
    if (!load_res)
      return R::Err(load_res.unwrap_err());

    auto& loaded = load_res.unwrap();
    auto data = loaded.get_data();

    auto res = create(manager, allocator, params, data);
    if (!res)
      return {res.unwrap_err()};
    else
      return std::move(res.unwrap());
  }

  static auto
  create_2d(vk::DestroyerFromDevice manager,
            vk::HandleRef<VmaAllocator> allocator, const CPUImage& image,
            vk::Sampler::CreateInfo sampler_infos,
            vk::ImageAspectFlags aspects = vk::ImageAspectFlag::Color) -> auto {
    auto data = image.get_data();
    auto cpu_format = image.get_format();
    auto extent = image.get_size();

    vk::Format gpu_format;
    switch (cpu_format) {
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

    vk::Image::CreateInfos image_infos{
        .img_flags = vk::ImageCreateFlags{},
        .type = vk::ImageType::Type2d,
        .format = gpu_format,
        .extent = static_cast<U32Vec3>(extent),
        .mip_level = 1,
        .array_layers = 1,
        .sample_count = vk::SampleCount::Count1,
        .tilling = {},
        .image_usage = {vk::ImageUsageFlag::Sampled,
                        vk::ImageUsageFlag::HostTransferExt,
                        vk::ImageUsageFlag::TransferDst},
        .init_layout = vk::ImageLayout::Undefined,
        .allocation_flags = {},
    };

    vk::ImageView::CreateInfos view_infos{
        .view_type = vk::ImageViewType::Type2D,
        .format = gpu_format,
        .aspects = aspects,
        .base_mip_level = 0,
        .level_count = 1,
    };

    return create(manager, allocator,
                  {.image_infos = image_infos,
                   .view_infos = view_infos,
                   .sampler_infos = sampler_infos},
                  data);
  }

  //== Methods ==//

  [[nodiscard]] auto get_extent() const -> U32Vec3 {
    return image.get_extent();
  }
  [[nodiscard]] auto get_width() const -> uint32_t {
    return image.get_extent().x;
  }
  [[nodiscard]] auto get_height() const -> uint32_t {
    return image.get_extent().y;
  }
  [[nodiscard]] auto get_depth() const -> uint32_t {
    return image.get_extent().z;
  }

  auto write(const std::span<const uint8_t> src,
             vk::ImageAspectFlags aspect_mask = vk::ImageAspectFlag::Color)
      -> vk::VulkanResult<> {

    return image.write(view.get_destroyer().device, src,
                       {.aspectMask = aspect_mask,
                        .mipLevel = 0,
                        .baseArrayLayer = 0,
                        .layerCount = 1});
  }
};

} // namespace mjt