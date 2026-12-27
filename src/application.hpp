#pragma once

#include <memory>

#include <SDL3/SDL.h>

#include "components/component.hpp"
#include "context.hpp"
#include "core/theme.hpp"
#include "sdl.hpp"

class Application {
public:
  explicit Application();
  ~Application();

  Application(const Application&)            = delete;
  Application& operator=(const Application&) = delete;
  Application(Application&&)                 = delete;
  Application& operator=(Application&&)      = delete;

  void update(double delta);
  void render();
  SDL_AppResult handle_event(const SDL_Event& event);

private:
  WindowPtr window_;
  RendererPtr renderer_;
  TextEnginePtr text_engine_;
  Theme theme_;
  Context ctx_;
  std::unique_ptr<Component> root_;
};
