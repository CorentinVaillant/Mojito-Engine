#include <iostream>

#include "backend/surface.hpp"
#include "backend/vulkan_backend.hpp"
#include "backend/vulkan_backend_params.hpp"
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

    auto cpu_loaded_mio =
        mjt::assert_ok(mjt::CPUImage::create("../example/assets/Mio.png"));

    auto mio_texture_res =
        mjt::TextureResource::create_2d(backend.get_device_manager(), allocator,
                                        cpu_loaded_mio, {})
            .unwrap();
  }

  mjt::Logger::log(ok_lvl, "Resource manager.");

  return 0;
}