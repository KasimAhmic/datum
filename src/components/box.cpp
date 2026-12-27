#include "box.hpp"

#include <SDL3/SDL.h>

#include "../core/theme.hpp"

Box::Box(const Context& ctx)
    : Component(ctx) {}

void Box::render() {
  this->draw_outline(this->physical_bounds(), this->ctx_.theme.general.outline);

  Component::render();
}
