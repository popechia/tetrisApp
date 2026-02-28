#include "core/Board.h"

namespace tetris {
namespace core {

Board::Board(int width, int height) : m_width(width), m_height(height) {
    m_grid.resize(m_height, std::vector<Cell>(m_width, Cell::Empty));
}

int Board::getWidth() const {
    return m_width;
}

int Board::getHeight() const {
    return m_height;
}

Cell Board::getCell(int x, int y) const {
    if (isPositionValid(x, y)) {
        return m_grid[y][x];
    }
    return Cell::Border; // Consider boundaries as borders
}

void Board::setCell(int x, int y, Cell cell) {
    if (isPositionValid(x, y)) {
        m_grid[y][x] = cell;
    }
}

bool Board::isPositionValid(int x, int y) const {
    return x >= 0 && x < m_width && y >= 0 && y < m_height;
}

bool Board::isLineFull(int y) const {
    if (y < 0 || y >= m_height) return false;
    for (int x = 0; x < m_width; ++x) {
        if (m_grid[y][x] == Cell::Empty) {
            return false;
        }
    }
    return true;
}

int Board::clearFullLines() {
    int linesCleared = 0;
    
    // Recorremos el tablero (usualmente de arriba a abajo, pero para limpieza
    // es más sencillo desde abajo hacia arriba para no saltar índices)
    for (int y = m_height - 1; y >= 0; --y) {
        if (isLineFull(y)) {
            linesCleared++;
            
            // Eliminar esta línea y desplazar todas las supeariores hacia *abajo*
            // dropY va desde la línea llena 'y' hacia arriba (0)
            for (int dropY = y; dropY > 0; --dropY) {
                m_grid[dropY] = m_grid[dropY - 1]; // Toma la de arriba y ponla abajo
            }
            // La línea más alta ahora debe ser reiniciada a un estado vacío (Empty)
            m_grid[0] = std::vector<Cell>(m_width, Cell::Empty);
            
            // Re-evaluar esta misma coordenada Y, ya que una nueva línea bajó a este índice
            y++; 
        }
    }
    
    return linesCleared;
}

} // namespace core
} // namespace tetris
