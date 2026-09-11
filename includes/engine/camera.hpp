#pragma once

#include <numbers>

#include "mjt_math/linalg.hpp"
#include "mjt_math/matrix.hpp"
#include "mjt_math/transform.hpp"
#include "mjt_math/vec3.hpp"
namespace mjt {

struct Camera {
  Vec3 position{0.f, 0.f, 0.f};
  float yaw = 0.f;
  float pitch = 0.f;
  float aspect = 16.f / 9.f;
  float fov = std::numbers::pi_v<float> / 3.f;
  float z_near = 0.1f, z_far = 100.f;

  [[nodiscard]] auto forward() const -> Vec3 {
    return {std::cos(pitch) * std::sin(yaw), std::sin(pitch),
            -std::cos(pitch) * std::cos(yaw)};
  }
  [[nodiscard]] auto right() const -> Vec3 {
    return normalize<Vec3, float>(forward().cross(Vec3{0.f, 1.f, 0.f}));
  }
  [[nodiscard]] auto up() const -> Vec3 { return right().cross(forward()); }

  void move(Vec3 local) {
    position = position + local.x * right() + local.y * Vec3{0.f, 1.f, 0.f} +
               local.z * forward();
  }

  [[nodiscard]] auto get_view() const -> Mat4 {
    const auto p = position;
    const auto r = right();
    const auto u = up();
    const auto d = -forward();

    return Mat4{Mat4::MatrixArray{
        Mat4::Row{r.x, r.y, r.z, -r.dot(p)},
        Mat4::Row{u.x, u.y, u.z, -u.dot(p)},
        Mat4::Row{d.x, d.y, d.z, -d.dot(p)},
        Mat4::Row{0.f, 0.f, 0.f, 1.f},
    }};
  }
  [[nodiscard]] auto get_projection() const -> Mat4 {
    return perspective(fov, aspect, z_near, z_far);
  }
  [[nodiscard]] auto get_matrix() const -> Mat4 {
    return get_projection().mul(get_view());
  }
};

} // namespace mjt