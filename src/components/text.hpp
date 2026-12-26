#pragma once

#include <string>

#include <SDL3_ttf/SDL_ttf.h>

#include "component.hpp"

class Text : public Component {
public:
  explicit Text(const Context& ctx, std::string text, TTF_Font* font);

  void render() override;

private:
  std::string text_;
  TTF_Font* font_;
  SDL_Texture* texture_;
};
