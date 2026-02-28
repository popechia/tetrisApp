#include "platform/ConsoleRenderer.h"
#include "core/GameEngine.h"
#include <iostream>

namespace tetris {
namespace platform {

using namespace core;

ConsoleRenderer::ConsoleRenderer() {}

ConsoleRenderer::~ConsoleRenderer() {
    cleanup();
}

void ConsoleRenderer::init() {
    // Ocultar el cursor, limpiar pantalla
    std::cout << "\x1B[?25l";
    clearScreen();
}

void ConsoleRenderer::cleanup() {
    // Restaurar cursor, color por defecto, ir al final
    resetColor();
    std::cout << "\x1B[?25h";
    setCursorPosition(0, 25);
    std::cout << std::endl;
}

void ConsoleRenderer::render(const GameEngine& engine) {
    setCursorPosition(0, 0);
    const Board& board = engine.getBoard();
    const Tetromino& active = engine.getActiveTetromino();
    const Tetromino& next = engine.getNextTetromino();
    int activeX = engine.getActiveX();
    int activeY = engine.getActiveY();

    // Título y estadísticas
    resetColor();
    std::cout << "=== T E T R I S ===" << "\n\n";
    std::cout << "Score: " << engine.getScore() << " | Lines: " << engine.getLines() << " | Level: " << engine.getLevel() << "\n\n";

    // Borde superior
    std::cout << "  ";
    for (int x = 0; x < board.getWidth() + 2; ++x) std::cout << "=";
    std::cout << "\n";

    // Renderizar Tablero + Pieza activa
    for (int y = 0; y < board.getHeight(); ++y) {
        std::cout << "  |"; // Borde Izquierdo
        for (int x = 0; x < board.getWidth(); ++x) {
            
            Cell cellToDraw = board.getCell(x, y);
            
            // Reemplazar si es parte de la pieza activa
            if (x >= activeX && x < activeX + active.getSize() &&
                y >= activeY && y < activeY + active.getSize()) {
                Cell activeCell = active.getCell(x - activeX, y - activeY);
                if (activeCell != Cell::Empty) {
                    cellToDraw = activeCell;
                }
            }

            if (cellToDraw == Cell::Empty) {
                resetColor();
                std::cout << " ";
            } else {
                setColor(getCellColor(cellToDraw));
                std::cout << getCellChar(cellToDraw);
            }
        }
        resetColor();
        std::cout << "|"; // Borde Derecho

        // Renderizar recuadro de Siguiente Pieza a la derecha del tablero
        if (y == 1) {
            std::cout << "    [ Next ]";
        } else if (y >= 3 && y < 7) { // Tamaño máximo de un Tetromino (I) es 4
            std::cout << "     ";
            int nextY = y - 3;
            // Iterar siempre 4 espacios para asegurarnos de limpiar piezas previas mayores
            for (int nx = 0; nx < 4; ++nx) {
                Cell c = Cell::Empty;
                if (nextY < next.getSize() && nx < next.getSize()) {
                    c = next.getCell(nx, nextY);
                }
                
                if (c == Cell::Empty) {
                    resetColor();
                    std::cout << " ";
                } else {
                    setColor(getCellColor(c));
                    std::cout << getCellChar(c);
                }
            }
        }
        
        // Evitar que el color manche el inicio de la próxima línea o de la UI
        resetColor(); 
        std::cout << "\n";
    }

    // Borde Inferior
    std::cout << "  ";
    for (int x = 0; x < board.getWidth() + 2; ++x) std::cout << "=";
    std::cout << "\n";

    if (engine.isGameOver()) {
        std::cout << "\n  [ GAME OVER ]\n";
    }

    // Forzar vaciado de buffer a pantalla
    std::cout << std::flush;
}

void ConsoleRenderer::clearScreen() {
    std::cout << "\x1B[2J\x1B[H";
}

void ConsoleRenderer::setCursorPosition(int x, int y) {
    std::cout << "\x1B[" << (y + 1) << ";" << (x + 1) << "H";
}

void ConsoleRenderer::setColor(int colorCode) {
    std::cout << "\x1B[" << colorCode << "m";
}

void ConsoleRenderer::resetColor() {
    std::cout << "\x1B[0m";
}

int ConsoleRenderer::getCellColor(Cell cell) const {
    switch (cell) {
        case Cell::I: return 36; // Cyan
        case Cell::J: return 34; // Azul
        case Cell::L: return 33; // Naranja (amarillo en ANSI oscuro a veces)
        case Cell::O: return 93; // Amarillo claro
        case Cell::S: return 32; // Verde
        case Cell::T: return 35; // Magenta
        case Cell::Z: return 31; // Rojo
        default: return 0;
    }
}

char ConsoleRenderer::getCellChar(Cell cell) const {
    return '#'; // Usamos # para los bloques
}

} // namespace platform
} // namespace tetris
