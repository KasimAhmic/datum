#include "button.hpp"

#include <SDL3/SDL.h>

#include "../core/theme.hpp"

Button::Button(const Context& ctx)
    : Control(ctx) {}

void Button::render() {
  const SDL_FRect rect  = this->bounds();
  const bool is_hovered = this->hovered();

  SDL_Color background{};
  SDL_Color border{};

  if (this->pressed()) {
    background = this->ctx_.theme.control.background.active;
    border     = this->ctx_.theme.control.border.active;
  } else if (this->hovered()) {
    background = this->ctx_.theme.control.background.hover;
    border     = this->ctx_.theme.control.border.hover;
  } else {
    background = this->ctx_.theme.control.background.base;
    border     = this->ctx_.theme.control.border.base;
  }

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(background));
  SDL_RenderFillRect(this->ctx_.renderer, &rect);

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(border));
  SDL_RenderRect(this->ctx_.renderer, &rect);

  Control::render();
}

void Button::update(Frame& frame) {
  if (this->hovered()) {
    frame.cursor = this->ctx_.theme.cursor.pointer.get();
  }

  Control::update(frame);
}
