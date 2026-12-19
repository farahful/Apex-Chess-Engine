add_library(Engine STATIC
        include/eval.hpp
        include/search.hpp
        src/eval.cpp
        src/search.cpp
)

target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Engine PUBLIC Board Moves)