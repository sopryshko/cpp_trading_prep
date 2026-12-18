cmake_minimum_required(VERSION 3.25)
project(cpp_trading_prep VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ctp_warnings INTERFACE)
target_compile_options(ctp_warnings
  INTERFACE -Wall -Wextra -Werror -Wconversion)

add_library(ctp INTERFACE)
target_include_directories(ctp
  INTERFACE
    include/
)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.18.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(ctp_tests
  tests/max_of_test.cpp
  tests/clamp_test.cpp
  tests/contains_test.cpp
  tests/counted_test.cpp
  tests/fixed_vector_test.cpp
)
target_link_libraries(ctp_tests
  PRIVATE
    GTest::gtest_main
    ctp_warnings
    ctp
)

include(GoogleTest)
gtest_discover_tests(ctp_tests)

add_executable(cpp_trading_prep
  sandbox/main.cpp)
target_link_libraries(cpp_trading_prep
  PRIVATE
    ctp_warnings
    ctp
)
