#include <fstream>
#include <iostream>

#include "backend/surface.hpp"
#include "backend/vulkan_backend.hpp"
#include "backend/vulkan_backend_params.hpp"
#include "engine/mesh.hpp"
#include "engine/resource_manager.hpp"
#include "engine/texture.hpp"
#include "image/image.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"

static constexpr mjt::LogLevel ok_lvl{.value = mjt::Logger::INFO.value,
                                      .prefix = "[\033[1;92mOK   \033[0m]"};

auto main() -> int {

  mjt::Logger::add_log_lvl(ok_lvl, std::clog);

  mjt::Logger::log_info("Starting resource manager test.");
  {

    mjt::Logger::log_info("Instanciating backend.");

    mjt::SdlSurfaceParams params = mjt::SdlSurfaceParams::create_vulkan_presset(
        "Mojito Engine", {1080u, 1080u});

    auto surface_ret = mjt::SdlSurface::create(params);
    if (!surface_ret) {
      mjt::Logger::log_critical("Could not instantiate the surface ({})",
                                surface_ret.unwrap_err());
      return 1;
    }

    mjt::vk::BackendParams vk_params{};
    vk_params.minimum_version = {1u, 3u};
    vk_params.app_name = "Test Engine";
    auto backend_ret =
        mjt::vk::Backend::create(surface_ret.unwrap(), vk_params);
    if (!backend_ret) {
      mjt::Logger::log_critical("Could not instantiate the vk backend");
      return 1;
    }

    auto& backend = backend_ret.unwrap();

    mjt::Logger::log(ok_lvl, "Backend instanciate.");

    //--
    auto allocator = backend.create_allocator().unwrap();
    mjt::Logger::log(ok_lvl, "Allocator instanciate.");

    //---------------------------

    mjt::ResourceManager resources{};

    // load a texture
    mjt::ResourceId texture_id = "Mio";
    {
      auto cpu_loaded_mio =
          mjt::assert_ok(mjt::CPUImage::create("../example/assets/Mio.png"));

      auto mio_texture =
          mjt::TextureResource::create_2d(backend.get_device_manager(),
                                          allocator, cpu_loaded_mio, {})
              .unwrap();

      resources.load<mjt::TextureResource>(texture_id, std::move(mio_texture));
    }
    // load a texture
    mjt::ResourceId mesh_id = "teapot obj";
    {
      auto scene_file = std::ifstream{"../example/assets/utah_teapot.obj"};
      mjt::mjtassert(scene_file.is_open(), "File should be open");
      auto cpu_mesh = mjt::Mesh::parse_obj_file(scene_file).unwrap();
      mjt::mjtassert(cpu_mesh.size() == 1,
                     "There must be only one mesh in the obj file");

      auto mesh = mjt::MeshResource::create(allocator, cpu_mesh[0]).unwrap();

      resources.load<mjt::MeshResource>(mesh_id, std::move(mesh));
    }

    auto texture = resources.get<mjt::TextureResource>(texture_id);
    auto mesh = resources.get<mjt::MeshResource>(mesh_id);
    auto invalid_mesh_handle =
        resources.get<mjt::MeshResource>("garbage 126126");

    mjt::mjtassert(texture.get() != nullptr, "Should be a valid pointer");
    mjt::mjtassert(mesh.get() != nullptr, "Should be a valid pointer");
    mjt::mjtassert(invalid_mesh_handle.get() == nullptr,
                   "Should not be a valid pointer");
  }

  mjt::Logger::log(ok_lvl, "Resource manager.");

  return 0;
}