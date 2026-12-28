#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <utility>

#define VK_NO_PROTOTYPES
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_vulkan.h>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>

#include "app/app.hpp"
#include "app/event_loop_.hpp"
#include "backend/surface.hpp"
#include "backend/vulkan_backend.hpp"
#include "backend/vulkan_backend_params.hpp"
#include "common.hpp"
#include "engine/camera.hpp"
#include "engine/engine_params.hpp"
#include "engine/game_engine.hpp"
#include "engine/mesh.hpp"
#include "engine/scene.hpp"
#include "engine/sprite.hpp"
#include "engine/texture.hpp"
#include "mjt_math/math.hpp"
#include "mjt_math/matrix.hpp"
#include "mjt_math/transform.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"
#include "mjt_utils/result.hpp"

#if defined(__clang__)
#pragma message "Using clang as compiler"
#elif defined(__GNUC__) || defined(__GNUG__)
#pragma message "Using g++ as compiler"
#elif defined(_MSC_VER)
#pragma message "Using msvc as compiler"
#else
#pragma message "Using an unknow compiler"
#endif

namespace bs {
class App : public mjt::IApp<> {

  //== Attributs ==//
  mjt::GameEngine engine;

  std::chrono::time_point<std::chrono::steady_clock>
      start = std::chrono::steady_clock::now(),
      last_draw = std::chrono::steady_clock::now();

  float dt = 1.f / 60.f;
  std::optional<long> target_dt_micro = std::nullopt;

  constexpr static size_t NB_FRAME_RECORD_DT = 100;
  std::array<float, NB_FRAME_RECORD_DT> last_dt{0};
  size_t nb_frames = 0;

  mjt::Scene scene{
      .camera{},
      .meshes{},
      .sprite_collection{},
      .version = 0,
      .time = 0,
  };

  //== Constructors ==//
private:
  App(mjt::GameEngine&& engine) : engine(std::move(engine)) {
    mjt::Logger::log_info("App instanciated");
  }

public:
  // TODO > replace with another type of error
  static auto create(mjt::vk::Backend& backend, mjt::SdlSurface& surface)
      -> mjt::Result<App, std::unique_ptr<mjt::IError>> {

    using R = mjt::Result<App, std::unique_ptr<mjt::IError>>;

    mjt::EngineParams params;
    params.init_resolution = {1080u, 1080u};
    auto engine_ret = mjt::GameEngine::create(params, backend, surface);
    if (!engine_ret) {
      mjt::Logger::log_error("Fail to instanciate the engine ({}).",
                             engine_ret.unwrap_err());
      return R::err(std::make_unique<mjt::GameEngine::EngineCreationError>(
          std::move(engine_ret.unwrap_err())));
    } else {
      return R::ok(App{std::move(engine_ret.unwrap())});
    }
  }

  ~App() noexcept { this->engine.wait_idle(); }

  EXPLICIT_MOVE(App);

  //== App impl ==//
public:
  auto resumed([[maybe_unused]] mjt::ActiveEventLoop<>& event_loop)
      -> void override {
    mjt::Logger::log_info("Resumed event !");
  }
  auto window_event(mjt::ActiveEventLoop<>& event_loop, mjt::WindowEvent event)
      -> void override {

    if (event.event.type == SDL_EVENT_QUIT) {
      event_loop.exit();
      return;
    }

    ImGui_ImplSDL3_ProcessEvent(&event.event);
    auto& io = ImGui::GetIO();
    if (io.WantCaptureMouse || io.WantCaptureKeyboard)
      return;

    switch (event.event.type) {

    case SDL_EVENT_KEY_DOWN:
      handle_key_down(event_loop, event.event.key.key);
      break;
    case SDL_EVENT_WINDOW_RESIZED:
      handle_resize(event_loop,
                    {static_cast<size_t>(event.event.window.data1),
                     static_cast<size_t>(event.event.window.data2)});
      break;
    default:
      break;
    }
  }

  auto new_event(mjt::ActiveEventLoop<>& event_loop, mjt::StartCause cause)
      -> void override {

    if (cause.is_init()) {
      init(event_loop);
    } else if (cause.is_poll()) {
      update(event_loop);
    }
  }

  //== Methods ==//

  auto handle_key_down(mjt::ActiveEventLoop<>& event_loop, SDL_Keycode keycode)
      -> void {
    switch (keycode) {
    case SDLK_ESCAPE:
      event_loop.exit();
      break;
    default:
      break;
    }
  }

  auto handle_resize([[maybe_unused]] mjt::ActiveEventLoop<>& event_loop,
                     mjt::SVec2 new_size) -> void {

    this->engine.resize_swapchain(new_size);

    // std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }

  auto init([[maybe_unused]] mjt::ActiveEventLoop<>& event_loop) -> void {
    mjt::Logger::log_info("Init !");
    static constexpr long TARGET_DT_MICRO = 1'000'000 / 60;
    target_dt_micro = TARGET_DT_MICRO;

    mjt::Texture texture = mjt::assert_ok(
        engine.load_texture_from_disk("../example/assets/Mio.png"),
        "could not load texture from disk ");

    mjt::SpriteCreateInfo sprite_infos{
        .sprite_name = "Mio",
        .texture_offset{0},
        .extent = static_cast<mjt::Vec2>(texture.extent),
    };

    scene.sprite_collection.emplace_back(
        mjt::assert_ok(engine.create_sprite(sprite_infos, texture)));

    // Load teapot
    static constexpr const char* OBJ_PATH = "../example/assets/test_scene.obj";
    std::ifstream file{OBJ_PATH};
    mjt::mjtassert(file.is_open(), "The {} file should be open", OBJ_PATH);

    scene.meshes = mjt::Mesh::parse_obj_file(file).unwrap();
    for (auto& m : scene.meshes)
      mjt::Logger::log_info("Loaded mesh : {}", m.name);
    if (scene.meshes.empty())
      mjt::Logger::log_info("Loaded an empty obj file");

    scene.camera.position = mjt::Vec3{0.f, 2.f, 5.f};
    scene.camera.pitch = -15.f * mjt::DEG_TO_RAD_FACTOR;
    scene.camera.yaw = 0.f;
  }
  auto update([[maybe_unused]] mjt::ActiveEventLoop<>& event_loop) -> void {

    update_scene();
    draw();
    tick();
  }

  auto update_scene() -> void {

    auto res = static_cast<mjt::Vec2>(engine.get_window_res());
    scene.camera.aspect = res.x / res.y;
    scene.time =
        static_cast<float>(this->last_draw.time_since_epoch().count()) / 1e6f;
  }

  auto draw() -> void {
    draw_debug_menu();
    engine.draw(scene).unwrap();
  }

  auto tick() -> void {
    auto now = std::chrono::steady_clock::now();
    long dt_micro =
        std::chrono::duration_cast<std::chrono::microseconds>(now - last_draw)
            .count();
    dt = std::min(static_cast<float>(dt_micro) / 1'000'000.f, 0.1f);
    last_draw = now;

    if (target_dt_micro.has_value()) {
      if (target_dt_micro.value() > dt_micro) {
        std::chrono::microseconds wait_duration{target_dt_micro.value() -
                                                dt_micro};
        std::this_thread::sleep_for(wait_duration);
      }
    }

    this->last_dt[nb_frames % last_dt.size()] = dt;
    this->nb_frames++;
  }

  auto draw_debug_menu() -> void {

    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    float mean_dt = 0.f;
    for (auto prev_dt : last_dt) mean_dt += prev_dt;
    mean_dt /= static_cast<float>(last_dt.size());

    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("FPS")) {

        ImGui::Text("dt : %f -> %f fps\n", mean_dt, 1.f / mean_dt);
        bool use_fix_dt = target_dt_micro.has_value();
        ImGui::Checkbox("Fix dt", &use_fix_dt);
        if (!use_fix_dt)
          target_dt_micro = std::nullopt;
        if (use_fix_dt) {
          float target_fps =
              target_dt_micro.has_value()
                  ? 1'000'000.f / static_cast<float>(target_dt_micro.value())
                  : 60.f;
          ImGui::SliderFloat("Target fps", &target_fps, 10, 180);
          float target_dt = 1.f / target_fps;
          target_dt_micro = static_cast<long>(target_dt * 1'000'000);
        }

        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Scene selection")) {

        ImGui::Text("Current scene : %lu", scene.selected_scene);

        int curr_scene = static_cast<int>(scene.selected_scene);
        ImGui::Combo("Scene", &curr_scene,
                     "Graphic test \0Compute Test \0Sprite test \0\0");
        scene.selected_scene = static_cast<size_t>(std::max(0, curr_scene));
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Scene params")) {

        if (scene.selected_scene == mjt::Scene::GRAPHIC_TEST_ID) {
          ImGui::InputFloat3("Camera position", &scene.camera.position.x);

          float pitch_dg = scene.camera.pitch * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("Pitch : ", &pitch_dg, -180.f, 180.f);
          scene.camera.pitch = pitch_dg * mjt::DEG_TO_RAD_FACTOR;

          float yaw_dg = scene.camera.yaw * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("Yaw : ", &yaw_dg, -180.f, 180.f);
          scene.camera.yaw = yaw_dg * mjt::DEG_TO_RAD_FACTOR;

          float fov_dg = scene.camera.fov * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("FOV : ", &fov_dg, 0.1f, 180.f);
          scene.camera.fov = fov_dg * mjt::DEG_TO_RAD_FACTOR;

          auto camera_mat = scene.camera.get_matrix();
          ImGui::InputFloat("Camera z near", &scene.camera.z_near);
          ImGui::InputFloat("Camera z far", &scene.camera.z_far);
          scene.camera.z_near = std::min(std::max(scene.camera.z_near, 0.0001f),
                                         scene.camera.z_far - 0.0001f);
          ImGui::Text("Camera matrix : \n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f]",
                      camera_mat[0][0], camera_mat[0][1], camera_mat[0][2],
                      camera_mat[0][3], camera_mat[1][0], camera_mat[1][1],
                      camera_mat[1][2], camera_mat[1][3], camera_mat[2][0],
                      camera_mat[2][1], camera_mat[2][2], camera_mat[2][3],
                      camera_mat[3][0], camera_mat[3][1], camera_mat[3][2],
                      camera_mat[3][3]);
        } else if (scene.selected_scene == mjt::Scene::COMPUTE_TEST_ID) {

          float fov_dg = scene.camera.fov * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("FOV : ", &fov_dg, 0.1f, 180.f);
          scene.camera.fov = fov_dg * mjt::DEG_TO_RAD_FACTOR;

          float pitch_dg = scene.pitch * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("Pitch : ", &pitch_dg, 0.1f, 180.f);
          scene.pitch = pitch_dg * mjt::DEG_TO_RAD_FACTOR;

          ImGui::InputFloat("Height", &scene.height);

          ImGui::SliderFloat("Scale", &scene.scale, 0.1f, 10.f);
          ImGui::SliderFloat("Beach width ", &scene.beach_width, 0.001f, 1.f);
        } else if (scene.selected_scene == mjt::Scene::SPRITE_TEST_ID) {
          ImGui::InputFloat3("Camera position", &scene.camera.position.x);

          float pitch_dg = scene.camera.pitch * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("Pitch : ", &pitch_dg, -180.f, 180.f);
          scene.camera.pitch = pitch_dg * mjt::DEG_TO_RAD_FACTOR;

          float yaw_dg = scene.camera.yaw * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("Yaw : ", &yaw_dg, -180.f, 180.f);
          scene.camera.yaw = yaw_dg * mjt::DEG_TO_RAD_FACTOR;

          float fov_dg = scene.camera.fov * mjt::RAD_TO_DEG_FACTOR;
          ImGui::SliderFloat("FOV : ", &fov_dg, 0.1f, 180.f);
          scene.camera.fov = fov_dg * mjt::DEG_TO_RAD_FACTOR;

          auto camera_mat = scene.camera.get_matrix();
          ImGui::InputFloat("Camera z near", &scene.camera.z_near);
          ImGui::InputFloat("Camera z far", &scene.camera.z_far);
          scene.camera.z_near = std::min(std::max(scene.camera.z_near, 0.0001f),
                                         scene.camera.z_far - 0.0001f);
          ImGui::Text("Camera matrix : \n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f],\n"
                      "[%f, %f, %f, %f]",
                      camera_mat[0][0], camera_mat[0][1], camera_mat[0][2],
                      camera_mat[0][3], camera_mat[1][0], camera_mat[1][1],
                      camera_mat[1][2], camera_mat[1][3], camera_mat[2][0],
                      camera_mat[2][1], camera_mat[2][2], camera_mat[2][3],
                      camera_mat[3][0], camera_mat[3][1], camera_mat[3][2],
                      camera_mat[3][3]);
        } else {
          ImGui::Text("No parameters for this scene.");
        }

        ImGui::EndMenu();
      }

      if (scene.selected_scene == mjt::Scene::GRAPHIC_TEST_ID) {
        if (ImGui::BeginMenu("Objects :")) {

          std::string label = "";
          int id = 0;
          for (auto& m : scene.meshes) {
            ImGui::PushID(id++);

            ImGui::Text("%s", m.name.c_str());
            size_t l = 0;
            label = std::format("{}'s position : ", m.name.c_str());
            ImGui::InputFloat3(label.c_str(), &m.transform.translation[0]);
            ImGui::InputFloat("Scale", &m.transform.scale);
            auto q = m.transform.rotation.quat.get();
            ImGui::InputFloat4("Rotation", &q.r);
            m.transform.rotation = mjt::Rotation{q};
            for (auto v : m.transform.to_matrix().array) {
              label = std::format("({}) [{:.3f}, {:.3f}, {:.3f}, {:.3f}]", l,
                                  v[0], v[1], v[2], v[3]);
              l++;
              ImGui::Text("%s", label.c_str());
            }

            ImGui::PopID();
          }

          ImGui::EndMenu();
        }
      } else if (scene.selected_scene == mjt::Scene::SPRITE_TEST_ID) {
        if (ImGui::BeginMenu("Sprites :")) {

          std::string label = "";
          int id = 0;
          for (auto& s : scene.sprite_collection) {
            ImGui::PushID(id++);

            ImGui::Text("%s", s.name.c_str());
            size_t l = 0;
            label = std::format("{}'s position : ", s.name.c_str());
            ImGui::InputFloat3(label.c_str(), &s.transform.translation[0]);
            ImGui::InputFloat("Scale", &s.transform.scale);
            auto q = s.transform.rotation.quat.get();
            ImGui::InputFloat4("Rotation", &q.r);
            s.transform.rotation = mjt::Rotation{q};
            for (auto v : s.transform.to_matrix().array) {
              label = std::format("({}) [{:.3f}, {:.3f}, {:.3f}, {:.3f}]", l,
                                  v[0], v[1], v[2], v[3]);
              l++;
              ImGui::Text("%s", label.c_str());
            }

            ImGui::PopID();
          }

          ImGui::EndMenu();
        }
      }

      ImGui::EndMainMenuBar();
    }
  }
};

} // namespace bs

auto main(int argc, char* argv[]) -> int {
  if (argc > 1) {
    const char* verbose_lvl_char = argv[1];

    auto verbose_lvl = std::stoul(verbose_lvl_char);
    mjt::Logger::set_log_level(verbose_lvl);

    mjt::Logger::log_trace("Logging trace");
  }

  mjt::Logger::log_info("Running...");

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
