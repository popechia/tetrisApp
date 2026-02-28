#include "platform/ConsoleInput.h"
#include <unistd.h>
#include <fcntl.h>
#include <cstdio>

namespace tetris {
namespace platform {

using namespace core;

ConsoleInput::ConsoleInput() : m_isInitialized(false) {}

ConsoleInput::~ConsoleInput() {
    cleanup();
}

void ConsoleInput::init() {
    if (m_isInitialized) return;

    // Guardar configuración original
    tcgetattr(STDIN_FILENO, &m_originalTermios);

    struct termios modifiedTermios = m_originalTermios;
    
    // Desactivar buffer por líneas y echo de caracteres
    modifiedTermios.c_lflag &= ~(ICANON | ECHO);
    // VMIN=0 y VTIME=0 asegura read() no bloqueante a nivel de termios
    modifiedTermios.c_cc[VMIN] = 0; 
    modifiedTermios.c_cc[VTIME] = 0;
    
    // Aplicar configuración
    tcsetattr(STDIN_FILENO, TCSANOW, &modifiedTermios);
    
    m_isInitialized = true;
}

InputAction ConsoleInput::pollInput() {
    if (!m_isInitialized) return InputAction::None;

    char c;
    if (read(STDIN_FILENO, &c, 1) > 0) {
        if (c == 27) { // Escape o inicio de secuencia ANSI
            char seq[2];
            // Las secuencias ANSI envían todos sus bytes de golpe. Si leemos inmediatamente
            // y hay más cosas en el buffer, es una flecha. Si no, es la tecla Escape.
            if (read(STDIN_FILENO, &seq[0], 1) <= 0) return InputAction::Quit; // Solo Escape
            if (read(STDIN_FILENO, &seq[1], 1) <= 0) return InputAction::None;
            
            if (seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': return InputAction::Rotate; // Up Arrow
                    case 'B': return InputAction::Down;   // Down Arrow
                    case 'C': return InputAction::Right;  // Right
                    case 'D': return InputAction::Left;   // Left
                }
            }
        } else {
            switch (c) {
                case 'a':
                case 'A': return InputAction::Left;
                case 'd':
                case 'D': return InputAction::Right;
                case 's':
                case 'S': return InputAction::Down;
                case 'w':
                case 'W': return InputAction::Rotate;
                case ' ': return InputAction::HardDrop; // Spacebar
                case 'q':
                case 'Q': return InputAction::Quit;
            }
        }
    }
    return InputAction::None;
}

void ConsoleInput::cleanup() {
    if (!m_isInitialized) return;
    
    // Restaurar modo bloqueante
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);

    // Restaurar termios original
    tcsetattr(STDIN_FILENO, TCSANOW, &m_originalTermios);
    m_isInitialized = false;
}

} // namespace platform
} // namespace tetris
