#include "text.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

Text::Text(const Context& ctx, std::string text, TTF_Font* font)
    : Component(ctx),
      text_{std::move(text)},
      font_{font} {
  SDL_Surface* surface = TTF_RenderText_Blended(this->font_, text_.c_str(), 0, {0, 0, 0, 0});

  if (!surface) {
    spdlog::error("Failed to create text surface: {}", SDL_GetError());
  }

  SDL_Texture* texture = SDL_CreateTextureFromSurface(ctx.renderer, surface);

  if (!texture) {
    spdlog::error("Failed to create text texture: {}", SDL_GetError());
  }

  SDL_DestroySurface(surface);

  this->texture_ = texture;
}

void Text::render() {
  SDL_FRect dst = this->bounds();

  SDL_RenderTexture(this->ctx_.renderer, this->texture_, nullptr, &dst);

  spdlog::info("Text texture size: {}x{}", static_cast<int>(dst.w), static_cast<int>(dst.h));

  Component::render();
}
