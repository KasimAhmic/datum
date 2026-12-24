/**
 * @brief SDL wrapper utilities and RAII session management
 */

#pragma once

#include <memory>
#include <stdexcept>
#include <string>

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

#define SDL_CREATE_WRAPPER(name, type, destory)                                                                        \
  struct name##Deleter {                                                                                               \
    void operator()(type* ptr) const noexcept { destory(ptr); }                                                        \
  };                                                                                                                   \
  using name##Ptr = std::unique_ptr<type, name##Deleter>;

SDL_CREATE_WRAPPER(Window, SDL_Window, SDL_DestroyWindow)
SDL_CREATE_WRAPPER(Renderer, SDL_Renderer, SDL_DestroyRenderer)
SDL_CREATE_WRAPPER(Cursor, SDL_Cursor, SDL_DestroyCursor)

inline WindowPtr make_window(const char* title, int width, int height, SDL_WindowFlags flags) {
  SDL_Window* window = SDL_CreateWindow(title, width, height, flags);

  if (!window) {
    throw std::runtime_error(std::string("Failed to create SDL window: ") + SDL_GetError());
  }

  return WindowPtr{window};
}

inline RendererPtr make_renderer(SDL_Window* window) {
  SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

  if (!renderer) {
    throw std::runtime_error(std::string("Failed to create SDL renderer: ") + SDL_GetError());
  }

  return RendererPtr{renderer};
}

inline CursorPtr make_cursor(SDL_SystemCursor name) {
  SDL_Cursor* cursor = SDL_CreateSystemCursor(name);

  if (!cursor) {
    spdlog::error("Failed to create SDL cursor: {}", SDL_GetError());
    return nullptr;
  }

  return CursorPtr{cursor};
}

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
