#pragma once

#include <cstring>
#include <iterator>
#include <vector>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include "backend/vk/default_values.hpp"
#include "backend/vk/enums.hpp"
#include "mjt_math/vec2.hpp"

namespace mjt::vk {

constexpr bool DEFAULT_VALIDATION_LAYER =
#ifdef NDEBUG
    false;
#else
    true;
#endif

//===== DeviceExtensions =====//
struct DeviceFeatures {

  VkPhysicalDeviceAccelerationStructureFeaturesKHR acc_struct_features{
      .sType =
          VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR,
      .pNext = nullptr,
      .accelerationStructure = VK_FALSE,
      .accelerationStructureCaptureReplay = VK_FALSE,
      .accelerationStructureIndirectBuild = VK_FALSE,
      .accelerationStructureHostCommands = VK_FALSE,
      .descriptorBindingAccelerationStructureUpdateAfterBind = VK_FALSE,
  };

  VkPhysicalDeviceRayTracingPipelineFeaturesKHR rt_pipeline_features{
      .sType =
          VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR,
      .pNext = nullptr,
      .rayTracingPipeline = VK_FALSE,
      .rayTracingPipelineShaderGroupHandleCaptureReplay = VK_FALSE,
      .rayTracingPipelineShaderGroupHandleCaptureReplayMixed = VK_FALSE,
      .rayTracingPipelineTraceRaysIndirect = VK_FALSE,
      .rayTraversalPrimitiveCulling = VK_FALSE,
  };
  VkPhysicalDeviceMultiDrawFeaturesEXT multi_draw_feature{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTI_DRAW_FEATURES_EXT,
      .pNext = nullptr,
      .multiDraw = VK_TRUE,
  };
  VkPhysicalDeviceHostImageCopyFeaturesEXT host_image_copy_features{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_FEATURES_EXT,
      .pNext = nullptr,
      .hostImageCopy = VK_TRUE,
  };
  VkPhysicalDeviceMaintenance5FeaturesKHR maintenance5_feature{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES_KHR,
      .pNext = nullptr,
      .maintenance5 = VK_TRUE,
  };

  // TODO add all the required features

  DeviceFeatures() { chain(); }

  DeviceFeatures(const DeviceFeatures& other) {
    memcpy((void*) this, &other, sizeof(other));
    chain();
  }

  auto operator=(const DeviceFeatures& other) -> DeviceFeatures& {
    if (this != &other) {
      memcpy((void*) this, &other, sizeof(other));
      chain();
    }
    return *this;
  }

private:
  void chain() {
    acc_struct_features.pNext = &rt_pipeline_features;
    rt_pipeline_features.pNext = &this->multi_draw_feature;
    multi_draw_feature.pNext = &this->host_image_copy_features;
    host_image_copy_features.pNext = &this->maintenance5_feature;
  }

public:
  // Iterator over device extensions

  struct VoidPtrDeviceExtIterator {
    void* ptr = nullptr;

    using iterator_category = std::forward_iterator_tag;
    using value_type = void*;
    using difference_type = std::ptrdiff_t;
    using pointer = void**;
    using reference = void*&;

    inline auto operator*() const -> void* { return ptr; }

    auto operator++() -> VoidPtrDeviceExtIterator& {
      if (ptr)
        ptr = reinterpret_cast<VkBaseOutStructure*>(ptr)->pNext;
      return *this;
    }

    inline auto operator!=(const VoidPtrDeviceExtIterator& other) const
        -> bool {
      return ptr != other.ptr;
    }

    inline auto operator==(const VoidPtrDeviceExtIterator& other) const
        -> bool {
      return ptr == other.ptr;
    }
  };

  auto begin() -> VoidPtrDeviceExtIterator {
    return VoidPtrDeviceExtIterator(&acc_struct_features);
  }

  auto end() -> VoidPtrDeviceExtIterator {
    return VoidPtrDeviceExtIterator(nullptr);
  }
};

//===== QueueRequest =====//
struct QueueRequest {
  QueueCapabilities capabilities;
  uint32_t count = 1;
};
//===== VkBackendBuilder =====//
struct BackendParams {
  std::string app_name = "Vk app";
  bool use_validation_layer = DEFAULT_VALIDATION_LAYER;
  bool stop_on_vulkan_error = false;
  U32Vec2 minimum_version = {1u, 4u};
  VkPhysicalDeviceFeatures physical_device_feature =
      DEFAULT_PHYSICAL_DEVICE_FEATURES;
  VkPhysicalDeviceVulkan11Features physical_device_Vk11_feature =
      DEFAULT_PHYSICAL_DEVICE_11_FEATURES;
  VkPhysicalDeviceVulkan12Features physical_device_Vk12_feature =
      DEFAULT_PHYSICAL_DEVICE_12_FEATURES;
  VkPhysicalDeviceVulkan13Features physical_device_Vk13_feature =
      DEFAULT_PHYSICAL_DEVICE_13_FEATURES;
  VkPhysicalDeviceVulkan14Features physical_device_Vk14_feature =
      DEFAULT_PHYSICAL_DEVICE_14_FEATURES;

  std::vector<const char*> devices_extensions = DEFAULT_DEVICE_EXT;
  std::vector<const char*> instance_extensions = DEFAULT_INSTANCE_EXT;

  DeviceFeatures device_features;

  std::vector<QueueRequest> queue_request = {
      {.capabilities = {.flags = QueueFlag::Graphics, .present = true},
       .count = 1},
      {.capabilities = {.flags = QueueFlag::Transfer, .present = false},
       .count = 1}};
};
} // namespace mjt::vk
