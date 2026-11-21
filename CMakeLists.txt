cmake_minimum_required(VERSION 3.24)
project(ApexChess VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CHESS_BUILD_TESTS "Build unit and Perft verification tests" ON)
option(CHESS_BUILD_GUI   "Build desktop GUI" OFF)

add_library(chess_warnings INTERFACE)
if(MSVC)
    target_compile_options(chess_warnings INTERFACE /W4 /permissive- /Zc:__cplusplus)
else()
    target_compile_options(chess_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

add_library(chess_core INTERFACE)
target_include_directories(chess_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(chess_core INTERFACE chess_warnings)
