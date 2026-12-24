#include "box.hpp"

#include <SDL3/SDL.h>

#include "../style.hpp"

Box::Box(const Context& ctx)
    : Component(ctx) {}

void Box::render() {
  const SDL_FRect rect = this->bounds();

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(Theme::General::Outline));
  SDL_RenderRect(this->ctx_.renderer, &rect);

  Component::render();
}
