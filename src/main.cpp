#include "app/event_loop_.hpp"
#include "backend/surface.hpp"
#include "backend/vulkan_backend.hpp"
#include "backend/vulkan_backend_params.hpp"
#include "mjt_utils/log.hpp"

#include "game/app.hpp"


#include <string>

#ifdef __clang__
#pragma message "Compiling from clang"
#elif __GNUC__
#pragma message "Compiling from gcc"

#endif

auto main(int argc, char* argv[]) -> int {
  if (argc > 1) {
    const char* verbose_lvl_char = argv[1];

    auto verbose_lvl = std::stoul(verbose_lvl_char);
    mjt::Logger::set_log_level(static_cast<mjt::LogLevel>(verbose_lvl));

    mjt::Logger::log_trace("Logging trace");
  }

  mjt::Logger::log_info("Running...");

  mjt::SdlSurfaceParams params =
      mjt::SdlSurfaceParams::create_vulkan_presset("Mojito Engine", {1080u,1080u});

  auto surface_ret = mjt::SdlSurface::create(params);
  if (!surface_ret) {
    mjt::Logger::log_critical("Could not instantiate the surface ({})",
                              surface_ret.unwrap_err());
    return 1;
  }

  mjt::vk::BackendParams vk_params{};
  vk_params.app_name = "Test Engine";
  auto backend_ret = mjt::vk::Backend::create(surface_ret.unwrap(), vk_params);
  if (!backend_ret) {
    mjt::Logger::log_critical("Could not instantiate the vk backend");
    return 1;
  }

  auto app_ret = bs::App::create(backend_ret.unwrap(), surface_ret.unwrap());
  if (!app_ret) {
    mjt::Logger::log_critical("Could not instantiate the app.");
    return 1;
  }

  mjt::EventLoop<> event_loop{};

  event_loop.run_app<bs::App>(surface_ret.unwrap(), app_ret.unwrap());

  mjt::Logger::log_info("Runed");
  return 0;
}