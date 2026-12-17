add_library(Game STATIC
    include/rules.hpp
    src/rules.cpp
)

target_include_directories(Game PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Game PUBLIC Board Moves)