cmake_minimum_required(VERSION 3.25)
project(cpp_trading_prep VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ctp INTERFACE)
target_include_directories(ctp
  INTERFACE
    include/
)

add_executable(cpp_trading_prep sandbox/main.cpp)
target_compile_options(cpp_trading_prep
  PRIVATE -Wall -Wextra -Werror)

target_link_libraries(cpp_trading_prep
  PRIVATE
    ctp
)
