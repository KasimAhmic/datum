set_target_properties(${PROJECT_NAME} PROPERTIES
  WIN32_EXECUTABLE "$<NOT:$<CONFIG:Debug>>"
)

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
target_sources(${PROJECT_NAME} PRIVATE "${ICON_WINDOWS_RC}" "${ICON_WINDOWS}")
