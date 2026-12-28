#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <utility>
#include <variant>

#define VK_NO_PROTOTYPE
#include <volk/volk.h>
#include <vulkan/vulkan_core.h>

#include <VkBootstrap.h>

#include "backend/surface.hpp"
#include "backend/vk/allocator.hpp"
#include "backend/vk/device.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/queue_pool.hpp"
#include "backend/vk/vk_utils.hpp"
#include "backend/vulkan_backend_params.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/result.hpp"
#include "surface.hpp"

namespace mjt::vk {

class Backend {
public:
  struct DebugData {
    bool throw_on_error = true;
  };

private:
  //== Attributes ==//
  static constexpr VkAllocationCallbacks* alloc_callbacks{nullptr};
  VkInstance instance = VK_NULL_HANDLE;
  VkDebugUtilsMessengerEXT debug_messenger = VK_NULL_HANDLE;
  std::unique_ptr<DebugData> debug_data;
  uint32_t api_version;

  VkSurfaceKHR surface = VK_NULL_HANDLE;
#pragma GCC diagnostic ignored                                                 \
    "-Wmissing-field-initializers" // NOLINTBEGIN(clang-diagnostic-missing-designated-field-initializers,missing-designated-field-initializers)
  VkSurfaceCapabilities2KHR surface_caps = {
      .sType = VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR};
  // NOLINTEND(clang-diagnostic-missing-designated-field-initializers,missing-designated-field-initializers)

  std::vector<VkSurfaceFormat2KHR> surface_formats = {};
  std::vector<VkPresentModeKHR> surface_present_modes = {};

  VkPhysicalDevice physical_device = VK_NULL_HANDLE;
  VkPhysicalDeviceProperties physical_device_properties = {};

  VkDevice device{};

  VmaVulkanFunctions vma_functions = {};

  std::unique_ptr<QueuePool> pool = nullptr;

  //== Constructors ==//
public:
  struct CreationError : public IError {
    struct NoProperPhysicalDevice : public IError {
    public:
      [[nodiscard]]
      auto to_string() const -> std::string override {
        return "No proper physical device found.";
      }
    };
    struct NoQueueAvailable : public IError {
    public:
      [[nodiscard]]
      auto to_string() const -> std::string override {
        return "No proper queue could be builed.";
      }
    };
    struct FailedToInitQueuePool : public IError {
      Error error;
      FailedToInitQueuePool(Error&& error) : error(std::move(error)) {}
      [[nodiscard]]
      auto to_string() const -> std::string override {
        return error.to_string();
      }
    };
    std::variant<SdlError, Error, NoProperPhysicalDevice, NoQueueAvailable,
                 FailedToInitQueuePool>
        variant;

    [[nodiscard]]
    auto to_string() const -> std::string override {
      return std::visit([](const auto& err) -> auto { return err.to_string(); },
                        variant);
    }

    CreationError(Error&& err) : variant(std::forward<Error>(err)) {}
    CreationError(SdlError&& err) : variant(std::forward<SdlError>(err)) {}
    CreationError(NoProperPhysicalDevice&& err)
        : variant(std::forward<NoProperPhysicalDevice>(err)) {}
    CreationError(NoQueueAvailable&& err)
        : variant(std::forward<NoQueueAvailable>(err)) {}
    CreationError(FailedToInitQueuePool&& err)
        : variant(std::forward<FailedToInitQueuePool>(err)) {}
  };

  using CreationResult = Result<Backend, CreationError>;

private:
  struct InitOk {};
  Backend() = default;
  auto init(SdlSurface& surface, BackendParams& creation_params)
      -> Result<InitOk, CreationError>;

  auto init_queue_pool(
      std::span<const std::tuple<uint32_t, uint32_t, VkQueueFamilyProperties>>
          queue_families_props) -> VulkanResult<>;

  auto init_vma_table() -> void;

  auto destroy() noexcept -> void;
  auto invalidate() noexcept -> void;
  auto is_valid() noexcept -> bool;
  auto move(Backend&& rval) noexcept -> void;

public:
  static auto create(SdlSurface& surface, BackendParams& creation_params)
      -> CreationResult;

  ~Backend() noexcept;

  Backend(Backend&&) noexcept;
  auto operator=(Backend&&) noexcept -> Backend&;

  //== Getters ==//
public:
  [[nodiscard]] auto get_api_version() const -> uint32_t { return api_version; }

  [[nodiscard]] auto get_instant() -> HandleRef<VkInstance> {
    return assert_value(
        HandleRef<VkInstance>::try_from(instance),
        "The returned instance should be valid, the backend was "
        "probably used after free.");
  }

  [[nodiscard]] auto get_physical_device() -> HandleRef<VkPhysicalDevice> {
    return assert_value(
        HandleRef<VkPhysicalDevice>::try_from(physical_device),
        "The returned physical device should be valid, the backend was "
        "probably used after free.");
  }

  [[nodiscard]] auto get_device() -> DeviceRef {
    return assert_value(DeviceRef::try_from(device),
                        "The returned device should be valid, the backend was "
                        "probably used after free.");
  }
  [[nodiscard]] auto get_palloc() -> const VkAllocationCallbacks* {
    return alloc_callbacks;
  }
  [[nodiscard]] auto get_device_manager() -> DestroyerFromDevice {
    return DestroyerFromDevice{.device = get_device(), .palloc = get_palloc()};
  }
  [[nodiscard]] auto get_queue_pool() -> QueuePool& { return *this->pool; }
  [[nodiscard]] auto get_surface() -> HandleRef<VkSurfaceKHR> {
    auto ret = HandleRef<VkSurfaceKHR>::try_from(this->surface);
    mjtassert(
        ret.has_value(),
        "mjt::vk::Backend::get_surface {}: the return value must be valid !",
        __LINE__);
    return ret.value();
  }

  //== Methods ==//
public:
  [[nodiscard]] auto
  create_allocator(AllocatorCreateFlags flags = {},
                   VkDeviceSize preferred_large_heap_block_size = 0) const
      -> VulkanResult<Allocator> {
    VmaAllocatorCreateInfo infos{
        .flags = flags,
        .physicalDevice = this->physical_device,
        .device = this->device,
        .preferredLargeHeapBlockSize = preferred_large_heap_block_size,
        .pAllocationCallbacks = this->alloc_callbacks,
        .pDeviceMemoryCallbacks = nullptr, // TODO > Add as an option
        .pHeapSizeLimit = nullptr,
        .pVulkanFunctions = &this->vma_functions,
        .instance = this->instance,
        .vulkanApiVersion = this->api_version,
        .pTypeExternalMemoryHandleTypes = nullptr,
    };

    VmaAllocator allocator = VK_NULL_HANDLE;
    auto res = MakeVulkanResult(vmaCreateAllocator(&infos, &allocator));
    if (!res)
      return std::move(res.unwrap_err());

    return {AllocatorRAII(allocator, {})};
  }

  [[nodiscard]] auto choose_swapchain_format(
      Format prefered_format = Format::B8G8R8A8Srgb,
      ColorSpace prefered_color_space = ColorSpace::SrgbNonlinearKhr,
      bool* found_prefered = nullptr) const& -> auto {
    const auto format_it = std::ranges::find_if(
        surface_formats, [&](const VkSurfaceFormat2KHR& format) -> auto {
          return format.surfaceFormat.format ==
                     static_cast<VkFormat>(prefered_format) &&
                 format.surfaceFormat.colorSpace ==
                     static_cast<VkColorSpaceKHR>(prefered_color_space);
        });
    if (format_it != surface_formats.end()) {
      if (found_prefered)
        *found_prefered = true;
      return *format_it;
    } else
      return format_it[0];
  }

  [[nodiscard]] auto choose_swapchai_present_mode(
      PresentMode prefered_present_mode = PresentMode::Mailbox) const& -> auto {

    return std::ranges::any_of(surface_present_modes,
                               [&](const auto& value) -> auto {
                                 return value == static_cast<VkPresentModeKHR>(
                                                     prefered_present_mode);
                               })
               ? prefered_present_mode
               : PresentMode::Fifo;
  }

  [[nodiscard]]
  auto chose_swapchain_extent(
      SdlSurface& surface) const& -> Result<U32Vec2, SdlError> {
    auto size = surface.get_framebuffer_size();
    if (!size)
      return {std::move(size.unwrap_err())};

    return U32Vec2{
        std::clamp(static_cast<uint32_t>(size.unwrap().x),
                   surface_caps.surfaceCapabilities.minImageExtent.width,
                   surface_caps.surfaceCapabilities.maxImageExtent.width),

        std::clamp(static_cast<uint32_t>(size.unwrap().y),
                   surface_caps.surfaceCapabilities.minImageExtent.height,
                   surface_caps.surfaceCapabilities.maxImageExtent.height),
    };
  }

  [[nodiscard]] auto choose_swapchain_min_image_count() const& -> uint32_t {
    uint32_t min_img_count =
        std::max(3u, surface_caps.surfaceCapabilities.minImageCount);
    if ((0 < surface_caps.surfaceCapabilities.maxImageCount) &&
        (surface_caps.surfaceCapabilities.maxImageCount < min_img_count)) {
      min_img_count = surface_caps.surfaceCapabilities.maxImageCount;
    }
    return min_img_count;
  }
};

} // namespace mjt::vk
