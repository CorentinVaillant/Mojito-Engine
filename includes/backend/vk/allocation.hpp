#pragma once

#include <cstring>
#include <variant>

#define VK_NO_PROTOTYPES
#include <vma/vk_mem_alloc.h>

#include "backend/vk/vk_utils.hpp"
#include "mjt_utils/result.hpp"

namespace mjt::vk {

struct AllocationReadWriteOk {};
struct AllocationReadWriteError : public IError {

  struct HostPtrNotAvailable : public IError {
    HostPtrNotAvailable() = default;
    [[nodiscard]] auto to_string() const -> std::string override {
      return "No host side pointer was given to this buffer"; // TODO > Add
                                                              // tips
    }
  };

  using Inner = std::variant<Error, HostPtrNotAvailable>;
  Inner inner;

  [[nodiscard]] auto to_string() const -> std::string override {
    return std::visit([](const auto& var) -> auto { return var.to_string(); },
                      inner);
  }

  AllocationReadWriteError(HostPtrNotAvailable&& error)
      : inner(std::forward<HostPtrNotAvailable>(error)) {}
  AllocationReadWriteError(Error&& error) : inner(std::forward<Error>(error)) {}

  static auto make_host_ptr_not_available() -> auto {
    return AllocationReadWriteError{HostPtrNotAvailable{}};
  }
};

template <GpuUploadable T = uint8_t> class IAllocation {
public:
  virtual ~IAllocation() = default;

protected:
  [[nodiscard]] virtual auto get_alloc_infos() const -> VmaAllocationInfo = 0;
  [[nodiscard]] virtual auto get_allocation() const -> VmaAllocation = 0;
  [[nodiscard]] virtual auto get_allocator() const
      -> HandleRef<VmaAllocator> = 0;

public:
  //* Only flush write data
  auto
  write(std::span<const T> src, size_t write_offset = 0,
        bool flush_after_write =
            true) & -> Result<AllocationReadWriteOk, AllocationReadWriteError> {

    VmaAllocationInfo alloc_infos = get_alloc_infos();
    // VmaAllocation allocation = get_allocation();
    if (alloc_infos.pMappedData == nullptr)
      return AllocationReadWriteError::make_host_ptr_not_available();

    std::memcpy(reinterpret_cast<uint8_t*>(alloc_infos.pMappedData) +
                    (write_offset * sizeof(T)),
                reinterpret_cast<const uint8_t*>(src.data()),
                src.size() * sizeof(T));

    if (flush_after_write) {
      auto ret = flush(src.size(), write_offset);
      if (!ret)
        return {std::move(ret.unwrap_err())};
    }

    return AllocationReadWriteOk{};
  }
  //* Only flush read data
  auto read(std::span<T> dst, size_t read_offset = 0,
            bool flush_before_read = false)
      -> Result<AllocationReadWriteOk, AllocationReadWriteError> {

    VmaAllocationInfo alloc_infos = get_alloc_infos();
    if (alloc_infos.pMappedData == nullptr)
      return AllocationReadWriteError::make_host_ptr_not_available();

    if (flush_before_read) {
      auto ret = flush(dst.size(), read_offset);
      if (!ret)
        return {std::move(ret.unwrap_err())};
    }

    std::memcpy(dst.data(),
                reinterpret_cast<uint8_t*>(alloc_infos.pMappedData) +
                    (read_offset * sizeof(T)),
                dst.size() * sizeof(T));

    return AllocationReadWriteOk{};
  }

  auto flush(size_t count, size_t offset) // NOLINT(modernize-use-nodiscard)
      const& -> VulkanResult<> {

    return MakeVulkanResult(vmaFlushAllocation(
        get_allocator(), get_allocation(), offset, count * sizeof(T)));
  }

  [[nodiscard]] auto inline size() const -> uint32_t {
    return get_alloc_infos().size;
  }
};

struct BufferAllocationHandles {
  VkBuffer buffer = VK_NULL_HANDLE;
  VmaAllocation alloc = VK_NULL_HANDLE;

  BufferAllocationHandles(VkBuffer buffer_ = VK_NULL_HANDLE,
                          VmaAllocation alloc_ = VK_NULL_HANDLE)
      : buffer{buffer_}, alloc{alloc_} {}

  BufferAllocationHandles(const BufferAllocationHandles&) = default;
  BufferAllocationHandles(BufferAllocationHandles&&) = default;

  auto operator=(const BufferAllocationHandles&)
      -> BufferAllocationHandles& = default;

  BufferAllocationHandles(decltype(VK_NULL_HANDLE) null_handle) {
    buffer = null_handle;
    alloc = null_handle;
  }

  auto operator=(decltype(VK_NULL_HANDLE) null_handle)
      -> BufferAllocationHandles& {
    buffer = null_handle;
    alloc = null_handle;
    return *this;
  }

  auto operator==(decltype(VK_NULL_HANDLE) null_handle) const -> bool {
    return buffer == null_handle || alloc == null_handle;
  }

  auto operator!=(decltype(VK_NULL_HANDLE) null_handle) const -> bool {
    return !(buffer == null_handle || alloc == null_handle);
  }
};

struct ImageAllocationHandles {
  VkImage image = VK_NULL_HANDLE;
  VmaAllocation alloc = VK_NULL_HANDLE;

  ImageAllocationHandles(VkImage image_ = VK_NULL_HANDLE,
                         VmaAllocation alloc_ = VK_NULL_HANDLE)
      : image{image_}, alloc{alloc_} {}

  ImageAllocationHandles(const ImageAllocationHandles&) = default;
  ImageAllocationHandles(ImageAllocationHandles&&) = default;

  auto operator=(const ImageAllocationHandles&)
      -> ImageAllocationHandles& = default;

  ImageAllocationHandles(decltype(VK_NULL_HANDLE) null_handle) {
    image = null_handle;
    alloc = null_handle;
  }

  auto operator=(decltype(VK_NULL_HANDLE) null_handle)
      -> ImageAllocationHandles& {
    image = null_handle;
    alloc = null_handle;
    return *this;
  }

  auto operator==(decltype(VK_NULL_HANDLE) null_handle) const -> bool {
    return image == null_handle || alloc == null_handle;
  }

  auto operator!=(decltype(VK_NULL_HANDLE) null_handle) const -> bool {
    return !(image == null_handle || alloc == null_handle);
  }
};

struct AllocationDestroyer {
  HandleRef<VmaAllocator> allocator;

  AllocationDestroyer(HandleRef<VmaAllocator> allocator_)
      : allocator(allocator_) {}

  auto destroy(BufferAllocationHandles val) const noexcept -> void {
    vmaDestroyBuffer(allocator, val.buffer, val.alloc);
  }

  auto destroy(ImageAllocationHandles val) const noexcept -> void {
    vmaDestroyImage(allocator, val.image, val.alloc);
  }
};

} // namespace mjt::vk