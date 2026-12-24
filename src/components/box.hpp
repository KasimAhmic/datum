#pragma once

#include "component.hpp"

class Box : public Component {
public:
  explicit Box(const Context& ctx);

  void render() override;
};
