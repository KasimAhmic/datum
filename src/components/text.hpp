#pragma once

#include <string>
#include <tuple>

#include <SDL3_ttf/SDL_ttf.h>

#include "component.hpp"

class Text : public Component {
public:
  explicit Text(const Context& ctx, std::string value);

  void render() override;
  void set_font(TTF_Font* font);
  void set_color(SDL_Color color) { this->color_ = color; }

private:
  std::string value_;
  TTF_Font* font_;
  SDL_Color color_;
  SDL_Texture* texture_;

  std::tuple<SDL_Texture*, float, float> make_texture();
};
