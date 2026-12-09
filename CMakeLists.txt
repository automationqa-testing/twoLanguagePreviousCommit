cmake_minimum_required(VERSION 3.16)
project(Multi_Language C CXX)

set(CJSON_SRC_DIR "${CMAKE_SOURCE_DIR}/cjson-ccpp-golden")
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(cjson SHARED
  "${CJSON_SRC_DIR}/cJSON.c"
)
target_include_directories(cjson PUBLIC "${CJSON_SRC_DIR}")
target_compile_definitions(cjson PRIVATE CJSON_EXPORT_SYMBOLS)
if(NOT WIN32)
  target_link_libraries(cjson PRIVATE m)
endif()
set_target_properties(cjson PROPERTIES
  OUTPUT_NAME "cjson"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

add_library(multilang_cjson_cpp SHARED
  integration/cpp/cjson_cpp_bridge.cpp
)
target_include_directories(multilang_cjson_cpp
  PUBLIC
    "${CMAKE_SOURCE_DIR}/integration/cpp"
    "${CJSON_SRC_DIR}"
)
target_link_libraries(multilang_cjson_cpp PRIVATE cjson)
set_target_properties(multilang_cjson_cpp PROPERTIES
  OUTPUT_NAME "multilang_cjson_cpp"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

option(ENABLE_LOCALES "Enable the use of locales" ON)
if(ENABLE_LOCALES)
  add_compile_definitions(ENABLE_LOCALES)
endif()

option(ENABLE_ROOT_TESTS "Build and register C/C++ CTest suite at root" ON)
if(ENABLE_ROOT_TESTS)
  enable_testing()

  set(CJSON_TEST_BIN_DIR "${CMAKE_BINARY_DIR}/tests")
  file(MAKE_DIRECTORY "${CJSON_TEST_BIN_DIR}/inputs")
  file(GLOB cjson_test_input_files "${CJSON_SRC_DIR}/tests/inputs/*")
  file(COPY ${cjson_test_input_files} DESTINATION "${CJSON_TEST_BIN_DIR}/inputs/")

  add_library(unity STATIC "${CJSON_SRC_DIR}/tests/unity/src/unity.c")
  target_include_directories(unity PUBLIC "${CJSON_SRC_DIR}/tests/unity/src")

  add_executable(cJSON_test "${CJSON_SRC_DIR}/test.c")
  target_link_libraries(cJSON_test PRIVATE cjson)
  if(NOT WIN32)
    target_link_libraries(cJSON_test PRIVATE m)
  endif()
  set_target_properties(cJSON_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CJSON_TEST_BIN_DIR}"
  )
  add_test(NAME cJSON_test COMMAND cJSON_test WORKING_DIRECTORY "${CJSON_TEST_BIN_DIR}")

  set(cjson_unity_tests
    parse_examples
    parse_number
    parse_hex4
    parse_string
    parse_array
    parse_object
    parse_value
    print_string
    print_number
    print_array
    print_object
    print_value
    misc_tests
    parse_with_opts
    compare_tests
    cjson_add
    readme_examples
    minify_tests
  )

  foreach(unity_test ${cjson_unity_tests})
    add_executable("${unity_test}" "${CJSON_SRC_DIR}/tests/${unity_test}.c")
    if(MSVC)
      target_sources("${unity_test}" PRIVATE "${CJSON_SRC_DIR}/tests/unity_setup.c")
    endif()
    target_include_directories("${unity_test}" PRIVATE "${CJSON_SRC_DIR}" "${CJSON_SRC_DIR}/tests")
    target_link_libraries("${unity_test}" PRIVATE cjson unity)
    if(NOT WIN32)
      target_link_libraries("${unity_test}" PRIVATE m)
    endif()
    set_target_properties("${unity_test}" PROPERTIES
      RUNTIME_OUTPUT_DIRECTORY "${CJSON_TEST_BIN_DIR}"
    )
    add_test(NAME "${unity_test}" COMMAND "${unity_test}" WORKING_DIRECTORY "${CJSON_TEST_BIN_DIR}")
  endforeach()

  add_executable(cjson_cpp_bridge_test integration/cpp/test_cjson_cpp_bridge.cpp)
  target_link_libraries(cjson_cpp_bridge_test PRIVATE multilang_cjson_cpp cjson)
  set_target_properties(cjson_cpp_bridge_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CJSON_TEST_BIN_DIR}"
  )
  add_test(NAME cjson_cpp_bridge_test COMMAND cjson_cpp_bridge_test WORKING_DIRECTORY "${CJSON_TEST_BIN_DIR}")

  if(WIN32)
    add_custom_command(TARGET cjson_cpp_bridge_test POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:cjson>
        $<TARGET_FILE:multilang_cjson_cpp>
        "${CJSON_TEST_BIN_DIR}"
    )
  endif()
endif()

# Upstream cJSON tests remain under cjson-ccpp-golden/ and can be built with:
#   cmake -S cjson-ccpp-golden -B cmake-out/cjson-upstream && cmake --build cmake-out/cjson-upstream
