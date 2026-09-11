#pragma once

#define VK_NO_PROTOTYPES
#include "vma/vk_mem_alloc.h"
#include <volk/volk.h>

#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

class AllocatorRef : public HandleRef<VmaAllocator> {};

struct AllocatorDestroyer {
  auto destroy(VmaAllocator alloc) noexcept { vmaDestroyAllocator(alloc); }
};

using AllocatorRAII = HandlerLock<VmaAllocator, AllocatorDestroyer>;

struct Allocator : public AllocatorRAII {

  //== Constructors ==//
public:
  Allocator(AllocatorRAII&& rval) : AllocatorRAII(std::move(rval)) {}
};

} // namespace mjt::vk