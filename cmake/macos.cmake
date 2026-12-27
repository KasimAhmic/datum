set(ICON_MACOS "${CMAKE_CURRENT_BINARY_DIR}/icon.icns")
set(ASSET_DEST "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources/assets")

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

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${ASSET_DEST}"
    COMMENT "Copying assets to ${ASSET_DEST}"
)
