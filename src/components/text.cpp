#include "text.hpp"

#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

Text::Text(const Context& ctx, std::string value)
    : Component(ctx),
      text_{unwrap(make_text(ctx.text_engine, ctx.theme.font.medium.medium.get(), value.c_str(), 0))} {
  this->set_color(ctx.theme.general.text);
  this->update_size();
}

void Text::render() {
  const SDL_FRect dst = this->bounds();

  TTF_DrawRendererText(this->text_.get(), dst.x, dst.y);

  Component::render();
}

void Text::set_font(TTF_Font* font) {
  if (!TTF_SetTextFont(this->text_.get(), font)) {
    spdlog::error("Failed to set text font: {}", SDL_GetError());
    return;
  }

  this->update_size();
}

void Text::set_color(SDL_Color color) { TTF_SetTextColor(this->text_.get(), Spread(color)); }

void Text::update_size() {
  int width{};
  int height{};

  if (!TTF_GetTextSize(this->text_.get(), &width, &height)) {
    spdlog::error("Failed to measure text: {}", SDL_GetError());
    return;
  }

  this->set_width(static_cast<float>(width));
  this->set_height(static_cast<float>(height));
}
