set(ICON_MACOS "${CMAKE_CURRENT_BINARY_DIR}/icon.icns")

add_custom_command(
  OUTPUT "${ICON_MACOS}"
  COMMAND icobun -s "${ICON_SOURCE}" -o "icns:${ICON_MACOS}"
  DEPENDS icobun "${ICON_SOURCE}"
  COMMENT "Generating macOS icon..."
  VERBATIM
)

set_source_files_properties("${ICON_MACOS}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
target_sources(${PROJECT_NAME} PRIVATE "${ICON_MACOS}")

set_target_properties(${PROJECT_NAME} PROPERTIES
  MACOSX_BUNDLE ON
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/assets/macos/Info.plist.in"
)
