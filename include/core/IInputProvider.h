#ifndef TETRIS_CORE_I_INPUT_PROVIDER_H
#define TETRIS_CORE_I_INPUT_PROVIDER_H

namespace tetris {
namespace core {

enum class InputAction {
    None,
    Left,
    Right,
    Down,
    Rotate,
    HardDrop,
    Quit
};

class IInputProvider {
public:
    virtual ~IInputProvider() = default;
    
    virtual void init() = 0;
    virtual InputAction pollInput() = 0;
    virtual void cleanup() = 0;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_I_INPUT_PROVIDER_H
