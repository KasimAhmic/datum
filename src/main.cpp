#define SDL_MAIN_USE_CALLBACKS

#include <cstdint>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

#include "application.hpp"

struct AppState {
  SdlSession sdl;
  Application app;
  std::uint64_t last_update_time = SDL_GetPerformanceCounter();
};

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv) {
  *appstate = nullptr;

  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_NAME_STRING, "Datum");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_VERSION_STRING, "1.0.0");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_IDENTIFIER_STRING, "com.kasimahmic.datum");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_CREATOR_STRING, "Kasim Ahmic");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_COPYRIGHT_STRING, "© 2027 Kasim Ahmic");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_URL_STRING, "https://github.com/KasimAhmic/datum");
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_TYPE_STRING, "application");

  try {
    *appstate = std::make_unique<AppState>().release();
  } catch (const std::exception& e) {
    spdlog::error("Failed to initialize Datum: {}", e.what());

    return SDL_APP_FAILURE;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
  AppState* state = static_cast<AppState*>(appstate);

  const std::uint64_t now = SDL_GetPerformanceCounter();
  const double delta_time = static_cast<double>(now - state->last_update_time) /
                            static_cast<double>(SDL_GetPerformanceFrequency());
  state->last_update_time = now;

  state->app.update(delta_time);
  state->app.render();

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
  return static_cast<AppState*>(appstate)->app.handle_event(*event);
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) { delete static_cast<AppState*>(appstate); }
