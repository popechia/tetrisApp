#ifndef TETRIS_PLATFORM_CONSOLE_INPUT_H
#define TETRIS_PLATFORM_CONSOLE_INPUT_H

#include "core/IInputProvider.h"
#include <termios.h>

namespace tetris {
namespace platform {

class ConsoleInput : public core::IInputProvider {
public:
    ConsoleInput();
    ~ConsoleInput() override;

    void init() override;
    core::InputAction pollInput() override;
    void cleanup() override;

private:
    struct termios m_originalTermios;
    bool m_isInitialized;
};

} // namespace platform
} // namespace tetris

#endif // TETRIS_PLATFORM_CONSOLE_INPUT_H
