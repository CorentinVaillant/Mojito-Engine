#pragma once

#include "backend/vk/vk_utils.hpp"
namespace mjt::vk {

class DeviceRef : public HandleRef<VkDevice> {

public:
  DeviceRef(HandleRef<VkDevice> ref) : HandleRef<VkDevice>(ref) {}
};

} // namespace mjt::vk