#pragma once

#include <condition_variable>
#include <memory>
#include <mutex>
#include <vector>

#include "backend/vk/queue.hpp"
#include "backend/vk/queue_family.hpp"
#include "common.hpp"
#include "mjt_utils/log.hpp"

namespace mjt::vk {

class Backend;

class QueuePool {
  friend Backend;

  //== Inner types ==//
private:
  struct Slot {
    QueueRef queue;
    bool in_use = false;
  };

public:
  class Handle {
    friend QueuePool;
    //== Attributs ==//
  private:
    QueueRef queue;
    QueuePool* pool;

    //== Constructors ==//
  public:
    Handle(Handle&& rval) noexcept : Handle(static_cast<Handle&>(rval)) {
      rval.invalidate();
    }
    auto operator=(Handle&& rval) noexcept -> Handle& {
      if (this != &rval) {
        if (this->is_valid())
          destroy();
        *this = static_cast<Handle&>(rval);
        rval.invalidate();
      }
      return *this;
    }
    ~Handle() noexcept {
      if (is_valid()) {
        destroy();
        invalidate();
      }
    }

  private:
    EXPLICIT_COPY(Handle);
    Handle(QueueRef queue, QueuePool& pool) : queue(queue), pool(&pool) {}

    //== Getters ==//
  public:
    [[nodiscard]] inline auto get() -> QueueRef& { return queue; }
    [[nodiscard]] inline auto get() const -> const QueueRef& { return queue; }
    [[nodiscard]] inline auto operator->() -> QueueRef* { return &queue; }
    [[nodiscard]] inline auto operator->() const -> const QueueRef* {
      return &queue;
    }

    //== Methods ==//
  private:
    [[nodiscard]]
    inline auto is_valid() noexcept -> bool {
      return pool != nullptr;
    }
    inline auto invalidate() noexcept -> void { pool = nullptr; }
    inline auto destroy() noexcept -> void { pool->release(queue); }
  };

  //== Attributs ==//
private:
  std::vector<QueueFamily> families;
  std::vector<Slot> slots;
  std::unique_ptr<std::mutex> mutex = std::make_unique<std::mutex>();
  std::unique_ptr<std::condition_variable> cv =
      std::make_unique<std::condition_variable>();

  //== Constructors ==//
private:
  NO_COPY(QueuePool);
  QueuePool(std::vector<QueueFamily>&& fams) : families(std::move(fams)) {
    for (auto& f : families)
      for (auto& q : f.queues) slots.emplace_back(q, false);
  }

public:
  QueuePool(QueuePool&&) noexcept = default;
  auto operator=(QueuePool&&) noexcept -> QueuePool& = default;

  ~QueuePool() = default;

  //== Methods ==//
private:
  auto release(QueueRef queue) -> void {
    {
      std::unique_lock lock{*mutex};
      for (auto& slot : slots) {
        if (slot.queue == queue) {
          slot.in_use = false;
          break;
        }
      }
    }
    cv->notify_one();
  }

public:
  ///@brief acquire a queue with `required` capabilities.
  /// Will waits if all of the corresponding queues are already taken.
  ///@return `nullopt` if no such queue exist.
  auto acquire(QueueFlags required, bool presentable = false)
      -> std::optional<Handle> {
    bool exist = false;
    for (auto& s : slots) {
      if ((s.queue.capabilities().flags.flags & required.flags) ==
              required.flags &&
          (/*p1 -> p2*/ !presentable || s.queue.capabilities().present)) {
        exist = true;
        break;
      }
    }

    if (!exist)
      return std::nullopt;

    std::unique_lock lock(*mutex);

    cv->wait(lock, [&]() -> bool {
      for (auto& slot : slots)
        if (!slot.in_use &&
            ((slot.queue.capabilities().flags.flags & required.flags) ==
                 required.flags &&
             (/*p1 => p2*/ !presentable || slot.queue.capabilities().present)))
          return true;
      return false;
    });
    for (auto& s : slots) {
      if (!s.in_use &&
          ((s.queue.capabilities().flags.flags & required.flags) ==
               required.flags &&
           (/*p1 => p2*/ !presentable || s.queue.capabilities().present))) {
        s.in_use = true;
        return Handle(s.queue, *this);
      }
    }

    // UNREACHABLE
    Logger::log_warning("Reached unrechable ({}::{}::{}).", __FILE__,
                        __FUNCTION__, __LINE__);
    return std::nullopt;
  }

  ///@brief acquire a queue with `required` capabilities.
  ///@return `nullopt` if no such queue exist or if all the corresponding
  /// queue
  /// are taken.
  auto try_acquire(QueueFlags required, bool presentable = false)
      -> std::optional<Handle> {
    std::unique_lock lock(*mutex);
    for (auto& s : slots) {
      if (!s.in_use &&
          ((s.queue.capabilities().flags.flags & required.flags) ==
               required.flags &&
           (/*p1 => p2*/ !presentable || s.queue.capabilities().present))) {
        s.in_use = true;
        return Handle(s.queue, *this);
      }
    }
    return std::nullopt;
  }

  ///@brief return the dedicated family to a capability
  ///@return `nullopt` if the familly does not exist.
  [[nodiscard]] auto dedicated_family(QueueFlags cap) const
      -> std::optional<uint32_t> {
    const auto cap_bit = static_cast<uint32_t>(cap);

    for (auto& family : families)
      if (family.capabilities.flags.flags == cap_bit)
        return family.family_index;

    for (auto& family : families)
      if (family.capabilities.flags.flags & cap_bit)
        return family.family_index;
    return std::nullopt;
  }

  ///@return all the familly indices present.
  [[nodiscard]]
  auto all_family_indices() const -> std::vector<uint32_t> {
    std::vector<uint32_t> result;
    result.reserve(families.size());
    for (auto& f : families) { result.push_back(f.family_index); }
    return result;
  }
};

} // namespace mjt::vk