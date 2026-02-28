#include "core/GameEngine.h"
#include "core/Timer.h"
#include "platform/ConsoleInput.h"
#include "platform/ConsoleRenderer.h"
#include <unistd.h>
#include <cstdlib>
#include <ctime>

using namespace tetris::core;
using namespace tetris::platform;

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    ConsoleRenderer renderer;
    ConsoleInput input;
    GameEngine engine;
    
    // Intervalo de caída inicial: 800ms
    Timer gravityTimer(800.0);
    
    renderer.init();
    input.init();

    bool running = true;
    while (running && !engine.isGameOver()) {
        // Renderizar el estado actual
        renderer.render(engine);
        
        // 1. Procesar Input (No bloqueante)
        InputAction action = input.pollInput();
        if (action == InputAction::Quit) {
            running = false;
            break;
        } else if (action == InputAction::Left) {
            engine.moveLeft();
        } else if (action == InputAction::Right) {
            engine.moveRight();
        } else if (action == InputAction::Rotate) {
            engine.rotate();
        } else if (action == InputAction::Down) {
            if (engine.moveDown()) {
                gravityTimer.reset(); // Evitar doble bajada justo tras mover manual
            } else {
                engine.lockTetromino(); // Tocó el suelo forzado
                gravityTimer.reset();
            }
        } else if (action == InputAction::HardDrop) {
            engine.hardDrop();
            gravityTimer.reset();
        }

        // 2. Procesar Gravedad (Tick basado en tiempo)
        if (gravityTimer.tick()) {
            if (!engine.moveDown()) {
                engine.lockTetromino(); // Tocó el suelo por inercia
            }
            
            // Ajustar la velocidad basada en el nivel para darle dificultad
            int level = engine.getLevel();
            double newSpeed = 800.0 - ((level - 1) * 75.0);
            if (newSpeed < 100.0) newSpeed = 100.0;
            gravityTimer.setInterval(newSpeed);
        }

        // Pequeño sleep para no freír la CPU en este loop infinito (aprox 60 fps base loop)
        usleep(16000); 
    }

    // Un render final para mostrar el GAME OVER si perdimos
    renderer.render(engine);
    
    // Limpieza
    input.cleanup();
    renderer.cleanup();

    return 0;
}
