#pragma once

#include "mjt_math/vec3.hpp"
#include <cstddef>
#include <functional>
namespace mjt {

struct Vertex {
  Vec3 pos;
  float u;
  Vec3 normal;
  float v;
  constexpr auto operator==(const Vertex&) const -> bool = default;
};

struct VertexHash {

  // Just did smt random, don't know if it's good
  auto operator()(const Vertex& vtx) const -> size_t {
    static_assert(sizeof(float) == sizeof(uint32_t));
    size_t res = std::hash<float>{}(vtx.u) ^ (std::hash<float>{}(vtx.v) >> 2);
    for (size_t i = 0; i < 3; i++) {
      auto h = std::hash<float>{}(vtx.pos[i]);
      res ^= (res + 0x9e3779b97f4a7c15ULL) + (h >> 6) + (h << 2);
      h = std::hash<float>{}(vtx.normal[i]);
      res ^= (res + 0x9e3779b97f4a7c15ULL) + (h >> 6) + (h << 2);
    }

    return res;
  }
};

} // namespace mjt