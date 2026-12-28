#pragma once

#include "backend/vk/allocation.hpp"
#include "mjt_utils/log.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>

#include <vma/vk_mem_alloc.h>

#include "backend/vk/allocation_creation_additionals.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/vk_utils.hpp"
#include "mjt_utils/result.hpp"
namespace mjt::vk {

class BufferAllocationRef : public HandleRef<BufferAllocationHandles> {
public:
  auto buffer_ref() -> HandleRef<VkBuffer> {
    return HandleRef<VkBuffer>::try_from(_val.buffer).value();
  }
  auto alloc_ref() -> HandleRef<VmaAllocation> {
    return HandleRef<VmaAllocation>::try_from(_val.alloc).value();
  }
};

inline constexpr auto destroy_buffer_from_allocator =
    [](VmaAllocator allocator, BufferAllocationHandles buffer) -> void {
  vmaDestroyBuffer(allocator, buffer.buffer, buffer.alloc);
};

using BufferRAII = HandlerLock<BufferAllocationHandles, AllocationDestroyer>;

template <GpuUploadable T = uint8_t>
class Buffer : public BufferRAII, public IAllocation<T> {

  //== Attributs ==//
  VmaAllocationInfo alloc_infos;
  VkDeviceSize items_count;

  //== Constructors ==//
public:
  Buffer(BufferRAII&& buffer_, VmaAllocationInfo alloc_infos_,
         VkDeviceSize count_ = VK_WHOLE_SIZE)
      : BufferRAII(std::move(buffer_)), alloc_infos(alloc_infos_),
        items_count(count_) {
    if (items_count == ~0u)
      items_count = alloc_infos.size;
  }

  Buffer(Buffer&& rval) = default;
  auto operator=(Buffer&& rval) -> Buffer& = default;

  static auto create(HandleRef<VmaAllocator> allocator,
                     BufferCreateFlags buffer_flags,
                     AllocationCreateFlags allocation_flags, uint32_t count,
                     BufferUsageFlags buffer_usages,
                     MemoryUsage mem_usages = MemoryUsage::Auto,
                     MemoryProperties required_mem_props = {},
                     MemoryProperties prefered_mem_props = {},
                     std::span<uint32_t> concurent_queue_indices = {},
                     AllocationCreationAdditionals additionals = {})
      -> VulkanResult<Buffer<T>> {

#ifndef NDEBUG
    if (count <= 0)
      Logger::log_error("Trying to allocate a 0 size buffer !");
#endif

    VkBufferCreateInfo buffer_infos{
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = nullptr,
        .flags = buffer_flags,
        .size = count * sizeof(T),
        .usage = buffer_usages.flags,
        .sharingMode = concurent_queue_indices.empty()
                           ? VK_SHARING_MODE_EXCLUSIVE
                           : VK_SHARING_MODE_CONCURRENT,
        .queueFamilyIndexCount =
            static_cast<uint32_t>(concurent_queue_indices.size()),
        .pQueueFamilyIndices = concurent_queue_indices.data(),
    };
    VmaAllocationCreateInfo allocation_infos{
        .flags = allocation_flags,
        .usage = static_cast<VmaMemoryUsage>(mem_usages),
        .requiredFlags = required_mem_props,
        .preferredFlags = prefered_mem_props,
        .memoryTypeBits = additionals.memory_type_bits,
        .pool = additionals.pool.has_value() ? additionals.pool->raw()
                                             : VK_NULL_HANDLE,
        .pUserData = additionals.p_user_data,
        .priority = additionals.priority,
        .minAlignment = additionals.min_alignment,
    };

    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo infos;

    return MakeVulkanResult(vmaCreateBuffer(allocator, &buffer_infos,
                                            &allocation_infos, &buffer,
                                            &allocation, &infos))
        .replace_ok(
            Buffer{{{.buffer = buffer, .alloc = allocation}, {allocator}},
                   infos,
                   static_cast<VkDeviceSize>(count)});
  }
  static auto
  create_gpu_only(HandleRef<VmaAllocator> allocator,
                  BufferCreateFlags buffer_flags,
                  AllocationCreateFlags additional_allocation_flags,
                  uint32_t size, BufferUsageFlags buffer_usages,
                  MemoryUsage mem_usages = MemoryUsage::AutoPreferDevice,
                  MemoryProperties required_mem_props = {},
                  MemoryProperties prefered_mem_props = {},
                  std::span<uint32_t> concurent_queue_indices = {},
                  AllocationCreationAdditionals additionals = {}) -> auto {

    return create(allocator, buffer_flags,
                  additional_allocation_flags |
                      AllocationCreateFlag::DedicatedMemory,
                  size, buffer_usages, mem_usages, required_mem_props,
                  prefered_mem_props, concurent_queue_indices, additionals);
  }

  static auto create_staging(HandleRef<VmaAllocator> allocator,
                             BufferCreateFlags buffer_flags,
                             AllocationCreateFlags additional_allocation_flags,
                             uint32_t size, BufferUsageFlags buffer_usages,
                             MemoryUsage mem_usages = MemoryUsage::Auto,
                             MemoryProperties required_mem_props = {},
                             MemoryProperties prefered_mem_props = {},
                             std::span<uint32_t> concurent_queue_indices = {},
                             AllocationCreationAdditionals additionals = {})
      -> auto {
    return create(allocator, buffer_flags,
                  additional_allocation_flags +
                      AllocationCreateFlags{
                          AllocationCreateFlag::HostAccessSequentialWrite,
                          AllocationCreateFlag::Mapped},
                  size, buffer_usages, mem_usages, required_mem_props,
                  prefered_mem_props, concurent_queue_indices, additionals);
  }

  operator Buffer<uint8_t>() && {
    return Buffer<uint8_t>(std::move(*this), alloc_infos);
  }

  //== Methods ==//
  auto inline ref() -> BufferAllocationRef {
    return BufferAllocationRef(BufferRAII::ref());
  }
  inline operator BufferAllocationRef() {
    return BufferAllocationRef(this->ref());
  }

  auto inline buffer_ref() -> HandleRef<VkBuffer> { return ref().buffer_ref(); }

  inline operator HandleRef<VkBuffer>() { return buffer_ref(); }

  [[nodiscard]] auto inline get_alloc_infos() const
      -> VmaAllocationInfo override {
    return alloc_infos;
  }

  [[nodiscard]] auto inline byte_size() -> VkDeviceSize {
    return items_count * sizeof(T);
  }

  [[nodiscard]] auto inline alloc_byte_size() -> VkDeviceSize {
    return alloc_infos.size;
  }

  [[nodiscard]] auto inline count() -> VkDeviceSize { return items_count; }

  [[nodiscard]] auto inline get_allocation() const -> VmaAllocation override {
    return handle.alloc;
  }
  [[nodiscard]] auto inline get_allocator() const
      -> HandleRef<VmaAllocator> override {
    return destroyer.allocator;
  }
};
} // namespace mjt::vk
