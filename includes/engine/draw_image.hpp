#pragma once

#include "backend/vk/enums.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/image_view.hpp"

namespace mjt {
struct DrawImage {
  vk::Image draw_image;
  vk::ImageView draw_image_view;
  vk::Image depth_image;
  vk::ImageView depth_image_view;
  U32Vec2 extent;
  vk::Format draw_format;
  vk::Format depth_format;
};
} // namespace mjt