add_executable(tetris_tests
    test_board.cpp
    test_tetromino.cpp
    test_game.cpp
    ${CORE_SOURCES}
)

# Enlazar con GTest y (en el futuro) las librerías del core de nuestro juego
target_link_libraries(tetris_tests
    PRIVATE
    gtest_main
)

# Añadir a la suite de tests de CTest
include(GoogleTest)
gtest_discover_tests(tetris_tests)
