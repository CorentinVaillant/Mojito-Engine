#pragma once

#include <ctime>
#include <optional>
#include <variant>

#include <SDL3/SDL_events.h>

namespace mjt {

template <typename T = std::monostate> class ActiveEventLoop;

struct WindowEvent {
  SDL_Event event;
};

struct StartCause {
  struct ResumeTimeReached {
    std::time_t start, requested;
  };
  struct WaitCancelled {
    std::time_t start;
    std::optional<std::time_t> requested;
  };
  struct Poll {};
  struct Init {};

  using Inner = std::variant<ResumeTimeReached, WaitCancelled, Poll, Init>;
  Inner inner;

  operator Inner&() { return inner; }

  StartCause(ResumeTimeReached&& v)
      : inner(std::forward<ResumeTimeReached>(v)) {};
  StartCause(WaitCancelled&& v) : inner(std::forward<WaitCancelled>(v)) {};
  StartCause(Poll&& v) : inner(std::forward<Poll>(v)) {};
  StartCause(Init&& v) : inner(std::forward<Init>(v)) {};

  [[nodiscard]] auto is_init() const { return inner.index() == 3; }
  [[nodiscard]] auto is_poll() const { return inner.index() == 2; }
};

template <typename T = std::monostate> class IApp {
public:
  virtual auto resumed(ActiveEventLoop<T>& event_loop) -> void = 0;
  virtual auto window_event(ActiveEventLoop<T>& event_loop, WindowEvent event)
      -> void = 0;

  virtual auto new_event([[maybe_unused]] ActiveEventLoop<T>& event_loop,
                         [[maybe_unused]] StartCause cause) -> void {}
  virtual auto user_event([[maybe_unused]] ActiveEventLoop<T>& event_loop,
                          [[maybe_unused]] T&& event) -> void {}
  virtual auto about_to_wait([[maybe_unused]] ActiveEventLoop<T>& event_loop)
      -> void {}
  virtual auto suspended([[maybe_unused]] ActiveEventLoop<T>& event_loop)
      -> void {}
  virtual auto exiting([[maybe_unused]] ActiveEventLoop<T>& event_loop)
      -> void {}
};

} // namespace mjt
