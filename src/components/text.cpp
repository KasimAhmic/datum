#include "text.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

// TODO: Migrate this code to use TTF_TextEngine.
//       Should've used this from the beginning to avoid needing to manually recreate textures
//       every time the text needs to change.
Text::Text(const Context& ctx, std::string value)
    : Component(ctx),
      value_{std::move(value)},
      font_{this->ctx_.theme.font.dm_mono.medium.get()},
      color_{this->ctx_.theme.general.text} {
  const auto& [texture, width, height] = this->make_texture();

  this->texture_ = texture;
  this->set_width(width);
  this->set_height(height);
}

void Text::render() {
  SDL_FRect dst = this->bounds();

  SDL_SetTextureColorMod(this->texture_, this->color_.r, this->color_.g, this->color_.b);
  SDL_RenderTexture(this->ctx_.renderer, this->texture_, nullptr, &dst);

  Component::render();
}

void Text::set_font(TTF_Font* font) {
  this->font_ = font;

  const auto& [texture, width, height] = this->make_texture();

  this->texture_ = texture;
  this->set_width(width);
  this->set_height(height);
}

std::tuple<SDL_Texture*, float, float> Text::make_texture() {
  SDL_Surface* surface = TTF_RenderText_Blended(this->font_, this->value_.c_str(), 0, {255, 255, 255, 255});

  if (!surface) {
    spdlog::error("Failed to create text surface: {}", SDL_GetError());
    return {nullptr, 0.0f, 0.0f};
  }

  SDL_Texture* texture = SDL_CreateTextureFromSurface(this->ctx_.renderer, surface);

  if (!texture) {
    spdlog::error("Failed to create text texture: {}", SDL_GetError());
    SDL_DestroySurface(surface);
    return {nullptr, 0.0f, 0.0f};
  }

  const std::tuple<SDL_Texture*, float, float> result{texture,
                                                      static_cast<float>(surface->w),
                                                      static_cast<float>(surface->h)};

  SDL_DestroySurface(surface);

  return result;
}
