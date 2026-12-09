add_library(Moves STATIC
    src/move.cpp
    include/move.hpp
    include/attacks.hpp
    src/move_gen.cpp
    src/attacks.cpp
)

target_include_directories(Moves PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Moves PUBLIC Board)