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

add_library(chess_core STATIC
    include/apex/Type.h
    include/apex/Bitboard.h
    include/apex/Position.h
    include/apex/Fen.h
    src/Position.cpp
    src/Fen.cpp
)
target_include_directories(chess_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(chess_core PRIVATE chess_warnings)

add_executable(apex_cli
    apps/cli/main.cpp
)
target_link_libraries(apex_cli PRIVATE chess_core chess_warnings)
