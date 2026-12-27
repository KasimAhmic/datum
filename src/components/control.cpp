#include "control.hpp"

#include <SDL3/SDL_events.h>

#include "spdlog/spdlog.h"

Control::Control(const Context& ctx)
    : Component(ctx),
      hovered_{false},
      pressed_{false} {}

bool Control::contains(const float x, const float y) const {
  const SDL_FRect b = this->logical_bounds();

  return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

void Control::handle_event(const SDL_Event& event) {
  switch (event.type) {
  case SDL_EVENT_MOUSE_MOTION: {
    const bool inside = this->contains(event.motion.x, event.motion.y);

    if (inside && !this->hovered_) {
      spdlog::info("Mouse entered control");
      this->on_mouse_enter(event.motion);
    } else if (!inside && this->hovered_) {
      this->on_mouse_leave(event.motion);
    }

    this->hovered_ = inside;

    if (inside || this->pressed_) {
      this->on_mouse_move(event.motion);
    }

    break;
  }

  case SDL_EVENT_MOUSE_BUTTON_DOWN: {
    if (this->contains(event.button.x, event.button.y)) {
      this->pressed_ = true;
      this->on_mouse_down(event.button);
    }

    break;
  }

  case SDL_EVENT_MOUSE_BUTTON_UP: {
    if (this->pressed_) {
      this->pressed_ = false;
      this->on_mouse_up(event.button);

      if (this->contains(event.button.x, event.button.y)) {
        this->on_click(event.button);
      }
    }

    break;
  }

  case SDL_EVENT_WINDOW_MOUSE_LEAVE: {
    if (this->hovered_) {
      this->hovered_ = false;
      this->on_mouse_leave(event.motion);
    }

    break;
  }
  }

  Component::handle_event(event);
}
