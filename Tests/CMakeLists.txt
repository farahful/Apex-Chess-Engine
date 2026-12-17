add_executable(perft_tests perft_tests.cpp)
target_link_libraries(perft_tests PRIVATE Board Moves Game)