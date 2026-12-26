#pragma once

#include "button.hpp"
#include "text.hpp"

class DroButton final : public Button {
public:
  explicit DroButton(const Context& ctx, const std::string& axis);

  void render() override;

  [[nodiscard]] Text& axis_label() const { return this->axis_text_; }
  [[nodiscard]] Text& world_label() const { return this->world_text_; }
  [[nodiscard]] Text& local_label() const { return this->local_text_; }

private:
  double world_;
  double local_;

  Text& axis_text_;
  Component& coords_;
  Text& world_text_;
  Text& local_text_;
};
