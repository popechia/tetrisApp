#ifndef TETRIS_CORE_TIMER_H
#define TETRIS_CORE_TIMER_H

#include <chrono>

namespace tetris {
namespace core {

class Timer {
public:
    Timer(double tickIntervalMs);

    // Reinicia el temporizador
    void reset();
    
    // Cambia el intervalo de tick (para acelerar por nivel)
    void setInterval(double ms);
    
    // Retorna true si ha pasado el tiempo necesario desde el último tick
    // y en caso positivo, resetea el acumulador internamente.
    bool tick();

private:
    std::chrono::time_point<std::chrono::steady_clock> m_lastTime;
    double m_intervalMs;
};

} // namespace core
} // namespace tetris

#endif // TETRIS_CORE_TIMER_H
