#include "button.hpp"

#include <SDL3/SDL.h>

#include "../style.hpp"

Button::Button(const Context& ctx)
    : Control(ctx) {}

void Button::render() {
  const SDL_FRect rect  = this->bounds();
  const bool is_hovered = this->hovered();

  Color background{};
  Color border{};

  if (this->pressed()) {
    background = Theme::Control::Background::Active;
    border     = Theme::Control::Border::Active;
  } else if (this->hovered()) {
    background = Theme::Control::Background::Hover;
    border     = Theme::Control::Border::Hover;
  } else {
    background = Theme::Control::Background::Base;
    border     = Theme::Control::Border::Base;
  }

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(background));
  SDL_RenderFillRect(this->ctx_.renderer, &rect);

  SDL_SetRenderDrawColor(this->ctx_.renderer, Spread(border));
  SDL_RenderRect(this->ctx_.renderer, &rect);

  Control::render();
}

void Button::update(Frame& frame) {
  if (this->hovered()) {
    frame.cursor = Theme::Cursor::Pointer.get();
  }

  Control::update(frame);
}
