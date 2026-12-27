#include "application.hpp"

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_video.h>
#include <spdlog/spdlog.h>
#include <yoga/YGNode.h>

#include "sdl.hpp"
#include "views/operator_console.hpp"

Application::Application()
    : window_{unwrap(make_window("Datum",
                                 1280,
                                 720,
                                 SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY))},
      renderer_{unwrap(make_renderer(this->window_.get(), nullptr))},
      text_engine_{unwrap(make_renderer_text_engine(this->renderer_.get()))},
      theme_{SDL_GetBasePath()},
      ctx_{
          .window        = this->window_.get(),
          .renderer      = this->renderer_.get(),
          .text_engine   = this->text_engine_.get(),
          .theme         = this->theme_,
          .pixel_density = SDL_GetWindowPixelDensity(this->window_.get()),
      },
      root_{std::make_unique<Component>(this->ctx_)} {
  if (!SDL_SetWindowMinimumSize(this->window_.get(), 800, 600)) {
    spdlog::warn("Failed to set minimum window size: {}", SDL_GetError());
  }

  if (!SDL_SetRenderVSync(this->renderer_.get(), 1)) {
    spdlog::warn("Failed to enable VSync: {}", SDL_GetError());
  }

  this->root_->emplace_child<OperatorConsole>()
      .set_align_items(YGAlign::YGAlignCenter)
      .set_gap(YGGutter::YGGutterAll, 5)
      .set_width_percent(100)
      .set_height_percent(100)
      .set_padding(YGEdge::YGEdgeAll, 5);

// TODO: Remove this or make it configurable somehow
#ifdef _DEBUG
  int count{};
  SDL_DisplayID* displays = SDL_GetDisplays(&count);

  SDL_DisplayID target_display = (displays && count > 1) ? displays[1] : 0;
  SDL_free(displays);

  SDL_PropertiesID props = SDL_CreateProperties();

  SDL_SetWindowPosition(this->window_.get(),
                        SDL_WINDOWPOS_CENTERED_DISPLAY(target_display),
                        SDL_WINDOWPOS_CENTERED_DISPLAY(target_display));
#endif

  if (!SDL_ShowWindow(this->window_.get())) {
    spdlog::warn("Failed to show window: {}", SDL_GetError());
  }
}

Application::~Application() {
  this->root_.reset(); // IMPORTANT: Destroy all components before destroying the renderer and window

  if (this->renderer_.get()) {
    SDL_DestroyRenderer(this->renderer_.get());
  }

  if (this->window_.get()) {
    SDL_DestroyWindow(this->window_.get());
  }
}

void Application::update(const double delta) {
  const float density = SDL_GetWindowPixelDensity(this->window_.get());

  if (density > 0.0f && density != this->ctx_.pixel_density) {
    this->ctx_.pixel_density = density;
    this->root_->on_pixel_density_changed();
  }

  int w{};
  int h{};
  SDL_GetWindowSize(this->window_.get(), &w, &h);

  YGNodeCalculateLayout(this->root_->node(), w, h, YGDirectionLTR);

  Frame frame{
      .delta  = delta,
      .cursor = this->ctx_.theme.cursor.arrow.get(),
  };

  this->root_->update(frame);

  if (SDL_GetCursor() != frame.cursor) {
    SDL_SetCursor(frame.cursor);
  }
}

void Application::render() {
  SDL_SetRenderDrawColor(this->renderer_.get(), Spread(this->ctx_.theme.general.background));
  SDL_RenderClear(this->renderer_.get());

  this->root_->render();

  SDL_RenderPresent(this->renderer_.get());
}

SDL_AppResult Application::handle_event(const SDL_Event& event) {
  if (event.type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }

  this->root_->handle_event(event);

  return SDL_APP_CONTINUE;
}
