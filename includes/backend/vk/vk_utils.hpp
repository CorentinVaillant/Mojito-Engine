#pragma once
#include <concepts>
#include <deque>
#include <functional>
#include <optional>
#include <source_location>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

#define VK_NO_PROTOTYPES
#include <volk/volk.h>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

#include "common.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_math/vec4.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"
#include "mjt_utils/result.hpp"

namespace mjt::vk {
//=============Constantants utils=============//
static constexpr size_t STD_430_ALIGNEMENT = 16;

//=============Conversion utils=============//

static inline auto to_extent2D(const U32Vec2& vec) -> VkExtent2D {
  return {.width = vec.x, .height = vec.y};
}

static inline auto to_extent3D(const U32Vec2& vec, uint32_t depth = 1)
    -> VkExtent3D {
  return {.width = vec.x, .height = vec.y, .depth = depth};
}

static inline auto to_extent3D(const U32Vec3& vec) -> VkExtent3D {
  return {.width = vec.x, .height = vec.y, .depth = vec.z};
}

static inline auto to_offset3D(const I32Vec2& vec, int32_t z_offset = 1)
    -> VkOffset3D {
  return VkOffset3D{vec.x, vec.y, z_offset};
}

static inline auto to_offset3D(const I32Vec3& vec) -> VkOffset3D {
  return VkOffset3D{vec.x, vec.y, vec.z};
}

//=============Handlers utils=============//

///@class HandleRef
///@anchor HandleRef
///@brief Wrapper for a non null handle.
///@tparam H : The handle.
template <typename H> class HandleRef {
  template <typename> friend class HandleRef;

protected:
  ///@brief Wrapped value
  H _val = VK_NULL_HANDLE;

  //== Constructors ==//
private:
  HandleRef() = default;
  HandleRef(H v) : _val(v) {};

public:
  static auto try_from(H v) -> std::optional<HandleRef> {
    if (v != VK_NULL_HANDLE)
      return {HandleRef(v)};
    else
      return std::nullopt;
  }

  HandleRef(const HandleRef& v) = default;
  auto operator=(const HandleRef& v) -> HandleRef& = default;

  //== Getters ==//
public:
  ///@fn raw() const -> const H
  ///@brief Use this function to get the raw wrapped type
  [[nodiscard]] auto inline raw() const -> const H { return _val; }
  ///@fn raw() -> H
  ///@brief Use this function to get the raw wrapped type
  auto inline raw() -> H { return _val; }

  [[nodiscard]] auto inline get_const() const -> HandleRef<const H> {
    return _val;
  }

  //@fn ptr() const -> const H*
  [[nodiscard]] auto inline ptr() const -> const H* { return &_val; }

  inline operator H() { return raw(); }
  inline operator const H() const { return raw(); }
  inline operator const HandleRef<const H>() const { return raw(); }

  inline auto operator*() const -> const H { return raw(); }
  inline auto operator*() -> H { return raw(); }

  inline auto operator==(const H raw_val) const -> bool {
    return _val == raw_val;
  }
  inline auto operator==(const HandleRef other) const -> bool {
    return _val == other._val;
  }
};

///@def HANDLE_REF_USING(Handle)
///@brief A usefull using macro for inherited types
#define HANDLE_REF_USING(Handle)                                               \
  using HandleRef<Handle>::try_from;                                           \
  using HandleRef<Handle>::operator=;

// --------------------------

template <typename H, typename Destroyer> class HandlerLock {
protected:
  H handle;
  Destroyer destroyer;

  //== Constructors ==//
private:
  EXPLICIT_COPY(HandlerLock);

public:
  HandlerLock(H value, Destroyer destroyer)
      : handle(value), destroyer(destroyer) {}

  HandlerLock(HandlerLock&& rval) noexcept
      : HandlerLock(static_cast<HandlerLock&>(rval)) {
    rval.invalidate();
  }

  auto operator=(HandlerLock&& rval) noexcept -> HandlerLock& {
    if (this != &rval) {
      if (this->is_valid())
        this->destroy();

      *this = rval;
      rval.invalidate();
    }
    return *this;
  }

  ~HandlerLock() noexcept {
    if (!is_valid())
      return;
    destroy();
    invalidate();
  }

  //== Methods ==//
public:
  auto ref() const -> HandleRef<H> {
    mjtassert(is_valid(),
              "The HandlerLock must be valid to be convert into a valid ref");
    return HandleRef<H>::try_from(handle).value();
  }

  operator HandleRef<H>() { return ref(); }

  operator HandleRef<const H>() const { return ref(); }

  auto raw() const -> H { return ref().raw(); }

  auto discard() && -> HandleRef<H> {
    auto res = ref();
    invalidate();
    return res;
  }

  auto get_destroyer() const -> const Destroyer& { return destroyer; }

protected:
  auto invalidate() noexcept -> void { handle = VK_NULL_HANDLE; }
  [[nodiscard]] auto is_valid() const noexcept -> bool {
    return handle != VK_NULL_HANDLE;
  }
  auto destroy() noexcept -> void { destroyer.destroy(handle); }
};

template <typename Destroyer, typename... Handles> class HandlerLockCollection {
protected:
  Destroyer destroyer;
  std::tuple<Handles...> handles;

  using HandleRefType = std::tuple<HandleRef<Handles>...>;

  //== Constructors ==//
private:
  EXPLICIT_COPY(HandlerLockCollection);

public:
  HandlerLockCollection(Destroyer destroyer, Handles... values)
      : destroyer(destroyer), handles(std::forward<Handles>(values)...) {}
  HandlerLockCollection(Destroyer destroyer,
                        HandlerLock<Handles, Destroyer>&&... values)
      : destroyer(destroyer), handles(values.raw()...) {}

  HandlerLockCollection(HandlerLockCollection&& rval) noexcept
      : HandlerLockCollection(static_cast<HandlerLockCollection&>(rval)) {
    rval.invalidate();
  }

  auto operator=(HandlerLockCollection&& rval) noexcept
      -> HandlerLockCollection& {
    if (this != &rval) {
      if (this->is_valid())
        this->destroy();

      *this = rval;
      rval.invalidate();
    }
    return *this;
  }

  ~HandlerLockCollection() noexcept {
    if (!is_valid())
      return;
    destroy();
    invalidate();
  }

  //== Methods ==//
public:
  auto get_ref() -> HandleRefType {
    mjtassert(is_valid_full(),
              "The collection must be valid to get its handles");
    return std::apply(
        [](auto... h) -> auto {
          return std::tuple<HandleRef<decltype(h)>...>{
              HandleRef<decltype(h)>::try_from(h).value()...};
        },
        handles);
  }

  operator HandleRefType() { return get_ref(); }

protected:
  auto invalidate() noexcept -> void { std::get<0>(handles) = VK_NULL_HANDLE; }
  [[nodiscard]] auto is_valid() const noexcept -> bool {
    return std::get<0>(handles) != VK_NULL_HANDLE;
  }
  [[nodiscard]] auto is_valid_full() const noexcept -> bool {
    return std::apply(
        [](auto... h) -> auto { return ((h != VK_NULL_HANDLE) && ...); },
        handles);
  }
  auto destroy() noexcept -> void {
    std::apply(
        [&](auto... handle) -> auto { (destroyer.destroy(handle), ...); },
        handles);
  }
};

template <typename Destroyer> class HandleDestructionQueue {
  using Functor = std::function<void(Destroyer&)>;

  Destroyer destroyer;
  std::deque<Functor> delete_queue = {};

public:
  //== Constructors ==//
  NO_COPY(HandleDestructionQueue);
  EXPLICIT_MOVE(HandleDestructionQueue);
  HandleDestructionQueue(Destroyer&& destroyer)
      : destroyer(std::forward<Destroyer>(destroyer)) {}

  ~HandleDestructionQueue() noexcept { clear(); }

  //== Methods ==//
  auto get_destroyer() & -> Destroyer& { return destroyer; }

  template <typename Handle, typename SuperDestroyer = Destroyer>
    requires std::is_base_of_v<SuperDestroyer, Destroyer>
  auto add(HandlerLock<Handle, SuperDestroyer>&& val) -> HandleRef<Handle>& {
    auto raw_val = val.raw();

    delete_queue.emplace_back([raw_val](Destroyer& destroyer) -> void {
      destroyer.destroy(raw_val);
    });

    return HandleRef<Handle>(val.discard());
  }

  auto add_functor(Functor&& functor) {
    delete_queue.emplace_back(std::forward<Functor>(functor));
  }

  auto clear() noexcept {
    for (auto& func : delete_queue) func(destroyer);
    delete_queue.clear();
  }
};

// ----------------------------

class Error : public IError {
  VkResult code = VK_ERROR_UNKNOWN; // Should not be VK_SUCCESS.
  const char* location = nullptr;
  std::optional<std::source_location> source_location = std::nullopt;

public:
  [[nodiscard]] auto get_code() const -> auto { return code; }

  Error(VkResult code) : code(code) {
    if (code == VK_SUCCESS)
      Logger::log_warning("mjt::vk::Error with VK_SUCCESS value created.");
  }
  Error(VkResult code, const char* location,
        std::optional<std::source_location> source_location = std::nullopt)
      : code(code), location(location),
        source_location(std::move(source_location)) {}
  operator VkResult() const { return code; }
  [[nodiscard]] auto to_string() const -> std::string override {

    std::stringstream location_info;
    if (location) {
      location_info << location;
      if (source_location.has_value())
        location_info << "in function " << source_location->function_name()
                      << " line " << source_location->line() << "in file "
                      << source_location->file_name();
    } else
      location_info << "Unknowed location.";

    return std::format(R"(Vulkan Error "{}" at {})", string_VkResult(code),
                       std::string{location_info.str()});
  }
};
struct Ok {};

template <std::size_t N> struct FixedString {
  char value[N]{};

  constexpr FixedString(const char (&str)[N]) { std::copy_n(str, N, value); }

  constexpr operator const char*() const { return value; }
};

template <FixedString MSG> class MessageError : public IError {
  Error err;

public:
  MessageError(const Error& err) : err(err) {}
  MessageError(Error&& err) : err(std::forward<Error>(err)) {}

public:
  auto get_err() const -> auto& { return err; }

  [[nodiscard]] auto to_string() const -> std::string final {
    return std::format("{}, {}", MSG.value, err.to_string());
  }
};

template <typename T = Ok> using VulkanResult = Result<T, Error>;

static inline auto vulkan_result(
    VkResult result, const char* location,
    std::optional<std::source_location> source_location = std::nullopt)
    -> VulkanResult<> {
  if (result == VK_SUCCESS) {
    return VulkanResult<>::ok({});
  } else {
    return VulkanResult<>::err(Error{result, location, source_location});
  }
}

#define MakeVulkanResult(x)                                                    \
  mjt::vk::vulkan_result(x, #x, std::source_location::current())

///@fn compressed_version_to_uvec4
///@brief Use this function to pass from a vulkan compressed version into an
/// uint32_t to a U32Vec4 friendlier version.
///@return a vec4 with {variant, major, minor, patch} versions numbers.
static constexpr auto compressed_version_to_uvec4(uint32_t vk_version)
    -> U32Vec4 {
  constexpr uint32_t VARIANT_MASK = 0x7u << 29;
  constexpr uint32_t MAJOR_MASK = 0x7Fu << 22;
  constexpr uint32_t MINOR_MASK = 0x3FFu << 12;
  constexpr uint32_t PATCH_MASK = 0xFFFu;
  static_assert(VARIANT_MASK + MAJOR_MASK + MINOR_MASK + PATCH_MASK == ~0u);

  return U32Vec4{
      vk_version >> 29,
      (vk_version & MAJOR_MASK) >> 22,
      (vk_version & MINOR_MASK) >> 12,
      vk_version & PATCH_MASK,
  };
}

template <typename T>
concept GpuUploadable = std::copy_constructible<T>;

} // namespace mjt::vk
