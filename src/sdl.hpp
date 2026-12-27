/**
 * @brief SDL wrapper utilities and RAII session management
 */

#pragma once

#include <expected>
#include <memory>
#include <stdexcept>
#include <string>

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

/**
 * @brief Unwraps a std::expected, throwing an exception if it contains an error.
 *
 * @tparam T The type contained in the std::expected.
 * @param result The std::expected to unwrap.
 * @return T The contained value if present.
 */
template <typename T>
T unwrap(std::expected<T, std::string>&& result) {
  if (!result) {
    throw std::runtime_error(result.error());
  }

  return std::move(*result);
}

/**
 * @brief Unwraps a std::expected, returning nullptr if it contains an error.
 *
 * @tparam T The type contained in the std::expected.
 * @param result The std::expected to unwrap.
 * @return T The contained value if present, or nullptr if there is an error.
 */
template <typename T>
T nullable(std::expected<T, std::string>&& result) {
  if (!result) {
    return nullptr;
  }

  return std::move(*result);
}

template <auto Destroy>
struct Deleter {
  void operator()(auto* p) const noexcept { Destroy(p); }
};

template <typename Ptr, typename Raw>
std::expected<Ptr, std::string> wrap_resource(Raw* raw) {
  if (!raw) {
    return std::unexpected(std::string("Failed to create ") + typeid(Ptr).name() + ": " + SDL_GetError());
  }
  return Ptr{raw};
}

#define SDL_DEFINE_FACTORY(factory_name, create, destroy, Type, PtrName)                                               \
  using PtrName = std::unique_ptr<Type, Deleter<destroy>>;                                                             \
                                                                                                                       \
  template <typename... Args>                                                                                          \
  std::expected<PtrName, std::string> factory_name(Args&&... args) {                                                   \
    Type* raw = create(std::forward<Args>(args)...);                                                                   \
    return wrap_resource<PtrName>(raw);                                                                                \
  }

SDL_DEFINE_FACTORY(make_window, SDL_CreateWindow, SDL_DestroyWindow, SDL_Window, WindowPtr)
SDL_DEFINE_FACTORY(make_renderer, SDL_CreateRenderer, SDL_DestroyRenderer, SDL_Renderer, RendererPtr)
SDL_DEFINE_FACTORY(make_cursor, SDL_CreateCursor, SDL_DestroyCursor, SDL_Cursor, CursorPtr)
SDL_DEFINE_FACTORY(make_system_cursor, SDL_CreateSystemCursor, SDL_DestroyCursor, SDL_Cursor, CursorPtr)
SDL_DEFINE_FACTORY(make_renderer_text_engine,
                   TTF_CreateRendererTextEngine,
                   TTF_DestroyRendererTextEngine,
                   TTF_TextEngine,
                   TextEnginePtr)
SDL_DEFINE_FACTORY(make_font, TTF_OpenFont, TTF_CloseFont, TTF_Font, FontPtr)
SDL_DEFINE_FACTORY(make_text, TTF_CreateText, TTF_DestroyText, TTF_Text, TextPtr)

class SdlSession {
public:
  SdlSession() = default;

  SdlSession(const SdlSession&)            = delete;
  SdlSession& operator=(const SdlSession&) = delete;

private:
  struct Core {
    Core() {
      if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
      }
    }

    ~Core() { SDL_Quit(); }
  };

  struct Ttf {
    Ttf() {
      if (!TTF_Init()) {
        throw std::runtime_error(std::string("TTF_Init failed: ") + SDL_GetError());
      }
    }

    ~Ttf() { TTF_Quit(); }
  };

  struct Mixer {
    Mixer() {
      if (!MIX_Init()) {
        throw std::runtime_error(std::string("MIX_Init failed: ") + SDL_GetError());
      }
    }

    ~Mixer() { MIX_Quit(); }
  };

  Core core_;
  Ttf ttf_;
  Mixer mixer_;
};
