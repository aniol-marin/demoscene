function(add_test_target TARGET_NAME)

  enable_testing()
  set(TEST_TARGET "${TARGET_NAME}")


  if(DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(runtime_path "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/test")
  else()
    set(runtime_path "${CMAKE_CURRENT_BINARY_DIR}")
  endif()

  add_executable(${TEST_TARGET})
  set_target_properties(${TEST_TARGET} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${runtime_path}
  )

  if(MoleDemo_Testing_EnableCoverage)
    if(MSVC)
      target_compile_options(${TEST_TARGET} PRIVATE "/fsanitize-coverage")
    else()
      target_compile_options(${TEST_TARGET} PRIVATE -coverage)
      target_link_options(${TEST_TARGET} PRIVATE -coverage)
    endif()
  endif()

  target_link_libraries(${TEST_TARGET} PRIVATE
    Catch2::Catch2WithMain
  )

  target_sources(${TEST_TARGET} PRIVATE
    test.cpp
  )

  add_dependencies(tests ${TEST_TARGET})

  add_test(
    NAME ${TEST_TARGET}
    COMMAND $<TARGET_FILE:${TEST_TARGET}>
    WORKING_DIRECTORY ${runtime_path}
    BUILD_DEPENDS ${TEST_TARGET}
  )

endfunction()
