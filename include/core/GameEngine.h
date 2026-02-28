#ifndef TETRIS_CORE_GAME_ENGINE_H
#define TETRIS_CORE_GAME_ENGINE_H

#include "Board.h"
#include "Tetromino.h"

namespace tetris {
namespace core {

class GameEngine {
public:
    GameEngine();

    const Board& getBoard() const;
    const Tetromino& getActiveTetromino() const;
    const Tetromino& getNextTetromino() const;
    
    int getActiveX() const;
    int getActiveY() const;
    
    bool isGameOver() const;

    // Acciones del jugador / Motor
    bool moveLeft();
    bool moveRight();
    bool moveDown();
    bool rotate();
    void hardDrop(); // Cae al fondo y hace lock
    void lockTetromino(); // Fija la pieza actual al tablero y genera una nueva

    int getScore() const;
    int getLines() const;
    int getLevel() const;

private:
    void spawnTetromino();
    bool isValidPosition(int x, int y, const Tetromino& tetromino) const;

    Board m_board;
    Tetromino m_activeTetromino;
    Tetromino m_nextTetromino;
    int m_activeX;
    int m_activeY;
    bool m_isGameOver;
    
    int m_score;
    int m_lines;
    int m_level;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_GAME_ENGINE_H
