#include <gtest/gtest.h>
#include "core/Board.h"

TEST(BoardTest, Initialization) {
    tetris::core::Board board;
    
    // Tablero vacío al inicializar
    EXPECT_EQ(board.getWidth(), 10);
    EXPECT_EQ(board.getHeight(), 20);
    
    // Verificar que todas las celdas estén vacías
    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            EXPECT_EQ(board.getCell(x, y), tetris::core::Cell::Empty);
        }
    }
}

TEST(BoardTest, SetAndGetCell) {
    tetris::core::Board board;
    board.setCell(5, 10, tetris::core::Cell::I);
    EXPECT_EQ(board.getCell(5, 10), tetris::core::Cell::I);
    EXPECT_EQ(board.getCell(5, 11), tetris::core::Cell::Empty); // Otra celda sigue vacía
}

TEST(BoardTest, PositionValidation) {
    tetris::core::Board board;
    // Límites válidos
    EXPECT_TRUE(board.isPositionValid(0, 0));
    EXPECT_TRUE(board.isPositionValid(9, 19));
    
    // Límites inválidos
    EXPECT_FALSE(board.isPositionValid(-1, 0));
    EXPECT_FALSE(board.isPositionValid(0, -1));
    EXPECT_FALSE(board.isPositionValid(10, 0));
    EXPECT_FALSE(board.isPositionValid(0, 20));
    
    // getCell en posiciones inválidas debe devolver Border
    EXPECT_EQ(board.getCell(-1, 0), tetris::core::Cell::Border);
    EXPECT_EQ(board.getCell(10, 20), tetris::core::Cell::Border);
}

TEST(BoardTest, LineDetectionAndClearing) {
    tetris::core::Board board(5, 5); // Tablero más pequeño para testear rápido
    // Llenar la primera línea (y=0)
    for (int x = 0; x < 5; ++x) {
        board.setCell(x, 0, tetris::core::Cell::I);
    }
    // Llenar la línea y=2
    for (int x = 0; x < 5; ++x) {
        board.setCell(x, 2, tetris::core::Cell::J);
    }
    // Dejar una semi-llena en y=1
    board.setCell(0, 1, tetris::core::Cell::O);
    board.setCell(1, 1, tetris::core::Cell::O);

    EXPECT_TRUE(board.isLineFull(0));
    EXPECT_FALSE(board.isLineFull(1));
    EXPECT_TRUE(board.isLineFull(2));

    int linesCleared = board.clearFullLines();
    EXPECT_EQ(linesCleared, 2);

    // Tras limpiar, la que estaba en y=1 debe haber colapsado a y=0
    EXPECT_EQ(board.getCell(0, 0), tetris::core::Cell::O);
    EXPECT_EQ(board.getCell(1, 0), tetris::core::Cell::O);
    EXPECT_EQ(board.getCell(2, 0), tetris::core::Cell::Empty);

    // Y las que estaban arriba (y=3, y=4) deben ser Empty (que bajaron a y=1 e y=2)
    for (int y = 1; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            EXPECT_EQ(board.getCell(x, y), tetris::core::Cell::Empty);
        }
    }
}
