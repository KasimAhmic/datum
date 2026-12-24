#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string_view>
#include <vector>

// One image of a macOS iconset. `name` is the file name iconutil expects inside an .iconset directory and `icns_type`
// is the four character code the same image uses inside an .icns file.
struct IconsetEntry {
  std::string_view name;
  std::string_view icns_type;
  int size;
};

inline constexpr std::array<IconsetEntry, 10> kIconsetEntries{{
    {"icon_16x16.png", "icp4", 16},
    {"icon_16x16@2x.png", "ic11", 32},
    {"icon_32x32.png", "icp5", 32},
    {"icon_32x32@2x.png", "ic12", 64},
    {"icon_128x128.png", "ic07", 128},
    {"icon_128x128@2x.png", "ic13", 256},
    {"icon_256x256.png", "ic08", 256},
    {"icon_256x256@2x.png", "ic14", 512},
    {"icon_512x512.png", "ic09", 512},
    {"icon_512x512@2x.png", "ic10", 1024},
}};

struct IcnsImage {
  std::string_view type;
  std::vector<std::byte> png;
};

namespace icns_detail {
  inline constexpr std::size_t kChunkHeaderSize = 8; // 4 byte type + 4 byte big-endian length

  inline void append_u32_be(std::vector<std::byte>& out, const std::uint32_t value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
      out.push_back(static_cast<std::byte>((value >> shift) & 0xFF));
    }
  }

  inline void append_type(std::vector<std::byte>& out, const std::string_view type) {
    for (const char c : type) {
      out.push_back(static_cast<std::byte>(c));
    }
  }
} // namespace icns_detail

// An .icns file is the magic "icns" and the total file length, followed by one chunk per image. Every chunk is a four
// character type, its own length (header included) and the PNG data. All integers are big-endian.
// Returns an empty vector if there are no images, a type is not four characters, or the file would exceed 4 GiB.
inline std::vector<std::byte> create_icns(const std::vector<IcnsImage>& images) {
  using namespace icns_detail;

  if (images.empty()) {
    return {};
  }

  std::uint64_t total = kChunkHeaderSize;
  for (const auto& image : images) {
    if (image.type.size() != 4) {
      return {};
    }

    total += kChunkHeaderSize + image.png.size();
  }

  if (total > std::numeric_limits<std::uint32_t>::max()) {
    return {};
  }

  std::vector<std::byte> icns;
  icns.reserve(static_cast<std::size_t>(total));

  append_type(icns, "icns");
  append_u32_be(icns, static_cast<std::uint32_t>(total));

  for (const auto& image : images) {
    append_type(icns, image.type);
    append_u32_be(icns, static_cast<std::uint32_t>(kChunkHeaderSize + image.png.size()));
    icns.insert(icns.end(), image.png.begin(), image.png.end());
  }

  return icns;
}
