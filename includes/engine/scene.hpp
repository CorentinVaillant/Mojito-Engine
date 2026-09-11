#pragma once

#include "engine/sprite.hpp"
#include "engine/camera.hpp"
#include "engine/mesh.hpp"
#include <cstdint>
#include <numbers>
#include <vector>
namespace mjt {



struct Scene {
  //== Attributs ==//
  Camera camera;
  std::vector<Mesh> meshes;
  std::vector<Sprite> sprite_collection;

  size_t selected_scene = 0;

  // Graphic test (Scene 0)
  static constexpr size_t GRAPHIC_TEST_ID = 0;

  // Compute test (Scene 1)
  static constexpr size_t COMPUTE_TEST_ID = 1;
  float pitch = std::numbers::pi_v<float> / 2.f;
  float height = 1.f;
  float scale = 2.f;
  float beach_width = 0.1f;

  // Sprite test (Scene 2)
  static constexpr size_t SPRITE_TEST_ID = 2;

  mutable uint32_t version = 0;

  //= Other atributs
  float time = 0;
};

} // namespace mjt