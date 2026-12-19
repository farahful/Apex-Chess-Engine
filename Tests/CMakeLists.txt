add_executable(perft_tests perft_tests.cpp)
target_link_libraries(perft_tests PRIVATE Board Moves Game Engine)

add_executable(engine_tests engine_tests.cpp)
target_link_libraries(engine_tests PRIVATE Board Moves Engine)