cmake_minimum_required(VERSION 3.31)

set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0")

project(datum VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# spdlog configuration
set(SPDLOG_BUILD_EXAMPLE        OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE_HO     OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS          OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS_HO       OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_BENCH          OFF CACHE BOOL "" FORCE)
set(SPDLOG_INSTALL              OFF CACHE BOOL "" FORCE)

# SDL configuration
set(SDL_STATIC                  ON  CACHE BOOL "" FORCE)
set(SDL_SHARED                  OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS           OFF CACHE BOOL "" FORCE)

# SDL_ttf configuration
set(SDLTTF_VENDORED             ON  CACHE BOOL "" FORCE)
set(SDLTTF_HARFBUZZ             OFF CACHE BOOL "" FORCE)
set(SDLTTF_PLUTOSVG             OFF CACHE BOOL "" FORCE)

# SDL_image configuration
set(SDLIMAGE_VENDORED           ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_BACKEND_STB        ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG                ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG_LIBPNG         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF               OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_ANI                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_BMP                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_GIF                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPX                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP               OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_LBM                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PCX                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNM                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_QOI                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_SVG                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TGA                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XCF                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XPM                OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XV                 OFF CACHE BOOL "" FORCE)

# SDL_mixer configuration
set(SDLMIXER_VENDORED           ON  CACHE BOOL "" FORCE)
set(SDLMIXER_WAVE               ON  CACHE BOOL "" FORCE)
set(SDLMIXER_AIFF               OFF CACHE BOOL "" FORCE)
set(SDLMIXER_VOC                OFF CACHE BOOL "" FORCE)
set(SDLMIXER_AU                 OFF CACHE BOOL "" FORCE)
set(SDLMIXER_FLAC               OFF CACHE BOOL "" FORCE)
set(SDLMIXER_GME                OFF CACHE BOOL "" FORCE)
set(SDLMIXER_MOD                OFF CACHE BOOL "" FORCE)
set(SDLMIXER_MP3                OFF CACHE BOOL "" FORCE)
set(SDLMIXER_MIDI               OFF CACHE BOOL "" FORCE)
set(SDLMIXER_OPUS               OFF CACHE BOOL "" FORCE)
set(SDLMIXER_VORBIS_STB         OFF CACHE BOOL "" FORCE)
set(SDLMIXER_VORBIS_VORBISFILE  OFF CACHE BOOL "" FORCE)
set(SDLMIXER_VORBIS_TREMOR      OFF CACHE BOOL "" FORCE)
set(SDLMIXER_WAVPACK            OFF CACHE BOOL "" FORCE)

add_subdirectory(external/SDL       EXCLUDE_FROM_ALL)
add_subdirectory(external/SDL_image EXCLUDE_FROM_ALL)
add_subdirectory(external/SDL_mixer EXCLUDE_FROM_ALL)
add_subdirectory(external/SDL_ttf   EXCLUDE_FROM_ALL)
add_subdirectory(external/spdlog    EXCLUDE_FROM_ALL)
add_subdirectory(external/yoga/yoga EXCLUDE_FROM_ALL)
add_subdirectory(external/argparse  EXCLUDE_FROM_ALL)

set(ICON_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.png")

add_executable(${PROJECT_NAME}
  src/main.cpp
  src/application.cpp
  src/components/component.cpp
  src/components/button.cpp
  src/components/control.cpp
  src/views/operator_console.cpp
  src/components/box.cpp
  src/components/text.cpp
  src/core/theme.cpp
  src/components/text_button.cpp
  src/components/dro_button.cpp
)

add_custom_target(copy_assets
  COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/assets"
          "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
  COMMENT "Copying assets next to the executable"
  VERBATIM
)

add_dependencies(${PROJECT_NAME} copy_assets)

target_link_libraries(${PROJECT_NAME}
  PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
    SDL3_ttf::SDL3_ttf
    spdlog::spdlog
    yogacore
)

include(cmake/tools.cmake)

if (WIN32)
  include(cmake/win32.cmake)
elseif (APPLE)
  include(cmake/macos.cmake)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
  include(cmake/linux.cmake)
endif ()

include(cmake/tests.cmake)
