#include <gtest/gtest.h>
#include "core/GameEngine.h"
#include "core/Board.h"
#include "core/Tetromino.h"

using namespace tetris::core;

TEST(GameEngineTest, InitializationAndSpawn) {
    GameEngine engine;
    
    // Obtener board
    const Board& board = engine.getBoard();
    EXPECT_EQ(board.getWidth(), 10);
    EXPECT_EQ(board.getHeight(), 20);

    // Debe haber un tetromino activo al arrancar
    EXPECT_TRUE(engine.isGameOver() == false);
    
    // Spawn debe colocarlo arriba al medio
    int spawnX = engine.getActiveX();
    int spawnY = engine.getActiveY();
    
    EXPECT_EQ(spawnX, board.getWidth() / 2 - engine.getActiveTetromino().getSize() / 2);
    EXPECT_EQ(spawnY, 0);
}

TEST(GameEngineTest, MovementAndCollisions) {
    GameEngine engine;
    
    int startX = engine.getActiveX();
    int startY = engine.getActiveY();
    
    // Mover a la izquierda funciona
    EXPECT_TRUE(engine.moveLeft());
    EXPECT_EQ(engine.getActiveX(), startX - 1);
    
    // Mover a la derecha vuelve al centro y a la siguiente
    EXPECT_TRUE(engine.moveRight());
    EXPECT_EQ(engine.getActiveX(), startX);
    EXPECT_TRUE(engine.moveRight());
    EXPECT_EQ(engine.getActiveX(), startX + 1);
    
    // Mover abajo
    EXPECT_TRUE(engine.moveDown());
    EXPECT_EQ(engine.getActiveY(), startY + 1);

    // Mover hasta el borde izquierdo extremo
    int leftLimit = 0;
    while (engine.moveLeft() && leftLimit < 20) { leftLimit++; }
    EXPECT_TRUE(engine.getActiveX() <= 0); // No debe pasarse de los límites (colisión)

    // Desplazar todo a la derecha hasta el final
    int rightLimit = 0;
    while (engine.moveRight() && rightLimit < 20) { rightLimit++; }
    EXPECT_TRUE(engine.getActiveX() >= 0); // Está en un borde válido
}

TEST(GameEngineTest, HardDropAndLock) {
    GameEngine engine;
    
    // Anotamos la pieza actual
    Cell pieceType = engine.getActiveTetromino().getType();
    int startY = engine.getActiveY();
    int startLines = engine.getLines();
    
    // Tiramos la pieza hasta el fondo
    engine.hardDrop();
    
    // Al hacer hard drop, el engine hace lockTetromino automáticamente
    // Y luego hace spawn de una NUEVA pieza, así que deberíamos estar de nuevo en Y=0
    EXPECT_EQ(engine.getActiveY(), 0);
    
    // Y el tablero debe tener celdas ocupadas en el fondo
    bool foundBlockInBottom = false;
    const Board& board = engine.getBoard();
    for (int x = 0; x < board.getWidth(); ++x) {
        if (board.getCell(x, board.getHeight() - 1) == pieceType ||
            board.getCell(x, board.getHeight() - 2) == pieceType) { // Dependiendo de la pieza, puede variar la fila que toca el piso
            foundBlockInBottom = true;
            break;
        }
    }
    EXPECT_TRUE(foundBlockInBottom);
}

TEST(GameEngineTest, GameOverCondition) {
    GameEngine engine;

    // Llenar el tablero artificialmente provocará game over en pocos drops
    while (!engine.isGameOver()) {
        engine.hardDrop();
    }
    
    EXPECT_TRUE(engine.isGameOver());
}
