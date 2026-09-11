#pragma once

#include "backend/vk/allocator.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/swapchain.hpp"
#include "backend/vk/swapchain_image.hpp"
#include "backend/vk/vk_utils.hpp"
#include "backend/vulkan_backend.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_utils/result.hpp"
namespace mjt {

struct EngineCore {
  vk::DestroyerFromDevice manager;
  vk::HandleRef<VkSurfaceKHR> surface;
  vk::Swapchain swapchain;
  vk::SwapchainCreateInfo swapchain_infos;
  vk::SwapchainImageCollection swapchain_images;

  vk::Allocator allocator;

  struct CreationError : public IError {

#define CREATE_VULKAN_ERROR_SUB_TYPE(struct_name, message)                     \
  struct struct_name : public IError {                                         \
    vk::Error error;                                                           \
                                                                               \
    [[nodiscard]] auto to_string() const -> std::string override {             \
      return std::format(message, error);                                      \
    }                                                                          \
                                                                               \
    struct_name(vk::Error error) : error(std::move(error)) {}                  \
  };                                                                           \
  CreationError(struct_name&& err) : inner(std::move(err)) {}

    CREATE_VULKAN_ERROR_SUB_TYPE(
        SwapchainImageAcquisitionError,
        "Could not get the swapchain image collection : {}");

    CREATE_VULKAN_ERROR_SUB_TYPE(AllocatorInitError,
                                 "could not init the vulkan allocator : {}");

    struct SwapchainInitError : public IError {
      using Inner = std::variant<vk::Error, SdlError>;

      Inner error;
      SwapchainInitError(vk::Error error) : error(std::move(error)) {}
      SwapchainInitError(SdlError error) : error(std::move(error)) {}

      [[nodiscard]] auto to_string() const -> std::string override {
        return std::visit(
            [](const auto& err) -> auto {
              return std::format("could not init the vulkan swapchain : {}",
                                 err);
            },
            error);
      }
    };

#undef CREATE_VULKAN_ERROR_SUB_TYPE

    using Inner =
        std::variant<SwapchainInitError, SwapchainImageAcquisitionError,
                     AllocatorInitError>;
    Inner inner;

  public:
    [[nodiscard]] auto to_string() const -> std::string override {
      return std::visit(
          [](const auto& error) -> auto {
            return std::format("Backend creation error : {}", error);
          },
          inner);
    }
    CreationError(SwapchainInitError&& err) : inner(std::move(err)) {}
  };

  static auto create(vk::Backend& backend, SdlSurface& surface)
      -> Result<EngineCore, CreationError> {

    // Init the swapchain

    using SwapchainErr = CreationError::SwapchainInitError;

    auto surface_format = backend.choose_swapchain_format().surfaceFormat;
    auto extent_res = backend.chose_swapchain_extent(surface);
    if (!extent_res)
      return {{std::move(extent_res.unwrap_err())}};

    vk::SwapchainCreateInfo infos{
        .flags = {},
        .min_img_count = backend.choose_swapchain_min_image_count(),
        .img_format = static_cast<vk::Format>(surface_format.format),
        .color_space = static_cast<vk::ColorSpace>(surface_format.colorSpace),
        .extent = extent_res.unwrap(),
        .present_mode = backend.choose_swapchai_present_mode(),
        .image_usages = {vk::ImageUsageFlag::TransferDst,
                         vk::ImageUsageFlag::ColorAttachment}};

    auto swapchain_ret = vk::Swapchain::create(backend.get_device_manager(),
                                               backend.get_surface(), infos);

    if (!swapchain_ret)
      return {SwapchainErr{std::move(swapchain_ret.unwrap_err())}};

    auto& swapchain = swapchain_ret.unwrap();

    // Init swapchain images

    using SwapchainImageErr = CreationError::SwapchainImageAcquisitionError;

    auto swapchain_img_collection_res = vk::SwapchainImageCollection::create(
        backend.get_device_manager(), swapchain, infos.img_format);
    if (!swapchain_img_collection_res)
      return {SwapchainImageErr{
          std::move(swapchain_img_collection_res.unwrap_err())}};

    auto& swapchain_img_collection = swapchain_img_collection_res.unwrap();

    // Allocator

    using AlocatorErr = CreationError::AllocatorInitError;

    auto allocator_res = backend.create_allocator();
    if (!allocator_res)
      return {AlocatorErr{allocator_res.unwrap_err()}};

    auto& allocator = allocator_res.unwrap();

    return EngineCore{
        .manager = backend.get_device_manager(),
        .surface = backend.get_surface(),
        .swapchain = std::move(swapchain),
        .swapchain_infos = infos,
        .swapchain_images = std::move(swapchain_img_collection),
        .allocator = std::move(allocator),
    };
  }

  auto resize_swapchain(U32Vec2 new_size) -> vk::VulkanResult<> {
    this->swapchain_infos.old_swapchain = swapchain;
    this->swapchain_infos.extent = new_size;

    auto swapchain_res =
        vk::Swapchain::create(manager, surface, swapchain_infos);
    if (!swapchain_res)
      return std::move(swapchain_res.unwrap_err());
    swapchain = std::move(swapchain_res.unwrap());

    auto swapchain_img_collection_res = vk::SwapchainImageCollection::create(
        manager, swapchain, swapchain_infos.img_format);
    if (!swapchain_img_collection_res)
      return {std::move(swapchain_img_collection_res.unwrap_err())};
    this->swapchain_images = std::move(swapchain_img_collection_res.unwrap());

    return vk::Ok{};
  }
};

} // namespace mjt