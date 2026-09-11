#pragma once

#include <optional>
#include <utility>
#include <variant>
#include <vector>

#include "app/app.hpp"
#include "backend/surface.hpp"

namespace mjt {

template <typename T> class EventLoop;

template <typename T = std::monostate> class ActiveEventLoop {
  friend EventLoop<T>;
  //== Attributs ==//
  // Attributs from EventLoop
  bool poll;

  bool runned_onced = false;
  bool exit_request = false;
  std::vector<T> user_events_queue = {};
  std::vector<StartCause> new_event_queue = {};
  size_t draw_request = 0;

  using App = IApp<T>;

  //== Methods ==//
  auto handle_app(SdlSurface& surface, App& app) -> bool {
    if (!runned_onced) {
      app.new_event(*this, StartCause{StartCause::Init{}});
      app.resumed(*this);
      runned_onced = true;
      return true;
    } else if (exit_request) {
      app.exiting(*this);
      return false;
    } else {
      handle_window_event(surface, app);
      for (auto&& ev : std::move(new_event_queue)) app.new_event(*this, ev);
      new_event_queue.clear();
      for (auto&& ev : std::move(user_events_queue))
        app.user_event(*this, std::forward<T>(ev));
      user_events_queue.clear();

      if (poll)
        new_event_queue.emplace_back(StartCause::Poll{});
      return true;
    }
  }

  auto handle_window_event(SdlSurface& surface, App& app) -> void {
    for (auto event = surface.pull_event(); event.has_value();
         event = surface.pull_event())
      app.window_event(*this, {event.value()});
  }

public:
  auto exit() -> void { exit_request = true; }
  auto send_user_event(T&& user_event) -> void {
    user_events_queue.emplace_back(std::move(user_event));
  }
};

template <typename T = std::monostate> class EventLoop {
  //== Attributs ==//
  bool pool = true;

  //== Functions ==//

private:
public:
  template <typename App>
  auto run_app(SdlSurface& surface, IApp<T>& app) -> void {
    ActiveEventLoop<T> event_loop{};
    event_loop.poll = pool;

    while (event_loop.handle_app(surface, app));
  }
};
} // namespace mjt