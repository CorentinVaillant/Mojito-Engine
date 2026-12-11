#pragma once

#include "backend/vk/enums.hpp"
#include "backend/vk/image.hpp"
#include "mjt_math/vec2.hpp"
#include <memory>
namespace mjt {

enum class Wrapping { Repeat, MirroredRepeat, ClampToEdge, ClampToBorder };
enum class Filtering { Nearest, Linear };
using vk::ImageAspectFlag;
using vk::ImageAspectFlags;
using vk::Format;

struct Sampler {};

struct Texture {
  std::shared_ptr<vk::Image> image;

  U32Vec2 extent;
  Format format;
  Wrapping wrapping = Wrapping::Repeat;
  Filtering min_filtering = Filtering::Linear,
            mag_filtering = Filtering::Linear;
  ImageAspectFlags aspects = ImageAspectFlag::Color;
};

} // namespace mjt