#include "core/GameEngine.h"
#include <cstdlib>

namespace tetris {
namespace core {

GameEngine::GameEngine() 
    : m_board(Board::DEFAULT_WIDTH, Board::DEFAULT_HEIGHT),
      m_activeTetromino(Cell::I), // Se sobrescribe en el constructor
      m_nextTetromino(Cell::I),   // Se sobrescribe en el constructor
      m_activeX(0),
      m_activeY(0),
      m_isGameOver(false),
      m_score(0),
      m_lines(0),
      m_level(1) {
    // Generamos la primera "next piece" para que el primer spawn la consuma
    int pieceType = std::rand() % 7 + 1;
    m_nextTetromino = Tetromino(static_cast<Cell>(pieceType));
    
    spawnTetromino();
}

const Board& GameEngine::getBoard() const {
    return m_board;
}

const Tetromino& GameEngine::getActiveTetromino() const {
    return m_activeTetromino;
}

const Tetromino& GameEngine::getNextTetromino() const {
    return m_nextTetromino;
}

int GameEngine::getActiveX() const {
    return m_activeX;
}

int GameEngine::getActiveY() const {
    return m_activeY;
}

bool GameEngine::isGameOver() const {
    return m_isGameOver;
}

int GameEngine::getScore() const { return m_score; }
int GameEngine::getLines() const { return m_lines; }
int GameEngine::getLevel() const { return m_level; }

void GameEngine::spawnTetromino() {
    // Consumir la next piece
    m_activeTetromino = m_nextTetromino;
    
    // Generar la nueva next piece
    int pieceType = std::rand() % 7 + 1; // 1 a 7 corresponden a I, J, L, O, S, T, Z
    m_nextTetromino = Tetromino(static_cast<Cell>(pieceType));
    
    // Posición inicial: centro superior
    m_activeX = m_board.getWidth() / 2 - m_activeTetromino.getSize() / 2;
    m_activeY = 0;
    
    // Check de fin de juego (Game Over si al spawnear ya colisiona)
    if (!isValidPosition(m_activeX, m_activeY, m_activeTetromino)) {
        m_isGameOver = true;
    }
}

bool GameEngine::isValidPosition(int x, int y, const Tetromino& tetromino) const {
    int size = tetromino.getSize();
    for (int px = 0; px < size; ++px) {
        for (int py = 0; py < size; ++py) {
            if (tetromino.getCell(px, py) != Cell::Empty) {
                int boardX = x + px;
                int boardY = y + py;
                
                // Fuera de límites
                if (!m_board.isPositionValid(boardX, boardY)) {
                    return false;
                }
                // Colisión con pieza estática
                if (m_board.getCell(boardX, boardY) != Cell::Empty) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool GameEngine::moveLeft() {
    if (m_isGameOver) return false;
    if (isValidPosition(m_activeX - 1, m_activeY, m_activeTetromino)) {
        m_activeX--;
        return true;
    }
    return false;
}

bool GameEngine::moveRight() {
    if (m_isGameOver) return false;
    if (isValidPosition(m_activeX + 1, m_activeY, m_activeTetromino)) {
        m_activeX++;
        return true;
    }
    return false;
}

bool GameEngine::moveDown() {
    if (m_isGameOver) return false;
    if (isValidPosition(m_activeX, m_activeY + 1, m_activeTetromino)) {
        m_activeY++;
        return true;
    }
    return false;
}

bool GameEngine::rotate() {
    if (m_isGameOver) return false;
    Tetromino rotated = m_activeTetromino;
    rotated.rotateRight(); // Hacia la derecha por defecto
    if (isValidPosition(m_activeX, m_activeY, rotated)) {
        m_activeTetromino = rotated;
        return true;
    }
    return false;
}

void GameEngine::hardDrop() {
    if (m_isGameOver) return;
    
    // Contamos el loop para el drop para evitar un cuelgue infinito potencial si la lógica fallara
    int dropCount = 0;
    while (moveDown() && dropCount < m_board.getHeight()) {
        dropCount++;
    }
    
    lockTetromino();
}

void GameEngine::lockTetromino() {
    int size = m_activeTetromino.getSize();
    for (int px = 0; px < size; ++px) {
        for (int py = 0; py < size; ++py) {
            Cell c = m_activeTetromino.getCell(px, py);
            if (c != Cell::Empty) {
                m_board.setCell(m_activeX + px, m_activeY + py, c);
            }
        }
    }
    
    // Check and clear lines
    int linesCleared = m_board.clearFullLines();
    if (linesCleared > 0) {
        m_lines += linesCleared;
        // Puntuacion muy básica (100 pts por linea x Nivel)
        m_score += (linesCleared * 100) * m_level;
        m_level = (m_lines / 10) + 1; // Un nivel cada 10 líneas
    }
    
    spawnTetromino();
}

} // namespace core
} // namespace tetris
