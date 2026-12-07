add_library(Board STATIC
    src/board.cpp
    include/board.hpp
    include/types.hpp
)

target_include_directories(Board PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
