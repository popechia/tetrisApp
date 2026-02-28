#ifndef TETRIS_CORE_CELL_H
#define TETRIS_CORE_CELL_H

namespace tetris {
namespace core {

enum class Cell {
    Empty = 0,
    I,
    J,
    L,
    O,
    S,
    T,
    Z,
    Border // opcional para límites
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_CELL_H
