#include "box.hpp"

#include <SDL3/SDL.h>

#include "../core/theme.hpp"

Box::Box(const Context& ctx)
    : Component(ctx) {}

void Box::render() {
  const SDL_FRect rect = this->bounds();

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(this->ctx_.theme.general.outline));
  SDL_RenderRect(this->ctx_.renderer, &rect);

  Component::render();
}
