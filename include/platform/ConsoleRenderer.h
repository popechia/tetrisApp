#ifndef TETRIS_PLATFORM_CONSOLE_RENDERER_H
#define TETRIS_PLATFORM_CONSOLE_RENDERER_H

#include "core/IRenderer.h"
#include "core/Cell.h"

namespace tetris {
namespace platform {

class ConsoleRenderer : public core::IRenderer {
public:
    ConsoleRenderer();
    ~ConsoleRenderer() override;

    void init() override;
    void render(const core::GameEngine& engine) override;
    void cleanup() override;

private:
    void clearScreen();
    void setCursorPosition(int x, int y);
    void setColor(int colorCode);
    void resetColor();

    int getCellColor(core::Cell cell) const;
    char getCellChar(core::Cell cell) const;
};

} // namespace platform
} // namespace tetris

#endif // TETRIS_PLATFORM_CONSOLE_RENDERER_H
