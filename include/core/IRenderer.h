#ifndef TETRIS_CORE_I_RENDERER_H
#define TETRIS_CORE_I_RENDERER_H

namespace tetris {
namespace core {

class GameEngine; // Forward declaration

class IRenderer {
public:
    virtual ~IRenderer() = default;
    
    virtual void init() = 0;
    virtual void render(const GameEngine& engine) = 0;
    virtual void cleanup() = 0;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_I_RENDERER_H
