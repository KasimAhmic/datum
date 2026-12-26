#pragma once

#include <SDL3_ttf/SDL_ttf.h>

#include "button.hpp"
#include "text.hpp"

class TextButton : public Button {
public:
  explicit TextButton(const Context& ctx, const std::string& value);

  [[nodiscard]] const Text& label() const { return this->label_; }

  void render() override;

private:
  Text& label_;
};
