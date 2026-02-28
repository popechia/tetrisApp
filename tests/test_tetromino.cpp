#include <gtest/gtest.h>
#include "core/Tetromino.h"
#include "core/Cell.h"

using namespace tetris::core;

TEST(TetrominoTest, ShapesInitialization) {
    Tetromino iPiece(Cell::I);
    
    // I piece shape is a 4x4 matrix usually, but let's just test its internal representation size
    // and that it indeed holds the type
    EXPECT_EQ(iPiece.getType(), Cell::I);
    EXPECT_EQ(iPiece.getSize(), 4); // Matriz 4x4 para pieza I
    
    // Test that another piece has size 3
    Tetromino tPiece(Cell::T);
    EXPECT_EQ(tPiece.getType(), Cell::T);
    EXPECT_EQ(tPiece.getSize(), 3); // Matriz 3x3 para la mayoría de piezas (J, L, S, T, Z)
    
    Tetromino oPiece(Cell::O);
    EXPECT_EQ(oPiece.getType(), Cell::O);
    EXPECT_EQ(oPiece.getSize(), 2); // Matriz 2x2 para pieza O
}

TEST(TetrominoTest, Rotation) {
    Tetromino tPiece(Cell::T);
    
    // Forma original (0 grados)
    // . T .
    // T T T
    // . . .
    EXPECT_EQ(tPiece.getCell(1, 0), Cell::T);
    EXPECT_EQ(tPiece.getCell(0, 1), Cell::T);
    EXPECT_EQ(tPiece.getCell(1, 1), Cell::T);
    EXPECT_EQ(tPiece.getCell(2, 1), Cell::T);
    
    // Rotar 90 grados a la derecha (anti-horario o horario? Haremos horario por defecto en Tetris)
    // . T .
    // . T T
    // . T .
    tPiece.rotateRight();
    EXPECT_EQ(tPiece.getCell(1, 0), Cell::T);
    EXPECT_EQ(tPiece.getCell(1, 1), Cell::T);
    EXPECT_EQ(tPiece.getCell(2, 1), Cell::T);
    EXPECT_EQ(tPiece.getCell(1, 2), Cell::T);
    // Verificamos que otras estén vacías
    EXPECT_EQ(tPiece.getCell(0, 1), Cell::Empty);
    
    // Rotar a la izquierda vuelve al estado original
    tPiece.rotateLeft();
    EXPECT_EQ(tPiece.getCell(0, 1), Cell::T); // Debe estar de nuevo la T horizontal
}
