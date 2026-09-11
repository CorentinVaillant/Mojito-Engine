#pragma once

#include "mjt_math/vec2.hpp"
namespace mjt {

struct EngineParams {
  U32Vec2 init_resolution = {720u, 480u};

  size_t frame_overlap = 2;
};

} // namespace mjt