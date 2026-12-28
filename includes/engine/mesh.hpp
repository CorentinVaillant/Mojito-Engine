#pragma once

#include "backend/vk/buffer.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/resource_manager.hpp"
#include "engine/vertex.hpp"
#include "mjt_math/transform.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"
#include "mjt_utils/result.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <istream>
#include <locale>
#include <span>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
namespace mjt {

struct Mesh {
  std::string name;
  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;
  Transform transform;

  struct ParseError : public IError {
    [[nodiscard]] auto to_string() const -> std::string override {
      return "Error while parsing !";
    }
  };

  static auto parse_obj_file(std::istream& file_stream)
      -> Result<std::vector<Mesh>, ParseError> {

    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::vector<Vec2> uvs;
    std::vector<ObjectData> objects;

    Logger::log_trace("Starting to parse an obj file");

    std::string word;
    std::string line;
    size_t line_nb = 0;
    while (std::getline(file_stream, line)) {
      std::stringstream line_stream{line};
      line_stream.imbue(std::locale::classic());

      if (!std::getline(line_stream, word, ' ') || word.empty()) {
        Logger::log_trace("Ingnore line n°{}: {}", line_nb, line);
        line_nb++;
        continue;
      }

      if (word[0] == '#') {
        Logger::log_trace("Got comment at line n°{} : {}", line_nb, line);
        line_nb++;
        continue;
      } else if (word == "o") {
        std::string name;
        std::getline(line_stream >> std::ws, name);
        while (!name.empty() &&
               std::isspace(static_cast<unsigned char>(name.back())))
          name.pop_back();
        if (name.empty())
          name = "NoName";
        objects.emplace_back(name);
        Logger::log_info("Loading mesh: {} ", name);

      } else if (word == "v") {
        Vec3 p;
        line_stream >> p.x >> p.y >> p.z;

        positions.push_back(p);
        Logger::log_trace("Added position from ligne {} : {}, |P| = {}",
                          line_nb, p, positions.size());
      } else if (word == "vt") {
        Vec2 uv{0.f};
        line_stream >> uv.x >> uv.y;
        uvs.emplace_back(uv);
      } else if (word == "vn") {
        Vec3 n{0.f};
        line_stream >> n.x >> n.y >> n.z;
        normals.emplace_back(n);

      } else if (word == "f") {

        std::vector<I32Vec3> face;
        while (line_stream >> word) {

          const I32Vec3 raw = parse_vertex_ref(word);
          const I32Vec3 resolved{
              resolve_index(raw[POS], positions.size()),
              resolve_index(raw[TEX], uvs.size()),
              resolve_index(raw[NOR], normals.size()),
          };
          if (resolved[POS] < 0) {
            Logger::log_error("Line n°{} : invalid position index in '{}' ({} "
                              "position so far)",
                              line_nb, word, positions.size());
            return ParseError{};
          }
          face.emplace_back(resolved);
        }

        if (objects.empty())
          objects.emplace_back("Unamed object");

        for (size_t k = 1; k + 1 < face.size(); k++)
          objects.back().tries.emplace_back(
              std::array{face[0], face[k], face[k + 1]});

      } else {
        Logger::log_warning("Unsuported wavefront line n°{} : {}, ignoring it.",
                            line_nb, line);
      }
      line_nb++;
    }

    std::vector<Mesh> meshes;
    meshes.reserve(objects.size());

    for (auto& obj : objects) {
      if (obj.tries.empty())
        continue;
      meshes.emplace_back(
          resolve_object(std::move(obj), positions, normals, uvs));
    }

    return meshes;
  }

private:
  static constexpr size_t POS = 0;
  static constexpr size_t TEX = 1;
  static constexpr size_t NOR = 2;

  struct ObjectData {
    std::string name;
    std::vector<std::array<I32Vec3, 3>> tries{};
  };

  static auto resolve_index(int32_t index, size_t array_size) -> int32_t {
    const auto isize = static_cast<int32_t>(array_size);
    if (0 < index && index <= isize)
      return index - 1;
    else if (-isize <= index && index < 0)
      return (isize + index);
    else
      return -1;
  }

  static auto resolve_object(ObjectData&& data, std::span<const Vec3> positions,
                             std::span<const Vec3> normals,
                             std::span<const Vec2> uvs) -> Mesh {

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    indices.reserve(data.tries.size() * 3);

    std::unordered_map<Vertex, uint32_t, VertexHash> unique_vtx;
    for (const auto& t : data.tries) {

      for (const auto& ref : t) {

        const Vec2 uv =
            ref[TEX] >= 0 ? uvs[static_cast<size_t>(ref[TEX])] : Vec2{0.f};
        const Vec3 normal =
            ref[NOR] >= 0 ? normals[static_cast<size_t>(ref[NOR])] : Vec3{0.f};

        const Vertex vtx{
            .pos = positions[static_cast<size_t>(ref[POS])],
            .u = uv.x,
            .normal = normal,
            .v = uv.y,
        };

        auto [it, insterted] =
            unique_vtx.insert({vtx, static_cast<uint32_t>(vertices.size())});
        if (insterted)
          vertices.push_back(vtx);
        indices.push_back(it->second);
      }
    }

    return {Mesh{
        .name = data.name,
        .vertices = std::move(vertices),
        .indices = std::move(indices),
        .transform = Transform{},
    }};
  }

  static auto parse_vertex_ref(const std::string& word) -> I32Vec3 {
    I32Vec3 result{0};

    size_t i = 0;
    std::stringstream word_stream{word};

    std::string idx_str;
    while (i < 3 && std::getline(word_stream, idx_str, '/')) {
      std::stringstream idx_stream{idx_str};
      idx_stream.imbue(std::locale::classic());
      idx_stream >> result[i];
      i++;
    }

    Logger::log_trace("Parse {} -> {}", word, result);
    return result;
  }
};

class MeshResource : public IResource {
  using VBuff = vk::Buffer<Vertex>;
  using IBuff = vk::Buffer<uint32_t>;

  //== Attributs ==//
private:
  VBuff vertex_buffer;
  IBuff index_buffer;

  //== Constructors ==//
public:
  MeshResource(VBuff&& vertex_buffer_, IBuff&& index_buffer_)
      : vertex_buffer(std::move(vertex_buffer_)),
        index_buffer(std::move(index_buffer_)) {}

  static auto create(vk::HandleRef<VmaAllocator> allocator, const Mesh& mesh)
      -> vk::VulkanResult<MeshResource> {
    auto vres = create_vbuff(allocator, mesh.vertices);
    if (!vres)
      return {std::move(vres.unwrap_err())};
    auto ires = create_ibuff(allocator, mesh.indices);
    if (!ires)
      return {std::move(ires.unwrap_err())};

    return {MeshResource{std::move(vres.unwrap()), std::move(ires.unwrap())}};
  }

  //== Methods ==//
public:
  [[nodiscard]] auto get_vbuffer() const -> const auto& {
    return vertex_buffer;
  }
  [[nodiscard]] auto get_vbuffer() -> auto& { return vertex_buffer; }
  [[nodiscard]] auto get_ibuffer() const -> const auto& { return index_buffer; }
  [[nodiscard]] auto get_ibuffer() -> auto& { return index_buffer; }

private:
  static auto create_vbuff(vk::HandleRef<VmaAllocator> allocator,
                           std::span<const Vertex> vertex)
      -> vk::VulkanResult<VBuff> {
    auto res = VBuff::create(allocator, vk::BufferCreateFlags{},
                             {vk::AllocationCreateFlag::Mapped,
                              vk::AllocationCreateFlag::HostAccessRandom},
                             static_cast<uint32_t>(vertex.size_bytes()),
                             vk::BufferUsageFlag::VertexBuffer);
    if (!res)
      return res;

    assert_ok(res.unwrap().write(vertex), "The flags should be set properly");
    return res;
  }
  static auto create_ibuff(vk::HandleRef<VmaAllocator> allocator,
                           std::span<const uint32_t> indices)
      -> vk::VulkanResult<IBuff> {
    auto res = IBuff::create(allocator, vk::BufferCreateFlags{},
                             {vk::AllocationCreateFlag::Mapped,
                              vk::AllocationCreateFlag::HostAccessRandom},
                             static_cast<uint32_t>(indices.size_bytes()),
                             vk::BufferUsageFlag::IndexBuffer);

    if (!res)
      return res;

    assert_ok(res.unwrap().write(indices), "The flags should be set properly");
    return res;
  }
};

} // namespace mjt