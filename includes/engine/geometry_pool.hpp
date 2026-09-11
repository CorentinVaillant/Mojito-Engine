#pragma once

#include "engine/vertex.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/mesh.hpp"
#include <cstdint>
namespace mjt {

struct MeshHandle {
  uint32_t first_index;
  uint32_t index_count;
  int32_t base_vertex;
  uint32_t vertex_count;
};

class GeometryPool {

  //== Attributs ==//
private:
  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;
  bool dirty = false;

  //==Constructors==//
public:
  GeometryPool() = default;

  //== Methods ==//
  auto add(const Mesh& m) -> MeshHandle {
    for (uint32_t i : m.indices)
      mjtassert(i < m.vertices.size(), "Got index out of local mesh range");

    MeshHandle h{
        .first_index = static_cast<uint32_t>(indices.size()),
        .index_count = static_cast<uint32_t>(m.indices.size()),
        .base_vertex = static_cast<int32_t>(vertices.size()),
        .vertex_count = static_cast<uint32_t>(m.vertices.size()),
    };
    vertices.insert(vertices.end(), m.vertices.begin(), m.vertices.end());
    indices.insert(indices.end(), m.indices.begin(), m.indices.end());
    dirty = true;
    return h;
  }
};

} // namespace mjt