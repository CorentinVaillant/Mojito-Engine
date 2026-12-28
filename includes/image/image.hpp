#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <utility>
#include <vector>

#include <stb/stb_image.h>

#include "common.hpp"
#include "mjt_math/swizzle.hpp"
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/result.hpp"
#include "mjt_utils/utils.hpp"

namespace mjt {

enum class ImageFormat { R = 1, RA = 2, RGB = 3, RGBA = 4 };

class CPUImage {
  std::vector<uint8_t> data;
  SVec3 size;
  ImageFormat format;

  //== Constructors ==//
private:
  CPUImage(std::vector<uint8_t>&& data, SVec3 size, ImageFormat format)
      : data(std::move(data)), size(size), format(format) {
    mjtassert(size.x * size.y * size.z * img_format_size(format) ==
                  this->data.size(),
              "The size of data and size does not match !");
  }

  EXPLICIT_COPY(CPUImage);

public:
  struct MissmatchSizes : public IError {

    SVec2 img_size;
    size_t channels;
    size_t data_size;

    MissmatchSizes(SVec2 img_size, size_t channels, size_t data_size)
        : img_size(img_size), channels(channels), data_size(data_size) {}

    [[nodiscard]]
    auto to_string() const -> std::string override {
      size_t prod = img_size.x * img_size.y * channels;
      return std::format(
          "The size of data and size does not match ({}*{}*{} = {} != {}) ",
          img_size.x, img_size.y, channels, prod, data_size);
    }
  };

  struct WrongSize : public IError {
    IVec3 sizes;
    [[nodiscard]]
    auto to_string() const -> std::string override {

      return std::format("Got wrong images sizes ({})", sizes);
    }

    WrongSize(IVec3 sizes) : sizes(sizes) {}
  };

  struct WrongColorFormat : public IError {
    [[nodiscard]]
    auto to_string() const -> std::string override {
      return "Got a wrong color format. ";
    }
  };

  struct StbiFailedToLoad : public IError {
    [[nodiscard]]
    auto to_string() const -> std::string override {
      return "Stbi failed to load the image (either alloc fail or corupt "
             "data) ";
    }
  };

  using CreationError = VariantError<MissmatchSizes, WrongSize,
                                     WrongColorFormat, StbiFailedToLoad>;

  static auto create(std::span<const uint8_t> data, SVec3 size,
                     ImageFormat format) -> Result<CPUImage, CreationError> {
    using R = Result<CPUImage, CreationError>;

    if (size.x * size.y * size.z * img_format_size(format) != data.size())
      return R::err(
          MissmatchSizes{xy(size), img_format_size(format), data.size()});

    return R::ok(
        CPUImage(std::vector<uint8_t>(data.begin(), data.end()), size, format));
  }

  static auto create(std::vector<uint8_t>&& data, SVec3 size,
                     ImageFormat format) -> Result<CPUImage, CreationError> {
    using R = Result<CPUImage, CreationError>;

    if (size.x * size.y * size.z * img_format_size(format) != data.size())
      return R::err(
          MissmatchSizes{xy(size), img_format_size(format), data.size()});

    return R::ok(CPUImage(std::move(data), size, format));
  }

  static auto create(std::filesystem::path path)
      -> Result<CPUImage, VariantError<CreationError, CouldNotOpenFile>> {
    using R = Result<CPUImage, VariantError<CreationError, CouldNotOpenFile>>;

    //-- Oppening the file
    std::basic_fstream<uint8_t> file{path, std::ios::in};
    if (!file.is_open() || file.bad())
      return R::err(CouldNotOpenFile{std::move(path)});

    file.seekg(0, std::ios_base::end);
    auto file_size = file.tellg();
    file.seekg(0, std::ios_base::beg);

    auto file_data = new uint8_t[static_cast<size_t>(file_size)];

    file.read(file_data, file_size);

    // -- Getting the info
    IVec3 isize = IVec3(0, 0, 1);
    int n;
    // uint8_t* data = stbi_load_from_memory(
    //     file_data, static_cast<int>(file_size), &isize.x, &isize.y, &n, 0);

    uint8_t* data = stbi_load(path.c_str(), &isize.x, &isize.y, &n, 0);

    delete[] file_data;

    if (!data)
      return R::err(StbiFailedToLoad{});

    RAIIWrapper<uint8_t*, [](uint8_t* data) -> void { stbi_image_free(data); }>
        data_lock{std::move(data)};

    if (any(isize <= IVec3(0)))
      return R::err(WrongSize{isize});

    // isize is IVec3
    SVec3 size = isize;
    if (0 >= n || n > 4)
      return R::err(WrongColorFormat{});
    auto format = static_cast<ImageFormat>(n);

    std::span<const uint8_t> data_span{data, size.x * size.y * size.z *
                                                 img_format_size(format)};

    auto res = create(data_span, size, format);
    if (!res)
      return R::Err(res.unwrap_err());
    else
      return R::Ok(std::move(res.unwrap()));
  }

  EXPLICIT_MOVE(CPUImage);

  //== Methods ==//
public:
  static inline auto img_format_size(ImageFormat format) -> size_t {
    return static_cast<size_t>(format);
  }

  [[nodiscard]] inline auto get_size() const& -> SVec3 {
    mjtassert(size.x * size.y * size.z * img_format_size(format) == data.size(),
              " Unmatch size got extent : {}, with format size : {}, and vec "
              "size : {}",
              size, img_format_size(format), data.size());
    return this->size;
  }

  [[nodiscard]] inline auto get_format() const& -> ImageFormat {
    return this->format;
  }

  [[nodiscard]] inline auto get_data() const& -> std::span<const uint8_t> {
    return this->data;
  }

  [[nodiscard]] inline auto get_data() & -> std::span<uint8_t> {
    return this->data;
  }

  [[nodiscard]] auto clone() const& -> CPUImage { return *this; }
};

} // namespace mjt