#include "dro_button.hpp"

#include "text.hpp"

DroButton::DroButton(const Context& ctx, const std::string& axis)
    : Button(ctx),
      world_(0.0),
      local_(0.0),
      axis_text_{emplace_child<Text>(axis)},
      coords_{this->emplace_child<Component>()},
      world_text_{this->coords_.emplace_child<Text>(std::format("{:.3f}", this->world_))},
      local_text_{this->coords_.emplace_child<Text>(std::format("{:.3f}", this->local_))} {
  this->set_align_items(YGAlign::YGAlignCenter)
      .set_flex(1)
      .set_flex_direction(YGFlexDirection::YGFlexDirectionRow)
      .set_height_percent(100)
      .set_justify_content(YGJustify::YGJustifySpaceBetween)
      .set_align_items(YGAlign::YGAlignCenter)
      .set_padding(YGEdge::YGEdgeAll, 10);

  this->axis_label().set_font(this->ctx_.theme.font.large.medium.get());
}

void DroButton::render() { Button::render(); }
