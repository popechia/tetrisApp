#include "core/Tetromino.h"

namespace tetris {
namespace core {

Tetromino::Tetromino(Cell type) : m_type(type), m_size(0) {
    initializeShape();
}

Cell Tetromino::getType() const {
    return m_type;
}

int Tetromino::getSize() const {
    return m_size;
}

Cell Tetromino::getCell(int x, int y) const {
    if (x >= 0 && x < m_size && y >= 0 && y < m_size) {
        return m_shape[y][x];
    }
    return Cell::Empty;
}

void Tetromino::initializeShape() {
    switch (m_type) {
        case Cell::I:
            m_size = 4;
            // Forma inicial: Horizontal
            m_shape = {
                {Cell::Empty, Cell::Empty, Cell::Empty, Cell::Empty},
                {Cell::I,     Cell::I,     Cell::I,     Cell::I    },
                {Cell::Empty, Cell::Empty, Cell::Empty, Cell::Empty},
                {Cell::Empty, Cell::Empty, Cell::Empty, Cell::Empty}
            };
            break;
        case Cell::O:
            m_size = 2;
            m_shape = {
                {Cell::O, Cell::O},
                {Cell::O, Cell::O}
            };
            break;
        case Cell::T:
            m_size = 3;
            m_shape = std::vector<std::vector<Cell>>(m_size, std::vector<Cell>(m_size, Cell::Empty));
            m_shape[0] = {Cell::Empty, Cell::T, Cell::Empty};
            m_shape[1] = {Cell::T,     Cell::T, Cell::T    };
            break;
        case Cell::J:
            m_size = 3;
            m_shape = std::vector<std::vector<Cell>>(m_size, std::vector<Cell>(m_size, Cell::Empty));
            m_shape[0] = {Cell::J,     Cell::Empty, Cell::Empty};
            m_shape[1] = {Cell::J,     Cell::J,     Cell::J    };
            break;
        case Cell::L:
            m_size = 3;
            m_shape = std::vector<std::vector<Cell>>(m_size, std::vector<Cell>(m_size, Cell::Empty));
            m_shape[0] = {Cell::Empty, Cell::Empty, Cell::L};
            m_shape[1] = {Cell::L,     Cell::L,     Cell::L};
            break;
        case Cell::S:
            m_size = 3;
            m_shape = std::vector<std::vector<Cell>>(m_size, std::vector<Cell>(m_size, Cell::Empty));
            m_shape[0] = {Cell::Empty, Cell::S,     Cell::S    };
            m_shape[1] = {Cell::S,     Cell::S,     Cell::Empty};
            break;
        case Cell::Z:
            m_size = 3;
            m_shape = std::vector<std::vector<Cell>>(m_size, std::vector<Cell>(m_size, Cell::Empty));
            m_shape[0] = {Cell::Z,     Cell::Z,     Cell::Empty};
            m_shape[1] = {Cell::Empty, Cell::Z,     Cell::Z    };
            break;
        default:
            m_size = 0;
            break;
    }
}

void Tetromino::rotateRight() {
    // Transponer la matriz
    std::vector<std::vector<Cell>> temp(m_size, std::vector<Cell>(m_size));
    for (int y = 0; y < m_size; ++y) {
        for (int x = 0; x < m_size; ++x) {
            temp[x][y] = m_shape[y][x];
        }
    }
    // Invertir las filas
    for (int y = 0; y < m_size; ++y) {
        int left = 0, right = m_size - 1;
        while (left < right) {
            std::swap(temp[y][left], temp[y][right]);
            left++;
            right--;
        }
    }
    m_shape = temp;
}

void Tetromino::rotateLeft() {
    // Transponer
    std::vector<std::vector<Cell>> temp(m_size, std::vector<Cell>(m_size));
    for (int y = 0; y < m_size; ++y) {
        for (int x = 0; x < m_size; ++x) {
            temp[x][y] = m_shape[y][x];
        }
    }
    // Invertir las columnas (arriba por abajo)
    for (int x = 0; x < m_size; ++x) {
        int top = 0, bottom = m_size - 1;
        while (top < bottom) {
            std::swap(temp[top][x], temp[bottom][x]);
            top++;
            bottom--;
        }
    }
    m_shape = temp;
}

} // namespace core
} // namespace tetris
