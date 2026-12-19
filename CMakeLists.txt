cmake_minimum_required(VERSION 3.24)

project(ApexChess VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt")

add_subdirectory(Board)
add_subdirectory(GUI)
add_subdirectory(Moves)
add_subdirectory(Tests)
add_subdirectory(Game)
add_subdirectory(Engine)

add_executable(apex main.cpp)
target_link_libraries(apex PRIVATE Board GUI)
