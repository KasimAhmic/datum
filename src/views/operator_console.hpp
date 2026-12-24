#pragma once

#include "../components/component.hpp"

class OperatorConsole : public Component {
public:
  OperatorConsole(const Context& ctx);

  void update(Frame& frame) override;
  void render() override;
};
