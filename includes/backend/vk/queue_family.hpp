#pragma once

#include <cstdint>
#include <vector>

#include "backend/vk/enums.hpp"
#include "backend/vk/queue.hpp"

namespace mjt::vk {

///@struct QueueFamily
///@brief Represent a queue family, by storing the family index, the
/// capabilities of the family, and the corresponding queue.
struct QueueFamily {
  ///@brief The family index.
  uint32_t family_index;
  ///@brief The queue family common capabilities.
  QueueCapabilities capabilities;
  ///@brief Collection of the queues reference.
  std::vector<QueueRef> queues;
};
} // namespace mjt::vk