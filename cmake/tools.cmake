# Collection of build tools for the project. Currently features:
#
# - icobun: A tool for bundling icons into the executable, handling all platform specific requirements.

add_executable(icobun
  build_src/icobun.cpp
)

target_link_libraries(icobun
  PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    spdlog::spdlog
    argparse::argparse
)
