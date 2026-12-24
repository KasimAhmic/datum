#pragma once

#include "control.hpp"

class Button : public Control {
public:
  explicit Button(const Context& ctx);

  void render() override;
  void update(Frame& frame) override;
};
