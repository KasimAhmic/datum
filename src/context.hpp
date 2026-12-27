#pragma once

#include <SDL3/SDL.h>

#include "core/theme.hpp"

struct Context {
  SDL_Window* window;
  SDL_Renderer* renderer;
  TTF_TextEngine* text_engine;
  const Theme& theme;
  float pixel_density;
};
