cmake_minimum_required(VERSION 3.24)
project(FlowVersion VERSION 1.0.0 LANGUAGES CXX)

option(FLOWVERSION_ENABLE_V2 "Enable version 2 workflow execution" ON)
option(FLOWVERSION_BUILD_TESTS "Build FlowVersion tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED)

set(PROTO_FILES
    proto/workflow_v1.proto
    proto/workflow_v2.proto
    proto/envelope.proto)
protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})

add_library(flowversion_lib
    ${PROTO_SRCS}
    src/actions/delay_action.cpp
    src/actions/read_file_action.cpp
    src/actions/summarize_text_action.cpp
    src/actions/write_file_action.cpp
    src/action_registry.cpp
    src/engine.cpp
    src/loader.cpp
    src/migration.cpp
    src/summarizer.cpp
    src/validator.cpp)
target_include_directories(flowversion_lib
    PUBLIC include ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(flowversion_lib PUBLIC protobuf::libprotobuf)
target_compile_definitions(flowversion_lib PUBLIC
    FLOWVERSION_ENABLE_V2=$<BOOL:${FLOWVERSION_ENABLE_V2}>)

add_executable(flowversion src/main.cpp)
target_link_libraries(flowversion PRIVATE flowversion_lib)

if(FLOWVERSION_BUILD_TESTS)
  include(FetchContent)
  FetchContent_Declare(
      googletest
      GIT_REPOSITORY https://github.com/google/googletest.git
      GIT_TAG v1.15.2)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
  enable_testing()
  add_executable(flowversion_tests
      tests/unit/actions_test.cpp
      tests/unit/summarizer_test.cpp
      tests/unit/validator_test.cpp
      tests/compatibility/migration_test.cpp
      tests/integration/e2e_test.cpp)
  target_link_libraries(flowversion_tests PRIVATE flowversion_lib GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(flowversion_tests)
endif()
