#ifndef TETRIS_CORE_TETROMINO_H
#define TETRIS_CORE_TETROMINO_H

#include "Cell.h"
#include <vector>

namespace tetris {
namespace core {

class Tetromino {
public:
    Tetromino(Cell type);

    Cell getType() const;
    int getSize() const; // Tamaño N de la matriz NxN de la pieza
    
    // Obtenemos el valor de la celda de la pieza en (x,y) de su matriz interna
    Cell getCell(int x, int y) const;

    void rotateRight();
    void rotateLeft();

private:
    void initializeShape();

    Cell m_type;
    int m_size;
    std::vector<std::vector<Cell>> m_shape;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_TETROMINO_H
