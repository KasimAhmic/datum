#pragma once

#include <cstdint>

#include <SDL3/SDL.h>

#include "sdl.hpp"

#define Spread(color) (color.r), (color.g), (color.b), (color.a)

struct Color {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
  std::uint8_t a;
};

namespace Theme {
  namespace Cursor {
    inline CursorPtr Default                  = nullptr;
    inline CursorPtr Pointer                  = nullptr;
    inline CursorPtr Text                     = nullptr;
    inline CursorPtr Wait                     = nullptr;
    inline CursorPtr Crosshair                = nullptr;
    inline CursorPtr Progress                 = nullptr;
    inline CursorPtr Move                     = nullptr;
    inline CursorPtr NotAllowed               = nullptr;
    inline CursorPtr ResizeNorthWestSouthEast = nullptr;
    inline CursorPtr ResizeNorthEastSouthWest = nullptr;
    inline CursorPtr ResizeEastWest           = nullptr;
    inline CursorPtr ResizeNorthSouth         = nullptr;
    inline CursorPtr ResizeNorthWest          = nullptr;
    inline CursorPtr ResizeNorth              = nullptr;
    inline CursorPtr ResizeNorthEast          = nullptr;
    inline CursorPtr ResizeEast               = nullptr;
    inline CursorPtr ResizeSouthEast          = nullptr;
    inline CursorPtr ResizeSouth              = nullptr;
    inline CursorPtr ResizeSouthWest          = nullptr;
    inline CursorPtr ResizeWest               = nullptr;
  } // namespace Cursor

  namespace General {
    inline constexpr Color Background = {25, 25, 25, 255};
    inline constexpr Color Outline    = {85, 85, 85, 255};
  } // namespace General

  namespace Control {
    namespace Background {
      inline constexpr Color Base   = {51, 51, 51, 255};
      inline constexpr Color Hover  = {60, 60, 60, 255};
      inline constexpr Color Active = {40, 40, 40, 255};
    } // namespace Background

    namespace Border {
      inline constexpr Color Base   = {85, 85, 85, 255};
      inline constexpr Color Hover  = {95, 95, 95, 255};
      inline constexpr Color Active = {75, 75, 75, 255};
    } // namespace Border
  } // namespace Control

  inline void init() {
    Theme::Cursor::Default                  = make_cursor(SDL_SYSTEM_CURSOR_DEFAULT);
    Theme::Cursor::Pointer                  = make_cursor(SDL_SYSTEM_CURSOR_POINTER);
    Theme::Cursor::Text                     = make_cursor(SDL_SYSTEM_CURSOR_TEXT);
    Theme::Cursor::Wait                     = make_cursor(SDL_SYSTEM_CURSOR_WAIT);
    Theme::Cursor::Crosshair                = make_cursor(SDL_SYSTEM_CURSOR_CROSSHAIR);
    Theme::Cursor::Progress                 = make_cursor(SDL_SYSTEM_CURSOR_PROGRESS);
    Theme::Cursor::Move                     = make_cursor(SDL_SYSTEM_CURSOR_MOVE);
    Theme::Cursor::NotAllowed               = make_cursor(SDL_SYSTEM_CURSOR_NOT_ALLOWED);
    Theme::Cursor::ResizeNorthWestSouthEast = make_cursor(SDL_SYSTEM_CURSOR_NWSE_RESIZE);
    Theme::Cursor::ResizeNorthEastSouthWest = make_cursor(SDL_SYSTEM_CURSOR_NESW_RESIZE);
    Theme::Cursor::ResizeEastWest           = make_cursor(SDL_SYSTEM_CURSOR_EW_RESIZE);
    Theme::Cursor::ResizeNorthSouth         = make_cursor(SDL_SYSTEM_CURSOR_NS_RESIZE);
    Theme::Cursor::ResizeNorthWest          = make_cursor(SDL_SYSTEM_CURSOR_NW_RESIZE);
    Theme::Cursor::ResizeNorth              = make_cursor(SDL_SYSTEM_CURSOR_N_RESIZE);
    Theme::Cursor::ResizeNorthEast          = make_cursor(SDL_SYSTEM_CURSOR_NE_RESIZE);
    Theme::Cursor::ResizeEast               = make_cursor(SDL_SYSTEM_CURSOR_E_RESIZE);
    Theme::Cursor::ResizeSouthEast          = make_cursor(SDL_SYSTEM_CURSOR_SE_RESIZE);
    Theme::Cursor::ResizeSouth              = make_cursor(SDL_SYSTEM_CURSOR_S_RESIZE);
    Theme::Cursor::ResizeSouthWest          = make_cursor(SDL_SYSTEM_CURSOR_SW_RESIZE);
    Theme::Cursor::ResizeWest               = make_cursor(SDL_SYSTEM_CURSOR_W_RESIZE);
  }
} // namespace Theme
