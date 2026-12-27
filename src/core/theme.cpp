#include "theme.hpp"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

Theme::Theme(const std::string& base_path)
    : general{
          .background{25, 25, 25, 255},
          .outline{85, 85, 85, 255},
          .text{221, 221, 221, 255},
          .x_axis{255, 0, 63, 255},
          .y_axis{127, 255, 0, 255},
          .z_axis{0, 127, 255, 255},
          .a_axis{255, 255, 127, 255},
          .font_size = 16,
      },
      control{
          .background{
              .base{51, 51, 51, 255},
              .hover{60, 60, 60, 255},
              .active{40, 40, 40, 255},
          },
          .border{
              .base{85, 85, 85, 255},
              .hover{95, 95, 95, 255},
              .active{75, 75, 75, 255},
          },
      },
      cursor{
          .arrow{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_DEFAULT))},
          .pointer{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_POINTER))},
          .text{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_TEXT))},
          .wait{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_WAIT))},
          .crosshair{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_CROSSHAIR))},
          .progress{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_PROGRESS))},
          .move{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_MOVE))},
          .not_allowed{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NOT_ALLOWED))},
          .resize_north_west_south_east{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NWSE_RESIZE))},
          .resize_north_east_south_west{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NESW_RESIZE))},
          .resize_east_west{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_EW_RESIZE))},
          .resize_north_south{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NS_RESIZE))},
          .resize_north_west{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NW_RESIZE))},
          .resize_north{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_N_RESIZE))},
          .resize_north_east{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_NE_RESIZE))},
          .resize_east{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_E_RESIZE))},
          .resize_south_east{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_SE_RESIZE))},
          .resize_south{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_S_RESIZE))},
          .resize_south_west{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_SW_RESIZE))},
          .resize_west{nullable(make_system_cursor(SDL_SYSTEM_CURSOR_W_RESIZE))},
      },
      font{
          .small{
              .italic{unwrap(make_font((base_path + "assets/font/DMMono-Italic.ttf").c_str(), 16))},
              .light{unwrap(make_font((base_path + "assets/font/DMMono-Light.ttf").c_str(), 16))},
              .light_italic{unwrap(make_font((base_path + "assets/font/DMMono-LightItalic.ttf").c_str(), 16))},
              .medium{unwrap(make_font((base_path + "assets/font/DMMono-Medium.ttf").c_str(), 16))},
              .medium_italic{unwrap(make_font((base_path + "assets/font/DMMono-MediumItalic.ttf").c_str(), 16))},
              .regular{unwrap(make_font((base_path + "assets/font/DMMono-Regular.ttf").c_str(), 16))},
          },
          .medium{
              .italic{unwrap(make_font((base_path + "assets/font/DMMono-Italic.ttf").c_str(), 20))},
              .light{unwrap(make_font((base_path + "assets/font/DMMono-Light.ttf").c_str(), 20))},
              .light_italic{unwrap(make_font((base_path + "assets/font/DMMono-LightItalic.ttf").c_str(), 20))},
              .medium{unwrap(make_font((base_path + "assets/font/DMMono-Medium.ttf").c_str(), 20))},
              .medium_italic{unwrap(make_font((base_path + "assets/font/DMMono-MediumItalic.ttf").c_str(), 20))},
              .regular{unwrap(make_font((base_path + "assets/font/DMMono-Regular.ttf").c_str(), 20))},
          },
          .large{
              .italic{unwrap(make_font((base_path + "assets/font/DMMono-Italic.ttf").c_str(), 32))},
              .light{unwrap(make_font((base_path + "assets/font/DMMono-Light.ttf").c_str(), 32))},
              .light_italic{unwrap(make_font((base_path + "assets/font/DMMono-LightItalic.ttf").c_str(), 32))},
              .medium{unwrap(make_font((base_path + "assets/font/DMMono-Medium.ttf").c_str(), 32))},
              .medium_italic{unwrap(make_font((base_path + "assets/font/DMMono-MediumItalic.ttf").c_str(), 32))},
              .regular{unwrap(make_font((base_path + "assets/font/DMMono-Regular.ttf").c_str(), 32))},
          },
      } {}
