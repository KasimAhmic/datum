#include "text_button.hpp"

#include "text.hpp"

TextButton::TextButton(const Context& ctx, const std::string& value)
    : Button{ctx},
      label_{emplace_child<Text>(value)} {
  this->set_align_items(YGAlign::YGAlignCenter).set_justify_content(YGJustify::YGJustifyCenter);
}

void TextButton::render() { Button::render(); }
