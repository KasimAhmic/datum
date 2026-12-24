#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <argparse/argparse.hpp>
#include <spdlog/fmt/fmt.h>
#include <spdlog/spdlog.h>

#include "ico.hpp"
#include "iconset.hpp"

namespace fs = std::filesystem;

namespace {
  struct SurfaceDeleter {
    void operator()(SDL_Surface* surface) const { SDL_DestroySurface(surface); }
  };

  using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;

  constexpr std::array<int, 7> kIcoSizes{16, 24, 32, 48, 64, 128, 256};

  SurfacePtr checked(SDL_Surface* surface, std::string_view action) {
    if (!surface) {
      throw std::runtime_error(fmt::format("{}: {}", action, SDL_GetError()));
    }

    return SurfacePtr{surface};
  }

  SurfacePtr load_source(const std::string& path) {
    const SurfacePtr loaded = checked(IMG_Load(path.c_str()), fmt::format("Failed to load '{}'", path));

    if (loaded->w != loaded->h) {
      throw std::runtime_error(fmt::format("Source image must be square, but is {}x{}", loaded->w, loaded->h));
    }

    return checked(SDL_ConvertSurface(loaded.get(), SDL_PIXELFORMAT_RGBA32), "Failed to convert source image");
  }

  SurfacePtr scale_to(SDL_Surface* source, const int size) {
    SurfacePtr current;
    SDL_Surface* from = source;
    int width         = source->w;

    // Bilinear filtering at exactly 2x averages 2x2 blocks. Shrinking in halving steps avoids the aliasing a single
    // large reduction would cause.
    while (width / 2 >= size) {
      width /= 2;
      current = checked(SDL_ScaleSurface(from, width, width, SDL_SCALEMODE_LINEAR), "Failed to scale image");
      from    = current.get();
    }

    if (width == size) {
      return current ? std::move(current) : checked(SDL_DuplicateSurface(source), "Failed to copy image");
    }

    return checked(SDL_ScaleSurface(from, size, size, SDL_SCALEMODE_LINEAR), "Failed to scale image");
  }

  std::vector<std::byte> encode_png(SDL_Surface* surface) {
    SDL_IOStream* stream = SDL_IOFromDynamicMem();
    if (!stream) {
      throw std::runtime_error(fmt::format("Failed to create memory stream: {}", SDL_GetError()));
    }

    std::vector<std::byte> bytes;
    const bool saved = IMG_SavePNG_IO(surface, stream, false);

    if (saved) {
      const auto* data = static_cast<const std::byte*>(SDL_GetPointerProperty(SDL_GetIOProperties(stream),
                                                                              SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER,
                                                                              nullptr));
      bytes.assign(data, data + SDL_GetIOSize(stream));
    }

    SDL_CloseIO(stream);

    if (!saved) {
      throw std::runtime_error(fmt::format("Failed to encode PNG: {}", SDL_GetError()));
    }

    return bytes;
  }

  void write_file_bytes(const fs::path& path, const std::vector<std::byte>& data) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
      throw std::runtime_error(fmt::format("Failed to open '{}' for writing", path.string()));
    }

    if (!file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()))) {
      throw std::runtime_error(fmt::format("Failed to write '{}'", path.string()));
    }
  }

  void write_ico(SDL_Surface* source, const fs::path& path) {
    std::vector<std::pair<std::uint8_t, std::vector<std::byte>>> images;

    for (const int size : kIcoSizes) {
      const SurfacePtr scaled = scale_to(source, size);

      // A directory entry stores 256 as 0
      images.emplace_back(static_cast<std::uint8_t>(size == 256 ? 0 : size), encode_png(scaled.get()));
    }

    const std::vector<std::byte> ico = create_ico(images);
    if (ico.empty()) {
      throw std::runtime_error("Failed to build ICO data");
    }

    write_file_bytes(path, ico);
    spdlog::info("Wrote {} ({} sizes, {} bytes)", path.string(), images.size(), ico.size());
  }

  void write_iconset(SDL_Surface* source, const fs::path& directory) {
    fs::create_directories(directory);

    for (const auto& [name, type, size] : kIconsetEntries) {
      const SurfacePtr scaled = scale_to(source, size);
      const fs::path file     = directory / name;

      if (!IMG_SavePNG(scaled.get(), file.string().c_str())) {
        throw std::runtime_error(fmt::format("Failed to save '{}': {}", file.string(), SDL_GetError()));
      }
    }

    spdlog::info("Wrote {} ({} images)", directory.string(), kIconsetEntries.size());
  }

  void write_icns(SDL_Surface* source, const fs::path& path) {
    std::vector<IcnsImage> images;
    std::map<int, std::vector<std::byte>> encoded; // Several entries share a size, e.g. 16x16@2x and 32x32

    for (const auto& [name, type, size] : kIconsetEntries) {
      if (!encoded.contains(size)) {
        const SurfacePtr scaled = scale_to(source, size);
        encoded.emplace(size, encode_png(scaled.get()));
      }

      images.push_back({.type = type, .png = encoded.at(size)});
    }

    const std::vector<std::byte> icns = create_icns(images);
    if (icns.empty()) {
      throw std::runtime_error("Failed to build ICNS data");
    }

    write_file_bytes(path, icns);
    spdlog::info("Wrote {} ({} images, {} bytes)", path.string(), images.size(), icns.size());
  }

  struct Output {
    std::string format;
    fs::path path;
  };

  // Parses "<format>:<path>", splitting at the first colon so paths like C:\icons\app.ico stay intact
  Output parse_output(const std::string& spec) {
    const std::size_t separator = spec.find(':');

    if (separator == std::string::npos || separator == 0 || separator + 1 == spec.size()) {
      throw std::invalid_argument(fmt::format("Invalid output '{}', expected <format>:<path>", spec));
    }

    Output output{.format = spec.substr(0, separator), .path = spec.substr(separator + 1)};

    if (output.format != "ico" && output.format != "icns" && output.format != "iconset") {
      throw std::invalid_argument(fmt::format("Invalid output format '{}' in '{}' - allowed formats: {{ico, icns, iconset}}",
                                              output.format,
                                              spec));
    }

    return output;
  }

  void make_icons(const std::string& source_path, const std::vector<Output>& outputs) {
    const SurfacePtr source = load_source(source_path);

    const bool want_large = std::ranges::any_of(outputs, [](const Output& o) { return o.format != "ico"; });

    const int largest = want_large ? kIconsetEntries.back().size : kIcoSizes.back();
    if (source->w < largest) {
      spdlog::warn("Source is {0}x{0}, so sizes up to {1}x{1} will be upscaled", source->w, largest);
    }

    for (const auto& [format, path] : outputs) {
      if (path.has_parent_path()) {
        fs::create_directories(path.parent_path());
      }

      if (format == "ico") {
        write_ico(source.get(), path);
      } else if (format == "icns") {
        write_icns(source.get(), path);
      } else {
        write_iconset(source.get(), path);
      }
    }
  }

} // namespace

int main(int argc, char** argv) {
  argparse::ArgumentParser program("icobun");

  program.add_argument("-s", "--source").required().help("Square source image to generate icons from");
  program.add_argument("-o", "--output")
      .required()
      .append()
      .metavar("FORMAT:PATH")
      .help("Output to generate as <format>:<path>, where format is ico, icns or iconset. May be repeated");

  std::vector<Output> outputs;

  try {
    program.parse_args(argc, argv);

    for (const auto& spec : program.get<std::vector<std::string>>("--output")) {
      outputs.push_back(parse_output(spec));
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    std::cerr << program;

    return 1;
  }

  try {
    make_icons(program.get<std::string>("--source"), outputs);
  } catch (const std::exception& e) {
    spdlog::error("{}", e.what());

    return 1;
  }

  return 0;
}
