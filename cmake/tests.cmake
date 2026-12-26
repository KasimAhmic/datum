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
