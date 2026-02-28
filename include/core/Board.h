#ifndef TETRIS_CORE_BOARD_H
#define TETRIS_CORE_BOARD_H

#include <vector>
#include "Cell.h"

namespace tetris {
namespace core {

class Board {
public:
    static constexpr int DEFAULT_WIDTH = 10;
    static constexpr int DEFAULT_HEIGHT = 20;

    Board(int width = DEFAULT_WIDTH, int height = DEFAULT_HEIGHT);

    int getWidth() const;
    int getHeight() const;
    Cell getCell(int x, int y) const;
    void setCell(int x, int y, Cell cell);

    bool isPositionValid(int x, int y) const;
    
    bool isLineFull(int y) const;
    int clearFullLines();

private:
    int m_width;
    int m_height;
    std::vector<std::vector<Cell>> m_grid;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_BOARD_H
