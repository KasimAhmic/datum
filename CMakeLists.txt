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

# Tooling

## Icon Bundler 

add_executable(icobun build_src/icobun.cpp)
target_link_libraries(icobun PRIVATE SDL3::SDL3 SDL3_image::SDL3_image spdlog::spdlog argparse::argparse)

set(ICON_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.png")
set(APP_ICON_SOURCES "")

if (WIN32)
  enable_language(RC)

  set(ICON_WINDOWS    "${CMAKE_CURRENT_BINARY_DIR}/icon.ico")
  set(ICON_WINDOWS_RC "${CMAKE_CURRENT_BINARY_DIR}/datum.rc")

  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/assets/windows/datum.rc" "${ICON_WINDOWS_RC}" COPYONLY)

  add_custom_command(
      OUTPUT "${ICON_WINDOWS}"
      COMMAND icobun -s "${ICON_SOURCE}" -o "ico:${ICON_WINDOWS}"
      DEPENDS icobun "${ICON_SOURCE}"
      COMMENT "Generating Windows icon..."
      VERBATIM
  )

  set_source_files_properties("${ICON_WINDOWS_RC}" PROPERTIES OBJECT_DEPENDS "${ICON_WINDOWS}")
  list(APPEND APP_ICON_SOURCES "${ICON_WINDOWS_RC}" "${ICON_WINDOWS}")
elseif (APPLE)
  set(ICON_MACOS "${CMAKE_CURRENT_BINARY_DIR}/icon.icns")

  add_custom_command(
      OUTPUT "${ICON_MACOS}"
      COMMAND icobun -s "${ICON_SOURCE}" -o "icns:${ICON_MACOS}"
      DEPENDS icobun "${ICON_SOURCE}"
      COMMENT "Generating macOS icon..."
      VERBATIM
  )

  set_source_files_properties("${ICON_MACOS}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
  list(APPEND APP_ICON_SOURCES "${ICON_MACOS}")
endif ()

# Application

add_executable(${PROJECT_NAME} MACOSX_BUNDLE
  ${APP_ICON_SOURCES}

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

target_link_libraries(${PROJECT_NAME}
  PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
    SDL3_ttf::SDL3_ttf
    spdlog::spdlog
    yogacore
)

if (APPLE)
  set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/assets/macos/Info.plist.in"
  )
endif ()

# Unit Testing

include(CTest)

if (BUILD_TESTING)
  add_subdirectory(external/googletest ${CMAKE_CURRENT_BINARY_DIR}/googletest EXCLUDE_FROM_ALL)

  add_executable(${PROJECT_NAME}_tests
      tests/test_main.cpp
  )

  target_link_libraries(${PROJECT_NAME}_tests
    PRIVATE
      GTest::gtest
      spdlog::spdlog
  )

  include(GoogleTest)
  gtest_discover_tests(${PROJECT_NAME}_tests)
endif ()
