#pragma once

#include "image/image.hpp"
#include "mjt_utils/assert.hpp"
#include <concepts>
#include <memory>

namespace mjt {

enum class ImageWrapping {
  Reapeat,
  Mirror,
  ClampEdge,
  ClampBorder,
};

enum class ImageFilter {
  Nearest,
  Linear,
  Cubic,
};

struct Sampler {
  ImageWrapping wrap;
  ImageFilter mag_filt, min_filt;
};

template <typename DataPtr>
concept ImageLike = requires(DataPtr ptr) {
  { *ptr } -> std::convertible_to<const Image&>;
};

template <typename DataPtr>
  requires ImageLike<DataPtr>
class ImageView {
  std::vector<DataPtr> images;
  Sampler sampler;

  //== Constructors ==//
public:
  ImageView(std::vector<DataPtr>&& images, Sampler sampler)
      : images(std::move(images)), sampler(sampler) {
    mjt::mjtassert(this->images.size() > 0,
                   "The size of the image vector must be greater than 0.");
  }

  ImageView(DataPtr&& image, Sampler sampler)
      : ImageView(std::vector<DataPtr>{std::forward<DataPtr>(image)}, sampler) {
  }

  //== Methods ==//
  [[nodiscard]]
  operator ImageView<const Image*>() const& {
    std::vector<const Image*> vec{this->images.size()};
    for (size_t i = 0; i < images.size(); i++) {
      auto& img = *vec[i];
      vec[i] = &img;
    }
    return {std::move(vec), sampler};
  }
};

using ImageViewSharedPtr = ImageView<std::shared_ptr<const Image>>;
using ImageViewUniquePtr = ImageView<std::unique_ptr<const Image>>;
using ImageViewPtr = ImageView<const Image*>;

} // namespace mjt