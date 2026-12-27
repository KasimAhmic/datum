#pragma once

#include <string>

#include <SDL3_ttf/SDL_ttf.h>

#include "component.hpp"

class Text : public Component {
public:
  explicit Text(const Context& ctx, std::string value);

  void render() override;
  void set_font(TTF_Font* font);
  void set_color(SDL_Color color);
  void on_pixel_density_changed() override;

private:
  TextPtr text_;

  void update_size();
};
