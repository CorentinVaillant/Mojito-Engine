#pragma once

#include "backend/vk/image.hpp"
#include "common.hpp"
#include <memory>
#include <set>
namespace mjt {

struct AssetStore {

  using ImgSharedPtr = std::shared_ptr<vk::Image>;

  struct ImgSharedPtrComparator {
    auto operator()(const ImgSharedPtr& lhs,
                              const ImgSharedPtr& rhs) const -> bool {
      return reinterpret_cast<size_t>(lhs.get()) <
             reinterpret_cast<size_t>(rhs.get());
    }
  };

  using ImgWeakPtrSet = std::set<ImgSharedPtr, ImgSharedPtrComparator>;

  ImgWeakPtrSet loaded_textures = {};
  size_t loaded_version = 0;

  //== Constructors ==//
public:
  AssetStore() = default;
  NO_COPY(AssetStore);
  EXPLICIT_MOVE(AssetStore);

  //== Methods ==//
public:
  auto add_image(vk::Image&& image) -> std::shared_ptr<vk::Image> {
    auto shared_img = std::make_shared<vk::Image>(std::move(image));

    loaded_textures.insert(shared_img);
    loaded_version++;
    return shared_img;
  }

  auto add_image(ImgSharedPtr image) -> void {

    loaded_textures.insert(image);
    loaded_version++;
  }

  auto clean() -> void {

    loaded_textures = {};
    loaded_version++;
  }
};

} // namespace mjt