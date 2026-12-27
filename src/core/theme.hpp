#pragma once

#include <cstdint>

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>

#include "../sdl.hpp"

#define Spread(color) (color.r), (color.g), (color.b), (color.a)

struct Theme {
  explicit Theme(const std::string& base_path);

  Theme(const Theme&)            = delete;
  Theme& operator=(const Theme&) = delete;

  struct General {
    SDL_Color background;
    SDL_Color outline;
    SDL_Color text;
    SDL_Color x_axis;
    SDL_Color y_axis;
    SDL_Color z_axis;
    SDL_Color a_axis;
    std::uint32_t font_size;
  };

  struct Control {
    struct State {
      SDL_Color base;
      SDL_Color hover;
      SDL_Color active;
    };

    State background;
    State border;
  };

  struct Cursor {
    CursorPtr arrow;
    CursorPtr pointer;
    CursorPtr text;
    CursorPtr wait;
    CursorPtr crosshair;
    CursorPtr progress;
    CursorPtr move;
    CursorPtr not_allowed;
    CursorPtr resize_north_west_south_east;
    CursorPtr resize_north_east_south_west;
    CursorPtr resize_east_west;
    CursorPtr resize_north_south;
    CursorPtr resize_north_west;
    CursorPtr resize_north;
    CursorPtr resize_north_east;
    CursorPtr resize_east;
    CursorPtr resize_south_east;
    CursorPtr resize_south;
    CursorPtr resize_south_west;
    CursorPtr resize_west;
  };

  struct Font {
    struct Definition {
      FontPtr italic;
      FontPtr light;
      FontPtr light_italic;
      FontPtr medium;
      FontPtr medium_italic;
      FontPtr regular;
    };

    Definition small;
    Definition medium;
    Definition large;
  };

  General general;
  Control control;
  Cursor cursor;
  Font font;
};
