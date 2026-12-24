#pragma once

#include <SDL3/SDL_events.h>

#include "component.hpp"

class Control : public Component {
public:
  explicit Control(const Context& ctx);

  void handle_event(const SDL_Event& event) override;

  [[nodiscard]] bool hovered() const { return this->hovered_; }
  [[nodiscard]] bool pressed() const { return this->pressed_; }

protected:
  virtual void on_mouse_enter(const SDL_MouseMotionEvent& event) {}
  virtual void on_mouse_leave(const SDL_MouseMotionEvent& event) {}
  virtual void on_mouse_move(const SDL_MouseMotionEvent& event) {}
  virtual void on_mouse_down(const SDL_MouseButtonEvent& event) {}
  virtual void on_mouse_up(const SDL_MouseButtonEvent& event) {}
  virtual void on_click(const SDL_MouseButtonEvent& event) {}

private:
  [[nodiscard]] bool contains(float x, float y) const;

  bool hovered_;
  bool pressed_;
};
