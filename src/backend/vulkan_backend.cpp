#include <cstdint>
#include <memory>
#include <stdexcept>
#include <sys/types.h>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include <VkBootstrap.h>

#include <vma/vk_mem_alloc.h>

#include "backend/vk/default_values.hpp"
#include "backend/vk/queue.hpp"
#include "backend/vk/queue_family.hpp"
#include "backend/vk/vk_utils.hpp"
#include "backend/vulkan_backend.hpp"
#include "mjt_utils/log.hpp"

namespace mjt::vk {
auto Backend::create(SdlSurface& surface, BackendParams& creation_params)
    -> CreationResult {

  Logger::log_info("Creation of a vulkan backend");
  Backend backend{};

  auto res = backend.init(surface, creation_params);

  if (!res) {
    Logger::log_error("Vulkan Backend creation failed ({}).", res.unwrap_err());
    return CreationResult::err(std::move(res.unwrap_err()));
  } else {
    Logger::log_info("Vulkan Backend created.");
    return CreationResult::ok(std::move(backend));
  }
}

auto object_type_to_str(VkObjectType type) -> const char* {
#define CASE(t)                                                                \
  case t:                                                                      \
    return #t;
  switch (type) {
    CASE(VK_OBJECT_TYPE_UNKNOWN)
    CASE(VK_OBJECT_TYPE_INSTANCE)
    CASE(VK_OBJECT_TYPE_PHYSICAL_DEVICE)
    CASE(VK_OBJECT_TYPE_DEVICE)
    CASE(VK_OBJECT_TYPE_QUEUE)
    CASE(VK_OBJECT_TYPE_SEMAPHORE)
    CASE(VK_OBJECT_TYPE_COMMAND_BUFFER)
    CASE(VK_OBJECT_TYPE_FENCE)
    CASE(VK_OBJECT_TYPE_DEVICE_MEMORY)
    CASE(VK_OBJECT_TYPE_BUFFER)
    CASE(VK_OBJECT_TYPE_IMAGE)
    CASE(VK_OBJECT_TYPE_EVENT)
    CASE(VK_OBJECT_TYPE_QUERY_POOL)
    CASE(VK_OBJECT_TYPE_BUFFER_VIEW)
    CASE(VK_OBJECT_TYPE_IMAGE_VIEW)
    CASE(VK_OBJECT_TYPE_SHADER_MODULE)
    CASE(VK_OBJECT_TYPE_PIPELINE_CACHE)
    CASE(VK_OBJECT_TYPE_PIPELINE_LAYOUT)
    CASE(VK_OBJECT_TYPE_RENDER_PASS)
    CASE(VK_OBJECT_TYPE_PIPELINE)
    CASE(VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT)
    CASE(VK_OBJECT_TYPE_SAMPLER)
    CASE(VK_OBJECT_TYPE_DESCRIPTOR_POOL)
    CASE(VK_OBJECT_TYPE_DESCRIPTOR_SET)
    CASE(VK_OBJECT_TYPE_FRAMEBUFFER)
    CASE(VK_OBJECT_TYPE_COMMAND_POOL)
    CASE(VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE)
    CASE(VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION)
    CASE(VK_OBJECT_TYPE_PRIVATE_DATA_SLOT)
    CASE(VK_OBJECT_TYPE_SURFACE_KHR)
    CASE(VK_OBJECT_TYPE_SWAPCHAIN_KHR)
    CASE(VK_OBJECT_TYPE_DISPLAY_KHR)
    CASE(VK_OBJECT_TYPE_DISPLAY_MODE_KHR)
    CASE(VK_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT)
    CASE(VK_OBJECT_TYPE_VIDEO_SESSION_KHR)
    CASE(VK_OBJECT_TYPE_VIDEO_SESSION_PARAMETERS_KHR)
    CASE(VK_OBJECT_TYPE_CU_MODULE_NVX)
    CASE(VK_OBJECT_TYPE_CU_FUNCTION_NVX)
    CASE(VK_OBJECT_TYPE_DEBUG_UTILS_MESSENGER_EXT)
    CASE(VK_OBJECT_TYPE_GPA_SESSION_AMD)
    CASE(VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR)
    CASE(VK_OBJECT_TYPE_VALIDATION_CACHE_EXT)
    CASE(VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV)
    CASE(VK_OBJECT_TYPE_PERFORMANCE_CONFIGURATION_INTEL)
    CASE(VK_OBJECT_TYPE_DEFERRED_OPERATION_KHR)
    CASE(VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_NV)
    CASE(VK_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA)
    CASE(VK_OBJECT_TYPE_MICROMAP_EXT)
    CASE(VK_OBJECT_TYPE_TENSOR_ARM)
    CASE(VK_OBJECT_TYPE_TENSOR_VIEW_ARM)
    CASE(VK_OBJECT_TYPE_OPTICAL_FLOW_SESSION_NV)
    CASE(VK_OBJECT_TYPE_SHADER_EXT)
    CASE(VK_OBJECT_TYPE_PIPELINE_BINARY_KHR)
    CASE(VK_OBJECT_TYPE_DATA_GRAPH_PIPELINE_SESSION_ARM)
    CASE(VK_OBJECT_TYPE_EXTERNAL_COMPUTE_QUEUE_NV)
    CASE(VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_EXT)
    CASE(VK_OBJECT_TYPE_INDIRECT_EXECUTION_SET_EXT)
    CASE(VK_OBJECT_TYPE_SHADER_INSTRUMENTATION_ARM)
    CASE(VK_OBJECT_TYPE_MAX_ENUM)
  }

  return "Not impl";

#undef CASE
}

auto debug_callback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                    VkDebugUtilsMessageTypeFlagsEXT messageType,
                    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                    void* debug_data) -> VkBool32 {

  const char* msg_type = vkb::to_string_message_type(messageType);
  const char* msg_name = pCallbackData->pMessageIdName;
  const char* msg = pCallbackData->pMessage;

  auto throw_on_err = false;
  if (pCallbackData != nullptr)
    throw_on_err =
        reinterpret_cast<Backend::DebugData*>(debug_data)->throw_on_error;

  const LogLevel* log_out = &Logger::TRACE;
  switch (messageSeverity) {
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
    log_out = &Logger::DEBUG;
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
    log_out = &Logger::INFO;
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
    log_out = &Logger::WARNING;
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
    log_out = &Logger::ERROR;
    break;
  default:
    break;
  }

  Logger::log(*log_out, "[{}] ({}) {}", msg_type, msg_name, msg);

  Logger::log_debug("\t queue labels({})   :", pCallbackData->queueLabelCount);
  for (uint32_t i = 0; i < pCallbackData->queueLabelCount; i++)
    Logger::log_debug("\t\t {}", pCallbackData->pQueueLabels[i].pLabelName);

  Logger::log_debug("\t cmd buff labels({}):", pCallbackData->cmdBufLabelCount);
  for (uint32_t i = 0; i < pCallbackData->cmdBufLabelCount; i++)
    Logger::log_debug("\t\t {}", pCallbackData->pCmdBufLabels[i].pLabelName);

  Logger::log_debug("\t objects ({}):", pCallbackData->objectCount);
  for (uint32_t i = 0; i < pCallbackData->objectCount; i++)
    Logger::log_debug("\t\t {} : types {}, handle 0x{:x}",
                      pCallbackData->pObjects[i].pObjectName
                          ? pCallbackData->pObjects[i].pObjectName
                          : "Unamed",
                      object_type_to_str(pCallbackData->pObjects[i].objectType),
                      pCallbackData->pObjects[i].objectHandle);

  if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT &&
      throw_on_err)
    throw std::runtime_error("Throw from debug callbacks");

  return VK_FALSE;
}

auto gpu_type_str(VkPhysicalDeviceType type) -> const char* {
#define CASE(x)                                                                \
  case x:                                                                      \
    return #x

  switch (type) {
    CASE(VK_PHYSICAL_DEVICE_TYPE_OTHER);
    CASE(VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU);
    CASE(VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU);
    CASE(VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU);
    CASE(VK_PHYSICAL_DEVICE_TYPE_CPU);
    CASE(VK_PHYSICAL_DEVICE_TYPE_MAX_ENUM);
  }

  return "UNREACHABLE";

#undef CASE
}

static bool volk_init = false;
auto Backend::init(SdlSurface& sdl_surface, BackendParams& params)
    -> Result<InitOk, CreationError> {

  using R = Result<InitOk, CreationError>;

  // Init volk
  if (!volk_init) {
    auto volk_res = MakeVulkanResult(volkInitialize());
    if (!volk_res) // return on error
      return R::err(std::move(volk_res.unwrap_err()));
    volk_init = true;
  }

  // Build the instance

  vkb::InstanceBuilder inst_builder;
  if (params.use_validation_layer)
    Logger::log_warning("Using Vulkan validation layer, could have an impact "
                        "on the performance.");

  debug_data = std::make_unique<DebugData>(params.stop_on_vulkan_error);
  auto inst_ret =
      inst_builder //
          .set_app_name(params.app_name.c_str())
          .set_engine_name(ENGINE_NAME)
          .request_validation_layers(params.use_validation_layer)
          .enable_extensions(params.instance_extensions)
#ifndef NDEBUG
          .enable_extension(VK_EXT_DEBUG_UTILS_EXTENSION_NAME)
#endif
          .set_debug_callback(debug_callback)
          .set_debug_callback_user_data_pointer(debug_data.get())
          .require_api_version(VK_MAKE_API_VERSION(0, params.minimum_version.x,
                                                   params.minimum_version.y, 0))
          ///...
          .build();

  if (!inst_ret) {
    Logger::log_error("Could not instanciate the vulkan instance ! ({})",
                      inst_ret.error().message());
    return R::err(
        Error{VkResult(inst_ret.error().value()), "Instance creation"});
  }
  auto& vkb_instance = inst_ret.value();
  this->instance = vkb_instance.instance;
  volkLoadInstance(instance);
  this->debug_messenger = vkb_instance.debug_messenger;
  this->api_version = vkb_instance.api_version;
  auto version = compressed_version_to_uvec4(this->api_version);
  Logger::log_info("Loaded vulkan instance version {}", version);

  // Getting the surface

  auto suface_ret = sdl_surface.get_vk_surface(instance, alloc_callbacks);
  if (!suface_ret) {
    Logger::log_error("Could not load the vulkan surface ({})",
                      suface_ret.unwrap_err());
    return R::err(std::move(suface_ret.unwrap_err()));
  }

  this->surface = suface_ret.unwrap();

  // Init the physical device

  vkb::PhysicalDeviceSelector selector{vkb_instance, this->surface};
  selector
      .set_minimum_version(params.minimum_version.x, params.minimum_version.y)
      .set_required_features(params.physical_device_feature)
      .add_required_extensions(params.devices_extensions);
  if (version[2] >= 1)
    selector.set_required_features_11(params.physical_device_Vk11_feature);
  if (version[2] >= 2)
    selector.set_required_features_12(params.physical_device_Vk12_feature);
  if (version[2] >= 3)
    selector.set_required_features_13(params.physical_device_Vk13_feature);
  if (version[2] >= 4)
    selector.set_required_features_14(params.physical_device_Vk14_feature);

  auto selector_ret = selector.select_devices();
  if (!selector_ret) {
    Logger::log_error("Could not select a physical device ({})",
                      selector_ret.error().message());
    return R::err(Error{VkResult(selector_ret.error().value()),
                        "Physical device selection"});
  }
  if (selector_ret.value().empty()) {
    Logger::log_error("No proper physical device found !");
    return R::err(CreationError::NoProperPhysicalDevice{});
  }

  for (auto& device : selector_ret.value()) {
    Logger::log_info("\t->Got device {} ({}).", device.properties.deviceName,
                     gpu_type_str(device.properties.deviceType));
  }

  vkb::PhysicalDevice* vkb_physical_device_ptr = nullptr;
  for (auto& device : selector_ret.value()) {
    if (device.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
      vkb_physical_device_ptr = &device;
      break;
    }
  }
  if (vkb_physical_device_ptr == nullptr)
    vkb_physical_device_ptr = &selector_ret.value()[0];

  vkb_physical_device_ptr->enable_extensions_if_present(
      params.devices_extensions);

  for (auto& ext_name : vkb_physical_device_ptr->get_extensions())
    Logger::log_info("Loaded phisycal device extension : {}", ext_name);

  this->physical_device = vkb_physical_device_ptr->physical_device;
  this->physical_device_properties = vkb_physical_device_ptr->properties;

  Logger::log_info("Using GPU {} ({}).", vkb_physical_device_ptr->name,
                   gpu_type_str(physical_device_properties.deviceType));

  VkPhysicalDeviceSurfaceInfo2KHR physical_device_surface_info{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR,
      .pNext = nullptr,
      .surface = this->surface,
  };

  // Gettings all the surfaces capabilities
  auto res = MakeVulkanResult(vkGetPhysicalDeviceSurfaceCapabilities2KHR(
      this->physical_device, &physical_device_surface_info,
      &this->surface_caps));
  if (!res)
    return {std::move(res.unwrap_err())};

  uint32_t format_count = 0;
  res = MakeVulkanResult(vkGetPhysicalDeviceSurfaceFormats2KHR(
      this->physical_device, &physical_device_surface_info, &format_count,
      nullptr));
  if (!res)
    return {std::move(res.unwrap_err())};
  this->surface_formats.resize(format_count);
  for (auto& format : surface_formats) {
    format = VkSurfaceFormat2KHR{
        .sType = VK_STRUCTURE_TYPE_SURFACE_FORMAT_2_KHR,
        .pNext = nullptr,
        .surfaceFormat = {},
    };
  }
  res = MakeVulkanResult(vkGetPhysicalDeviceSurfaceFormats2KHR(
      this->physical_device, &physical_device_surface_info, &format_count,
      surface_formats.data()));
  if (!res)
    return {std::move(res.unwrap_err())};

  uint32_t present_mode_count = 0;
  res = MakeVulkanResult(vkGetPhysicalDeviceSurfacePresentModesKHR(
      this->physical_device, this->surface, &present_mode_count, nullptr));
  if (!res)
    return {std::move(res.unwrap_err())};

  this->surface_present_modes.resize(present_mode_count);
  res = MakeVulkanResult(vkGetPhysicalDeviceSurfacePresentModesKHR(
      this->physical_device, this->surface, &present_mode_count,
      this->surface_present_modes.data()));
  if (!res)
    return {std::move(res.unwrap_err())};

  // Init the device
  vkb::DeviceBuilder device_builder{*vkb_physical_device_ptr};
  for (void* device_feat : params.device_features)
    device_builder.add_pNext(device_feat);

  std::vector<vkb::CustomQueueDescription> queue_descs;
  // tuple : (index, count, properties)
  std::vector<std::tuple<uint32_t, uint32_t, VkQueueFamilyProperties>>
      queue_families_props;

  auto queue_families = vkb_physical_device_ptr->get_queue_families();

  for (uint32_t i = 0; i < queue_families.size(); i++) {
    uint32_t total_count = 0;

    for (auto& queue_request : params.queue_request) {
      if (queue_families[i].queueFlags &
          queue_request.capabilities.flags.flags) {
        uint32_t count = std::min(queue_request.count,
                                  queue_families[i].queueCount - total_count);
        if (count == 0)
          continue;

        total_count += count;
      }
    }

    if (total_count > 0) {
      queue_descs.emplace_back(i, std::vector<float>(total_count, 1.0f));
      queue_families_props.emplace_back(i, total_count, queue_families[i]);
    }
  }

  if (queue_descs.empty()) {
    Logger::log_error("No proper queue available !");
    return R::err(CreationError::NoQueueAvailable{});
  }

  auto device_ret = device_builder //|
                        .custom_queue_setup(queue_descs)
                        .set_allocation_callbacks(alloc_callbacks)
                        .build();
  if (!device_ret) {
    Logger::log_error("Could not build the device.");
    return R::err(
        Error{VkResult(device_ret.error().value()), "Device building"});
  }

  device = device_ret->device;
  volkLoadDevice(device); //> Not suitable for applications that want to use
                          // multiple VkDevice objects concurrently.

  init_vma_table();

  auto init_q_res = init_queue_pool(queue_families_props);
  if (!init_q_res) {
    Logger::log_error("Failed to init the queue pool.");
    return R::err(CreationError::FailedToInitQueuePool{
        std::move(init_q_res.unwrap_err())});
  }

  return R::ok(InitOk{});
}

auto Backend::init_queue_pool( // tuple : (index, count, properties)
    std::span<const std::tuple<uint32_t, uint32_t, VkQueueFamilyProperties>>
        queue_families_props) -> VulkanResult<> {
  using Ret = VulkanResult<>;
#define RET_IF_ERR(x)                                                          \
  do {                                                                         \
    auto res_RET_IF_ERR = MakeVulkanResult(x);                                 \
    if (res_RET_IF_ERR.is_err())                                               \
      return Ret::err(std::move(res_RET_IF_ERR.unwrap_err()));                 \
  } while (0)

  std::vector<QueueFamily> families;
  families.reserve(queue_families_props.size());

  // Building the families
  for (auto [fam_idx, count, prop] : queue_families_props) {

    VkBool32 suport_present;
    RET_IF_ERR(vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, fam_idx,
                                                    surface, &suport_present));

    QueueFamily family{};
    family.family_index = fam_idx;
    family.capabilities.flags.flags = static_cast<uint32_t>(prop.queueFlags);
    family.capabilities.present = suport_present == VK_TRUE;
    family.queues.reserve(count);

    // Building the family's queues
    for (uint32_t i = 0; i < count; i++) {
      VkQueue vk_queue = VK_NULL_HANDLE;
      vkGetDeviceQueue(device, fam_idx, i, &vk_queue);
      auto queue_opt = QueueRef::try_from(vk_queue);
      if (!queue_opt) {
        Logger::log_error("Failed to get queue[{}] from family[{}]", i,
                          fam_idx);
        continue;
      };
      family.queues.emplace_back(queue_opt.value(), fam_idx,
                                 family.capabilities);
    }

    if (!family.queues.empty())
      families.emplace_back(std::move(family));
  }

  pool = std::make_unique<QueuePool>(QueuePool(std::move(families)));

  return Ret::ok({});
#undef RET_IF_ERR
}

auto Backend::init_vma_table() -> void {
  VolkDeviceTable table;
  volkLoadDeviceTable(&table, this->device);

  vma_functions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
  vma_functions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;

  vma_functions = VmaVulkanFunctions{
      .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
      .vkGetDeviceProcAddr = vkGetDeviceProcAddr,
      .vkGetPhysicalDeviceProperties = vkGetPhysicalDeviceProperties,
      .vkGetPhysicalDeviceMemoryProperties =
          vkGetPhysicalDeviceMemoryProperties,
      .vkAllocateMemory = vkAllocateMemory,
      .vkFreeMemory = vkFreeMemory,
      .vkMapMemory = vkMapMemory,
      .vkUnmapMemory = vkUnmapMemory,
      .vkFlushMappedMemoryRanges = vkFlushMappedMemoryRanges,
      .vkInvalidateMappedMemoryRanges = vkInvalidateMappedMemoryRanges,
      .vkBindBufferMemory = vkBindBufferMemory,
      .vkBindImageMemory = vkBindImageMemory,
      .vkGetBufferMemoryRequirements = vkGetBufferMemoryRequirements,
      .vkGetImageMemoryRequirements = vkGetImageMemoryRequirements,
      .vkCreateBuffer = vkCreateBuffer,
      .vkDestroyBuffer = vkDestroyBuffer,
      .vkCreateImage = vkCreateImage,
      .vkDestroyImage = vkDestroyImage,
      .vkCmdCopyBuffer = vkCmdCopyBuffer,

#if VMA_DEDICATED_ALLOCATION || VMA_VULKAN_VERSION >= 1001000
      .vkGetBufferMemoryRequirements2KHR = vkGetBufferMemoryRequirements2,
      .vkGetImageMemoryRequirements2KHR = vkGetImageMemoryRequirements2,
#endif
#if VMA_BIND_MEMORY2 || VMA_VULKAN_VERSION >= 1001000
      .vkBindBufferMemory2KHR = vkBindBufferMemory2KHR,
      .vkBindImageMemory2KHR = vkBindImageMemory2KHR,
#endif
#if VMA_GET_PHYSICAL_DEVICE_PROPERTIES2
      .vkGetPhysicalDeviceMemoryProperties2KHR =
          vkGetPhysicalDeviceMemoryProperties2,
#endif
#if VMA_KHR_MAINTENANCE4 || VMA_VULKAN_VERSION >= 1003000
      .vkGetDeviceBufferMemoryRequirements =
          vkGetDeviceBufferMemoryRequirements,
      .vkGetDeviceImageMemoryRequirements = vkGetDeviceImageMemoryRequirements,
#endif
#if VMA_EXTERNAL_MEMORY_WIN32
      .vkGetMemoryWin32HandleKHR = vkGetMemoryWin32HandleKHR,
#else
      .vkGetMemoryWin32HandleKHR = nullptr,
#endif
#if VMA_GET_PHYSICAL_DEVICE_PROPERTIES2
      .vkGetPhysicalDeviceProperties2KHR = vkGetPhysicalDeviceProperties2,
#endif

  };
}

auto Backend::destroy() noexcept -> void {

  if (device) {
    vkDestroyDevice(device, alloc_callbacks);
  }

  if (debug_messenger) {
    vkDestroyDebugUtilsMessengerEXT(instance, debug_messenger, alloc_callbacks);
  }
  if (surface) {
    vkDestroySurfaceKHR(instance, surface, alloc_callbacks);
  }

  vkDestroyInstance(instance, alloc_callbacks);
  Logger::log_debug("The backend at {:x} has been destroyed.", uint64_t(this));
}
auto Backend::invalidate() noexcept -> void { instance = VK_NULL_HANDLE; }
auto Backend::is_valid() noexcept -> bool { return instance != VK_NULL_HANDLE; }

auto Backend::move(Backend&& rval) noexcept -> void {

  instance = rval.instance;
  debug_messenger = rval.debug_messenger;
  api_version = rval.api_version;

  surface = rval.surface;
  surface_caps = rval.surface_caps;
  surface_formats = rval.surface_formats;

  physical_device = rval.physical_device;
  physical_device_properties = rval.physical_device_properties;
  surface_present_modes = rval.surface_present_modes;

  device = rval.device;

  vma_functions = rval.vma_functions;

  pool = std::move(rval.pool);
}

Backend::~Backend() noexcept {
  if (is_valid()) {
    destroy();
    invalidate();
  }
}

Backend::Backend(Backend&& rval) noexcept {
  this->move(std::move(rval));
  rval.invalidate();

  Logger::log_debug("Moved backend from {:x} to {:x}", uint64_t(&rval),
                    uint64_t(this));
}
auto Backend::operator=(Backend&& rval) noexcept -> Backend& {
  if (this != &rval) {
    if (this->is_valid())
      this->destroy();
    this->move(std::move(rval));
    rval.invalidate();
  }
  Logger::log_debug("Moved backend from {:x} to {:x}", uint64_t(&rval),
                    uint64_t(this));
  return *this;
}

} // namespace mjt::vk
