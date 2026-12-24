#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

struct IconDir {
  std::uint16_t reserved;
  std::uint16_t type;
  std::uint16_t count;
};

struct IconDirEntry {
  std::uint8_t width;
  std::uint8_t height;
  std::uint8_t color_count;
  std::uint8_t reserved;
  std::uint16_t planes;
  std::uint16_t bit_count;
  std::uint32_t bytes_in_res;
  std::uint32_t image_offset;
};

static_assert(sizeof(IconDir) == 6 && sizeof(IconDirEntry) == 16);

inline std::vector<std::byte> create_ico(const std::vector<std::pair<std::uint8_t, std::vector<std::byte>>>& images) {
  std::vector<std::byte> ico_data;

  if (images.empty() || images.size() > std::numeric_limits<std::uint16_t>::max()) {
    return {};
  }

  const IconDir icon_dir{
      .reserved = 0,
      .type     = 1,
      .count    = static_cast<std::uint16_t>(images.size()),
  };

  ico_data.insert(ico_data.end(),
                  reinterpret_cast<const std::byte*>(&icon_dir),
                  reinterpret_cast<const std::byte*>(&icon_dir) + sizeof(icon_dir));

  std::size_t image_offset = sizeof(IconDir) + sizeof(IconDirEntry) * images.size();

  for (const auto& [width, image] : images) {
    const IconDirEntry entry{
        .width        = width,
        .height       = width,
        .color_count  = 0,
        .reserved     = 0,
        .planes       = 1,
        .bit_count    = 32,
        .bytes_in_res = static_cast<std::uint32_t>(image.size()),
        .image_offset = static_cast<std::uint32_t>(image_offset),
    };

    ico_data.insert(ico_data.end(),
                    reinterpret_cast<const std::byte*>(&entry),
                    reinterpret_cast<const std::byte*>(&entry) + sizeof(entry));

    image_offset += image.size();
  }

  for (const auto& [_, image] : images) {
    ico_data.insert(ico_data.end(), image.data(), image.data() + image.size());
  }

  return ico_data;
}
