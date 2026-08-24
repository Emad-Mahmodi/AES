cmake_minimum_required(VERSION 3.20)
project(AES VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AES_BUILD_TESTS "Build tests" ON)
option(AES_BUILD_APPS "Build applications" ON)

add_library(aes_core
    src/aes/aes.cpp
    src/aes/aes128.cpp
    src/aes/aes192.cpp
    src/aes/aes256.cpp
    src/aes/cbc.cpp
    src/aes/ctr.cpp
    src/aes/gcm.cpp
    src/common/hex.cpp
    src/common/random.cpp
)
target_include_directories(aes_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(aes_core PUBLIC cxx_std_20)
if(MSVC)
  target_compile_options(aes_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(aes_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(AES_BUILD_APPS)
  add_executable(aes_cli apps/cli/main.cpp)
  target_link_libraries(aes_cli PRIVATE aes_core)
  set_target_properties(aes_cli PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

  add_executable(aes_server apps/server/main.cpp)
  target_link_libraries(aes_server PRIVATE aes_core)
  set_target_properties(aes_server PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

  add_executable(aes_client apps/client/main.cpp)
  target_link_libraries(aes_client PRIVATE aes_core)
  set_target_properties(aes_client PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
endif()

if(AES_BUILD_TESTS)
  enable_testing()
  add_executable(aes_tests
      tests/test_aes.cpp
      tests/test_modes.cpp
      tests/test_vectors.cpp
  )
  target_link_libraries(aes_tests PRIVATE aes_core)
  add_test(NAME aes_tests COMMAND aes_tests)
endif()
