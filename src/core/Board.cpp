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
    
    // Recorremos desde abajo hacia arriba
    for (int y = 0; y < m_height; ++y) {
        if (isLineFull(y)) {
            linesCleared++;
            // Eliminar esta línea y desplazar las superiores hacia abajo
            for (int dropY = y; dropY < m_height - 1; ++dropY) {
                m_grid[dropY] = m_grid[dropY + 1];
            }
            // La línea más alta ahora debe ser reiniciada a un estado vacío (Empty)
            m_grid[m_height - 1] = std::vector<Cell>(m_width, Cell::Empty);
            
            // Re-evaluar esta misma y, ya que una nueva línea bajó a este índice
            y--; 
        }
    }
    
    return linesCleared;
}

} // namespace core
} // namespace tetris
