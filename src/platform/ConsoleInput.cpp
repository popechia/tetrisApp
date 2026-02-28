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
    modifiedTermios.c_cc[VMIN] = 1;
    modifiedTermios.c_cc[VTIME] = 0;
    
    // Aplicar configuración
    tcsetattr(STDIN_FILENO, TCSANOW, &modifiedTermios);
    
    // Hacer modo no bloqueante
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);

    m_isInitialized = true;
}

InputAction ConsoleInput::pollInput() {
    if (!m_isInitialized) return InputAction::None;

    char c;
    if (read(STDIN_FILENO, &c, 1) > 0) {
        // En Linux las flechas mandan 3 bytes empezando por escape (27), luego 91, luego A/B/C/D.
        if (c == 27) { // Escape
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 0) return InputAction::Quit; // Solo Escape = Quit? Pongamos Q para quit por si acaso.
            if (read(STDIN_FILENO, &seq[1], 1) == 0) return InputAction::None;
            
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
