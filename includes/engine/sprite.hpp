#pragma once

#include <memory>
#include <string>
#include <utility>

#include "backend/vk/device_manager.hpp"
#include "backend/vk/enums.hpp"
#include "backend/vk/image.hpp"
#include "backend/vk/image_view.hpp"
#include "backend/vk/vk_utils.hpp"
#include "engine/texture.hpp"
#include "mjt_math/transform.hpp"
#include "mjt_math/vec2.hpp"

namespace mjt {

struct SpriteCreateInfo {
  const char* sprite_name;
  Vec2 texture_offset, extent;
};

struct Sprite {
  std::string name = "";
  Transform transform;
  Vec2 texture_offset, extent;
  std::shared_ptr<vk::ImageView> view;
  Texture texture;

private:
  Sprite(std::string name_, Transform transform_, Vec2 texture_offset_,
         Vec2 extent_, std::shared_ptr<vk::ImageView> view_, Texture texture_)
      : name(std::move(name_)), transform(transform_),
        texture_offset(texture_offset_), extent(extent_),
        view(std::move(view_)), texture(std::move(texture_)) {}

public:
  static auto create(vk::DestroyerFromDevice manager, Texture img,
                     const SpriteCreateInfo& infos, std::string name)
      -> vk::VulkanResult<Sprite> {

    auto view_res =
        vk::ImageView::create(manager, img.image->ref().image_ref(),
                              {.view_type = vk::ImageViewType::Type2D,
                               .format = img.format,
                               .aspects = img.aspects,
                               .base_mip_level = 0,
                               .level_count = 1,
                               .base_array_layer = 0,
                               .layer_count = 1});
    if (!view_res)
      return std::move(view_res.unwrap_err());

    return Sprite{std::move(name),
                  Transform{},
                  infos.texture_offset,
                  infos.texture_offset,
                  std::make_shared<vk::ImageView>(std::move(view_res.unwrap())),
                  img};
  }
};

} // namespace mjt
